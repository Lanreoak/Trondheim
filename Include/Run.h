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
#if !defined (RUN)

#include "Trondheim.h"

//+=============================================================================================================+
//| Program information.                                                                                        |
//+=============================================================================================================+
#define RUN "Run"

//+=============================================================================================================+
//| Usage information.                                                                                          |
//+=============================================================================================================+
static const char RunHelp[] = {
	RUN " - " TRONDHEIM_VERSION "\n\n"
	"Description:\n"
	"    " RUN " [OPTION...] [--] PROGRAM [ARGUMENT...]\n\n"
	"    " RUN " is a system utility for executing a PROGRAM as a child process\n"
	"    with precise control over its environment and context.\n\n"
	"    Unless otherwise specified through OPTIONs, the executed PROGRAM will\n"
	"    inherit the current working directory, standard input-output streams\n"
	"    and environment variables from this program.\n\n"
	"Options:\n"
	"    -C, --cwd <DIRECTORY>\n"
	"          Change the current working directory of the specified PROGRAM\n"
	"          to DIRECTORY.\n\n"
	"    -E, --stderr <FILE>\n"
	"          Use FILE as the standard error of the specified PROGRAM.\n\n"
	"    -e, --env <VARIABLE>\n"
	"          Execute PROGRAM with only the specified environment VARIABLEs.\n"
	"          Only one environment variable can be specified per option, i.e.,\n"
	"          --env HOME=/home/user --env PATH=/bin...\n\n"
	"    -f, --from-path\n"
	"          Search for the specified PROGRAM using the PATH environment\n"
	"          variable. If this option is not specified, the PROGRAM must be\n"
	"          specified with its absolute filepath.\n\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -I, --stdin <FILE>\n"
	"          Use FILE as the standard input of the specified PROGRAM.\n\n"
	"    -O, --stdout <FILE>\n"
	"          Use FILE as the standard output of the specified PROGRAM.\n\n"
	"    -p, --parent\n"
	"          Create all missing dirname components in the filepath of the\n"
	"          specified FILEs.\n\n"
	"    -V, --version\n"
	"          Display the version and license information of this program and\n"
	"          exit.\n\n"
	"    -v, --verbose\n"
	"          Show what action is being performed. Note that error messages\n"
	"          will always be printed to the standard error stream, even when\n"
	"          this option is not specified.\n\n"
	"Metadata:\n"
	"    Copyright (C) 2024-2026 Kolade Ayomide.\n\n"
	"    " RUN " was written by Kolade Ayomide, and is licensed under the GNU\n"
	"    General Public License, version 3 or later (GNU GPLv3+).\n\n"
	"You can report bugs by opening a new issue at `" TRONDHEIM_CONTACT "'.\n"
};

//+=============================================================================================================+
//| Version information.                                                                                        |
//+=============================================================================================================+
static const char RunInfo[] = {
	RUN " " TRONDHEIM_VERSION "\n"
	"Copyright (C) 2024-2026, Kolade Ayomide.\n"
	"License GPLv3+: GNU GPL version 3 or later `https://www.gnu.org/licenses/gpl.html'.\n"
	"This is free software: you are free to change and redistribute it.\n"
	"There is NO WARRANTY, to the extent permitted by law.\n\n"
	"Written by Kolade Ayomide.\n"
};

//+=============================================================================================================+
//| Dynamic array of environment variables.                                                                     |
//+=============================================================================================================+
struct RunEnv {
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
struct RunOpt {
	//+=====================================================================================================+
	//| `--cwd' / `-C'.                                                                                     |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Cwd;

	//+=====================================================================================================+
	//| `--stdin' / `-I'.                                                                                   |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Stdinp;

	//+=====================================================================================================+
	//| `--stderr' / `-E'.                                                                                  |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Stderr;

	//+=====================================================================================================+
	//| `--stdout' / `-O'.                                                                                  |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Stdout;

	//+=====================================================================================================+
	//| `--from-path' / `-f'.                                                                               |
	//+=====================================================================================================+
	const char *FromPath;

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
	//| `--verbose' / `-v'.                                                                                 |
	//+=====================================================================================================+
	unsigned short int Verbose;
};

//+=============================================================================================================+
//| Main function / entry point for Run.                                                                        |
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
//| Refer to ../Source/Run.c.                                                                                   |
//+=============================================================================================================+
int RunMain(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
