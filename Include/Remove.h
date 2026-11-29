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
#if !defined (REMOVE)

#include "Trondheim.h"

//+=============================================================================================================+
//| Program information.                                                                                        |
//+=============================================================================================================+
#define REMOVE "Remove"

//+=============================================================================================================+
//| Usage information.                                                                                          |
//+=============================================================================================================+
static const char RemoveHelp[] = {
	REMOVE " - " TRONDHEIM_VERSION "\n\n"
	"Description:\n"
	"    " REMOVE " [OPTION...] [--] FILE...\n\n"
	"    " REMOVE " is a system utility for deleting files.\n\n"
	"Options:\n"
	"    -c, --clobber\n"
	"          Delete the specified files without requesting user approval.\n\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -V, --version\n"
	"          Display the version and license information of this program and\n"
	"          exit.\n\n"
	"    -v, --verbose\n"
	"          Show what action is being performed. Note that error messages\n"
	"          will always be printed to the standard error stream, even when\n"
	"          this option is not specified.\n\n"
	"Metadata:\n"
	"    Copyright (C) 2024-2026 Kolade Ayomide.\n\n"
	"    " REMOVE " was written by Kolade Ayomide, and is licensed under the GNU\n"
	"    General Public License, version 3 or later (GNU GPLv3+).\n\n"
	"You can report bugs by opening a new issue at `" TRONDHEIM_CONTACT "'.\n"
};

//+=============================================================================================================+
//| Version information.                                                                                        |
//+=============================================================================================================+
static const char RemoveInfo[] = {
	REMOVE " " TRONDHEIM_VERSION "\n"
	"Copyright (C) 2024-2026, Kolade Ayomide.\n"
	"License GPLv3+: GNU GPL version 3 or later `https://www.gnu.org/licenses/gpl.html'.\n"
	"This is free software: you are free to change and redistribute it.\n"
	"There is NO WARRANTY, to the extent permitted by law.\n\n"
	"Written by Kolade Ayomide.\n"
};

//+=============================================================================================================+
//| User options.                                                                                               |
//+=============================================================================================================+
struct RemoveOpt {
	//+=====================================================================================================+
	//| `--clobber' / `-c'.                                                                                 |
	//+=====================================================================================================+
	unsigned char Clobber;

	//+=====================================================================================================+
	//| `--help' / `-h'.                                                                                    |
	//+=====================================================================================================+
	unsigned char Help;

	//+=====================================================================================================+
	//| `--version' / `-V'.                                                                                 |
	//+=====================================================================================================+
	unsigned char Info;

	//+=====================================================================================================+
	//| `--verbose' / `-v'.                                                                                 |
	//+=====================================================================================================+
	unsigned char Verbose;
};

//+=============================================================================================================+
//| Main function / entry point for Remove.                                                                     |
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
//| Refer to ../Source/Remove.c.                                                                                |
//+=============================================================================================================+
int RemoveMain(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
