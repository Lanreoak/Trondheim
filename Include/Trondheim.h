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
#if !defined (TRONDHEIM)

#include "Apollo.h"
#include "Bifrost.h"

//+=============================================================================================================+
//| Version guards.                                                                                             |
//+=============================================================================================================+
#if (APOLLO_VERSION != 20261128L)
	#error "Unsupported libApollo version detected."
#endif

#if (BIFROST_VERSION != 20261128L)
	#error "Unsupported libBifrost version detected."
#endif

//+=============================================================================================================+
//| Program information.                                                                                        |
//+=============================================================================================================+
#define TRONDHEIM "Trondheim"
#define TRONDHEIM_CONTACT "https://codeberg.org/Lanre/Trondheim"
#define TRONDHEIM_VERSION "2026.10.20"

//+=============================================================================================================+
//| Exit codes.                                                                                                 |
//+=============================================================================================================+
#if 1
	//+=====================================================================================================+
	//| No errors were detected.                                                                            |
	//+=====================================================================================================+
	#define TRONDHEIM_EXIT_SUCCESS (0)

	//+=====================================================================================================+
	//| Generic error.                                                                                      |
	//+=====================================================================================================+
	#define TRONDHEIM_EXIT_FAILURE (1)

	//+=====================================================================================================+
	//| Timeout while waiting for an event.                                                                 |
	//+=====================================================================================================+
	#define TRONDHEIM_EXIT_TIMEOUT (2)

	//+=====================================================================================================+
	//| Syntax error in command line arguments.                                                             |
	//+=====================================================================================================+
	#define TRONDHEIM_EXIT_CLERROR (3)

	//+=====================================================================================================+
	//| Unsupported user specified option.                                                                  |
	//+=====================================================================================================+
	#define TRONDHEIM_EXIT_HOSTERR (4)

	//+=====================================================================================================+
	//| A user specified option modified program behavior.                                                  |
	//+=====================================================================================================+
	#define TRONDHEIM_EXIT_USERERR (5)
#endif

//+=============================================================================================================+
//| Limits.                                                                                                     |
//+=============================================================================================================+
#if 1
	//+=====================================================================================================+
	//| TrondheimApp[].                                                                                     |
	//+=====================================================================================================+
	#define TRONDHEIM_MAX_APP (sizeof(TrondheimApp) / sizeof(TrondheimApp[0]))

	//+=====================================================================================================+
	//| TrondheimHeap[].                                                                                    |
	//+=====================================================================================================+
	#define TRONDHEIM_MAX_HEAP (sizeof(TrondheimHeap) / sizeof(TrondheimHeap[0]))
#endif

//+=============================================================================================================+
//| Program memory.                                                                                             |
//+=============================================================================================================+
static struct BifrostHeap TrondheimHeap[] = {
	{
		.Ptr = NULL,
		.Len = 0,
		.Cap = 0,
	},
	{
		.Ptr = NULL,
		.Len = 0,
		.Cap = 0,
	},
	{
		.Ptr = NULL,
		.Len = 0,
		.Cap = 0,
	},
	{
		.Ptr = NULL,
		.Len = 0,
		.Cap = 0,
	},
};

//+=============================================================================================================+
//| Usage information.                                                                                          |
//+=============================================================================================================+
static const char TrondheimHelp[] = {
	TRONDHEIM " - " TRONDHEIM_VERSION "\n\n"
	"Description:\n"
	"    " TRONDHEIM " [--] PROGRAM [OPTION...] [ARGUMENT...]\n\n"
	"    " TRONDHEIM " is a multi-call binary. Create symbolic (or hard) links\n"
	"    to " TRONDHEIM " for each built-in PROGRAM, and " TRONDHEIM " will act\n"
	"    like whatever it was invoked as. Use `" TRONDHEIM " PROGRAM --help' to\n"
	"    learn about any built-in PROGRAM.\n\n"
	"Options:\n"
	"    -b, --backup <SUFFIX>\n"
	"          Rename any existing file. The existing file will be renamed by\n"
	"          appending SUFFIX to its filename.\n\n"
	"    -c, --clobber\n"
	"          Overwrite any existing file without requesting user approval.\n\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -I, --install <DIRECTORY>\n"
	"          Create symbolic links for all available built-in PROGRAMs in\n"
	"          the specified DIRECTORY.\n\n"
	"    -i, --interactive\n"
        "          Request explicit user approval in an interactive prompt, before\n"
	"          overwriting any existing file.\n\n"
	"    -l, --list\n"
	"          List all available built-in PROGRAMs.\n\n"
	"    -p, --parent\n"
	"          Create all missing dirname components in the filepath of the\n"
	"          specified DIRECTORY.\n\n"
	"    -V, --version\n"
	"          Display the version and license information of this program and\n"
	"          exit.\n\n"
	"    -v, --verbose\n"
	"          Show what action is being performed. Note that error messages\n"
	"          will always be printed to the standard error stream, even when\n"
	"          this option is not specified.\n\n"
	"Metadata:\n"
	"    Copyright (C) 2024-2026 Kolade Ayomide.\n\n"
	"    " TRONDHEIM " was written by Kolade Ayomide, and is licensed under the\n"
	"    GNU General Public License, version 3 or later (GNU GPLv3+).\n\n"
	"You can report bugs by opening a new issue at `" TRONDHEIM_CONTACT "'.\n"
};

//+=============================================================================================================+
//| Version information.                                                                                        |
//+=============================================================================================================+
static const char TrondheimInfo[] = {
	TRONDHEIM " " TRONDHEIM_VERSION "\n"
	"Copyright (C) 2024-2026, Kolade Ayomide.\n"
	"License GPLv3+: GNU GPL version 3 or later `https://www.gnu.org/licenses/gpl.html'.\n"
	"This is free software: you are free to change and redistribute it.\n"
	"There is NO WARRANTY, to the extent permitted by law.\n\n"
	"Written by Kolade Ayomide.\n"
};

//+=============================================================================================================+
//| User options.                                                                                               |
//+=============================================================================================================+
struct TrondheimOpt {
	//+=====================================================================================================+
	//| `--backup' / `-b'.                                                                                  |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Backup;

	//+=====================================================================================================+
	//| `--install' / `-I'.                                                                                 |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Install;

	//+=====================================================================================================+
	//| `--clobber' / `-c'.                                                                                 |
	//+=====================================================================================================+
	const char *Clobber;

	//+=====================================================================================================+
	//| `--interactive' / `-i'.                                                                             |
	//+=====================================================================================================+
	const char *Interactive;

	//+=====================================================================================================+
	//| `--help' / `-h'.                                                                                    |
	//+=====================================================================================================+
	unsigned short int Help;

	//+=====================================================================================================+
	//| `--version' / `-V'.                                                                                 |
	//+=====================================================================================================+
	unsigned short int Info;

	//+=====================================================================================================+
	//| `--list' / `-l'.                                                                                    |
	//+=====================================================================================================+
	unsigned short int List;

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
//| Main function / entry point for Trondheim.                                                                  |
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
//| Refer to ../Source/Trondheim.c.                                                                             |
//+=============================================================================================================+
int TrondheimMain(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
