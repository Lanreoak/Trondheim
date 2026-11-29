//+=============================================================================================================+
//| Copyright (C) 2024-2026 Kolade Ayomide                                                                      |
//+=============================================================================================================+
//| This file is part of Trondheim: `https://codeberg.org/Lanre/Trondheim'.                                     |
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
//| `https://www.gnu.org/licenses'.                                                                             |
//+=============================================================================================================+

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#if !defined (PRUNE)

#include "Trondheim.h"

//+=============================================================================================================+
//| Program information.                                                                                        |
//+=============================================================================================================+
#define PRUNE "Prune"

//+=============================================================================================================+
//| Output files.                                                                                               |
//+=============================================================================================================+
#define PRUNE_FILE_INVALID PRUNE "-Invalid.txt"
#define PRUNE_FILE_OUTPUT  PRUNE ".txt"
#define PRUNE_FILE_REMOVED PRUNE "-Removed.txt"

//+=============================================================================================================+
//| Limits.                                                                                                     |
//+=============================================================================================================+
#if 1
	//+=====================================================================================================+
	//| Hostname limit. See RFC 2181, section 11.                                                           |
	//+=====================================================================================================+
	#define PRUNE_MAX_DOMAIN (255)

	//+=====================================================================================================+
	//| Label limit. See RFC 2181, section 11.                                                              |
	//+=====================================================================================================+
	#define PRUNE_MAX_LABEL (63)

	//+=====================================================================================================+
	//| Read limit.                                                                                         |
	//+=====================================================================================================+
	#define PRUNE_MAX_READ (128 * 1024 * 1024UL)
#endif

//+=============================================================================================================+
//| Usage information.                                                                                          |
//+=============================================================================================================+
static const char PruneHelp[] = {
	PRUNE " - " TRONDHEIM_VERSION "\n\n"
	"Description:\n"
	"    " PRUNE " [OPTION...] [--] INPUT... OUTPUT\n\n"
	"    " PRUNE " is a system utility for validating and removing redundant\n"
	"    entries from wildcard domain name blacklist or whitelist files.\n\n"
	"Options:\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -n, --no-limit\n"
	"          Remove the read limit on the INPUT files.\n\n"
	"    -p, --parent\n"
	"          Create all missing dirname components in the filepath of the\n"
	"          specified OUTPUT.\n\n"
	"    -V, --version\n"
	"          Display the version and license information of this program and\n"
	"          exit.\n\n"
	"    -v, --verbose\n"
	"          Show what action is being performed. Note that error messages\n"
	"          will always be printed to the standard error stream, even when\n"
	"          this option is not specified.\n\n"
	"Metadata:\n"
	"    Copyright (C) 2024-2026 Kolade Ayomide.\n\n"
	"    " PRUNE " was written by Kolade Ayomide, and is licensed under the GNU\n"
	"    General Public License, version 3 or later (GNU GPLv3+).\n\n"
	"You can report bugs by opening a new issue at `" TRONDHEIM_CONTACT "'.\n"
};

//+=============================================================================================================+
//| Version information.                                                                                        |
//+=============================================================================================================+
static const char PruneInfo[] = {
	PRUNE " " TRONDHEIM_VERSION "\n"
	"Copyright (C) 2024-2026, Kolade Ayomide.\n"
	"License GPLv3+: GNU GPL version 3 or later `https://www.gnu.org/licenses/gpl.html'.\n"
	"This is free software: you are free to change and redistribute it.\n"
	"There is NO WARRANTY, to the extent permitted by law.\n\n"
	"Written by Kolade Ayomide.\n"
};

//+=============================================================================================================+
//| Array of domain names.                                                                                      |
//+=============================================================================================================+
struct PruneArray {
	//+=====================================================================================================+
	//| The array.                                                                                          |
	//+=====================================================================================================+
	struct PruneSlice { char *Ptr; long long int Len; } *Ptr;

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
	//| `--help' / `-h'.                                                                                    |
	//+=====================================================================================================+
	unsigned char Help;

	//+=====================================================================================================+
	//| `--version' / `-V'.                                                                                 |
	//+=====================================================================================================+
	unsigned char Info;

	//+=====================================================================================================+
	//| `--no-limit' / `-n'                                                                                 |
	//+=====================================================================================================+
	unsigned char NoLimit;

	//+=====================================================================================================+
	//| `--parent' / `-p'.                                                                                  |
	//+=====================================================================================================+
	unsigned char Parent;

	//+=====================================================================================================+
	//| `--verbose' / `-v'.                                                                                 |
	//+=====================================================================================================+
	unsigned char Verbose;
};

//+=============================================================================================================+
//| Main function / entry point for Prune.                                                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as an array of BifrostHeap structures in       |
//|   which the following are conserved: Heap[0..TRONDHEIM_MAX_HEAP].Cap must be 0 or < PTRDIFF_MAX and         |
//|   Heap[0..TRONDHEIM_MAX_HEAP].Ptr must be freed by the caller.                                              |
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
int PruneMain(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
