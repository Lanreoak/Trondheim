//+=============================================================================================================+
//| Copyright (C) 2024-2026 Kolade Ayomide                                                                      |
//+=============================================================================================================+
//| This file is part of Trondheim: <https://codeberg.org/Lanre/Trondheim/>.                                    |
//+=============================================================================================================+
//| This program is free software: you can redistribute it and / or modify it under the terms of the GNU        |
//| General Public License as published by the Free Software Foundation, either version 3 of the License,       |
//| or (at your option) any later version.                                                                      |
//|                                                                                                             |
//| This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even      |
//| the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public     |
//| License for more details.                                                                                   |
//|                                                                                                             |
//| You should have received a copy of the GNU General Public License along with this program. If not, see      |
//| <https://www.gnu.org/licenses/>.                                                                            |
//+=============================================================================================================+

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#if !defined(PRUNE)

#include <pthread.h>

#include "Trondheim.h"

//+=============================================================================================================+
//| Program information.                                                                                        |
//+=============================================================================================================+
#define PRUNE "Prune"

//+=============================================================================================================+
//| Output files.                                                                                               |
//+=============================================================================================================+
#define PRUNE_FILE_INVALID PRUNE ".Invalid.txt"
#define PRUNE_FILE_OUTPUT  PRUNE ".txt"
#define PRUNE_FILE_REMOVED PRUNE ".Removed.txt"

//+=============================================================================================================+
//| Usage information.                                                                                          |
//+=============================================================================================================+
static const char PruneHelp[] = {
	PRUNE " - " TRONDHEIM_VERSION "\n\n"
	"Description:\n"
	"    " PRUNE " [OPTION...] [--] INPUT OUTPUT\n\n"
	"    " PRUNE " is a system utility for validating, de-duplicating and removing redundant entries from\n"
	"    the specified INPUT wildcard domain name blacklist or whitelist file.\n\n"
	"    Because your typical wildcard domain blacklist or whitelist file, is aggregated from multiple\n"
	"    hostfile sources, there are usually several redundant (and invalid) entries. For example, a\n"
	"    list that contains *.example.com, *.testing.example.com, *.subdomain.testing.example.com...\n"
	"    The subdomain entries are redundant since the base domainname, *.example.com already exists in\n"
	"    the list.\n\n"
	"    Upon processing of INPUT, three files will be created in the specified OUTPUT directory:\n"
	"          " PRUNE ".txt         -- INPUT with all the invalid and redundant (sub)domains removed.\n"
	"          " PRUNE ".Removed.txt -- The redundant (sub)domain names removed from INPUT.\n"
	"          " PRUNE ".Invalid.txt -- The invalid domain names removed from INPUT.\n\n"
	"Options:\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -n, --no-limit\n"
	"          By default, the maximum number of bytes read from the INPUT file is capped at 128 MiB,\n"
	"          this option removes that limit.\n\n"
	"    -p, --parent <FILE>\n"
	"          Create the missing dirname components of the specified OUTPUT directory.\n\n"
	"    -t, --threads <COUNT>\n"
	"          Spawn COUNT worker threads for processing the domain names.\n\n"
	"    -V, --version\n"
	"          Display the version and license information of this program and exit.\n\n"
	"    -v, --verbose\n"
	"          Show what action is being performed. Note that error messages will always be printed\n"
	"          to the standard error stream, even when this option is not specified.\n\n"
	"Metadata:\n"
	"    Written by Kolade Ayomide.\n\n"
	"    " PRUNE " is licensed under GPL-3.0-or-later. Copyright (C) 2024-2026 Kolade Ayomide.\n\n"
	"Reporting bugs:\n"
	"    You can report bugs by opening a new issue at <https://codeberg.org/Lanre/Trondheim/>.\n"
};

//+=============================================================================================================+
//| Version information.                                                                                        |
//+=============================================================================================================+
static const char PruneInfo[] = {
	PRUNE " " TRONDHEIM_VERSION "\n"
	"Copyright (C) 2024-2026, Kolade Ayomide.\n"
	"License GPLv3+: GNU GPL version 3 or later <https://www.gnu.org/licenses/gpl.html>.\n"
	"This is free software: you are free to change and redistribute it.\n"
	"There is NO WARRANTY, to the extent permitted by law.\n\n"
	"Written by Kolade Ayomide.\n"
};

//+=============================================================================================================+
//| Dynamic array of domain names.                                                                              |
//+=============================================================================================================+
struct PruneArray {
	//+=====================================================================================================+
	//| The array.                                                                                          |
	//+=====================================================================================================+
	char **Ptr;

	//+=====================================================================================================+
	//| The amount of strings in Ptr.                                                                       |
	//+=====================================================================================================+
	size_t Len;

	//+=====================================================================================================+
	//| The amount of memory allocated to Ptr.                                                              |
	//+=====================================================================================================+
	size_t Cap;
};

//+=============================================================================================================+
//| User options.                                                                                               |
//+=============================================================================================================+
struct PruneOpt {
	//+=====================================================================================================+
	//| '--threads' / '-t'.                                                                                 |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; size_t Val; } Thread;

	//+=====================================================================================================+
	//| '--help' / '-h'.                                                                                    |
	//+=====================================================================================================+
	unsigned short int Help;

	//+=====================================================================================================+
	//| '--version' / '-V'.                                                                                 |
	//+=====================================================================================================+
	unsigned short int Info;

	//+=====================================================================================================+
	//| '--no-limit' / '-n'                                                                                 |
	//+=====================================================================================================+
	unsigned short int NoLimit;

	//+=====================================================================================================+
	//| '--parent' / '-p'.                                                                                  |
	//+=====================================================================================================+
	unsigned char Parent;

	//+=====================================================================================================+
	//| '--verbose' / '-v'.                                                                                 |
	//+=====================================================================================================+
	unsigned char Verbose;
};

//+=============================================================================================================+
//| Worker thread.                                                                                              |
//+=============================================================================================================+
struct PruneWorker {
	//+=====================================================================================================+
	//| Thread synchronization barrier.                                                                     |
	//+=====================================================================================================+
	void *Barrier;

	//+=====================================================================================================+
	//| Array of domain names.                                                                              |
	//+=====================================================================================================+
	char **Ptr;

	//+=====================================================================================================+
	//| The amount of domain names in Ptr.                                                                  |
	//+=====================================================================================================+
	size_t Len;

	//+=====================================================================================================+
	//| The amount of duplicate domain names in Ptr.                                                        |
	//+=====================================================================================================+
	size_t Removed;

	//+=====================================================================================================+
	//| Thread ID.                                                                                          |
	//+=====================================================================================================+
	pthread_t Id;
};

//+=============================================================================================================+
//| Main function / entry point for Prune.                                                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stack:                                                                                                    |
//|   The memory to use in this function. Stack must be passed in as an array of BifrostHeap structures in      |
//|   which the following are conserved: Stack[..] must be non-NULL, Stack[..].Cap must be 0 or < PTRDIFF_MAX   |
//|   and Stack[..].Ptr must be freed by the caller.                                                            |
//|                                                                                                             |
//| - Argv:                                                                                                     |
//|   The array containing the command line arguments to parse. Argv must be passed in as a non-NULL pointer    |
//|   to a NULL terminated array of modifiable, NUL terminated strings.                                         |
//|                                                                                                             |
//| - Argc:                                                                                                     |
//|   The total number of objects stored in Argv.                                                               |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
//| IMPLEMENTATION                                                                                              |
//+=============================================================================================================+
//| Refer to ../Source/Prune.c.                                                                                 |
//+=============================================================================================================+
int PruneMain(struct BifrostHeap Stack[], int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
