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
#if !defined (SWAPFILE)

#include "Trondheim.h"

//+=============================================================================================================+
//| Program information.                                                                                        |
//+=============================================================================================================+
#define SWAPFILE "Swapfile"

//+=============================================================================================================+
//| Limits.                                                                                                     |
//+=============================================================================================================+
#if 1
	//+=====================================================================================================+
	//| Minimum swapfile size.                                                                              |
	//+=====================================================================================================+
	#define SWAPFILE_MIN_SIZE (100 * 1024 * 1024UL)
#endif

//+=============================================================================================================+
//| Usage information.                                                                                          |
//+=============================================================================================================+
static const char SwapfileHelp[] = {
	SWAPFILE " - " TRONDHEIM_VERSION "\n\n"
	"Description:\n"
	"    " SWAPFILE " OPTION... [--] FILE...\n\n"
	"    " SWAPFILE " is a system utility for creating and setting-up files\n"
	"    for paging and swapping.\n\n"
	"Options:\n"
	"    -b, --backup <SUFFIX>\n"
	"          Rename any existing file. The existing file will be renamed by\n"
	"          appending SUFFIX to its filename.\n\n"
	"    -c, --clobber\n"
	"          Overwrite any existing file without requesting user approval.\n\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -i, --interactive\n"
        "          Request explicit user approval in an interactive prompt, before\n"
	"          overwriting any existing file.\n\n"
	"    -P, --priority <PRIORITY>\n"
	"          Change the swapfile priority to PRIORITY, where PRIORITY is a\n"
	"          positive integer between 0 and 32767.\n\n"
	"    -p, --parent\n"
	"          Create all missing dirname components in the filepath of the\n"
	"          specified files.\n\n"
	"    -S, --sparse-file\n"
	"          Create the specified files by preallocating blocks instead of\n"
	"          filling them with zeroes. Support for this option depends on\n"
	"          the underlying filesystem.\n\n"
	"    -s, --size <SIZE>\n"
	"          Create the specified files with the specified SIZE, where SIZE\n"
	"          is a positive integer with a size suffix, which is either MiB\n"
	"          or GiB (iB optional, case insensitive).\n\n"
	"    -V, --version\n"
	"          Display the version and license information of this program and\n"
	"          exit.\n\n"
	"    -v, --verbose\n"
	"          Show what action is being performed. Note that error messages\n"
	"          will always be printed to the standard error stream, even when\n"
	"          this option is not specified.\n\n"
	"Metadata:\n"
	"    Copyright (C) 2024-2026 Kolade Ayomide.\n\n"
	"    " SWAPFILE " was written by Kolade Ayomide, and is licensed under the\n"
	"    GNU General Public License, version 3 or later (GNU GPLv3+).\n\n"
	"You can report bugs by opening a new issue at `" TRONDHEIM_CONTACT "'.\n"
};

//+=============================================================================================================+
//| Version information.                                                                                        |
//+=============================================================================================================+
static const char SwapfileInfo[] = {
	SWAPFILE " " TRONDHEIM_VERSION "\n"
	"Copyright (C) 2024-2026, Kolade Ayomide.\n"
	"License GPLv3+: GNU GPL version 3 or later `https://www.gnu.org/licenses/gpl.html'.\n"
	"This is free software: you are free to change and redistribute it.\n"
	"There is NO WARRANTY, to the extent permitted by law.\n\n"
	"Written by Kolade Ayomide.\n"
};

//+=============================================================================================================+
//| User options.                                                                                               |
//+=============================================================================================================+
struct SwapfileOpt {
	//+=====================================================================================================+
	//| `--backup' / `-b'.                                                                                  |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Backup;

	//+=====================================================================================================+
	//| `--priority' / `-P'.                                                                                |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; size_t Val; } Priority;

	//+=====================================================================================================+
	//| `--size' / `-s'.                                                                                    |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; size_t Val; } Size;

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
	//| `--parent' / `-p'.                                                                                  |
	//+=====================================================================================================+
	unsigned short int Parent;

	//+=====================================================================================================+
	//| `--sparse-file' / `-S'.                                                                             |
	//+=====================================================================================================+
	unsigned char Sparse;

	//+=====================================================================================================+
	//| `--verbose' / `-v'.                                                                                 |
	//+=====================================================================================================+
	unsigned char Verbose;
};

//+=============================================================================================================+
//| Main function / entry point for Swapfile.                                                                   |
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
//| Refer to ../Source/Swapfile.c.                                                                              |
//+=============================================================================================================+
int SwapfileMain(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
