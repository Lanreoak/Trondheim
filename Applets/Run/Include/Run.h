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
#if !defined(RUN)

#include "Trondheim.h"

//+=============================================================================================================+
//| Program information.                                                                                        |
//+=============================================================================================================+
#define RUN "Run"

//+=============================================================================================================+
//| Usage information.                                                                                          |
//+=============================================================================================================+
static const char RunHelp[] = {
	RUN " - Run the specified PROGRAM as a child process.\n\n"
	"Usage:\n"
	"     " RUN " [OPTION...] PROGRAM [ARGUMENT...]\n\n"
	"Options:\n"
	"    -d, --cwd <DIRECTORY>\n"
	"          The current working DIRECTORY of the PROGRAM to execute. If this option is not\n"
	"          specified, the current working directory of this program will be inherited.\n\n"
	"    -e, --env <VARIABLE>\n"
	"          The environment VARIABLEs of the PROGRAM to execute. Only one environment VARIABLE\n"
	"          can be specified per option, i.e., --env HOME=/home/user --env PATH=/usr/bin...\n"
	"          If this option is not specified, the environment variables of this program will\n"
	"          be inherited.\n\n"
	"    -f, --from-path\n"
	"          Search for the specified PROGRAM using the PATH environment variable. If this\n"
	"          option is not specified, the absolute filepath of the PROGRAM to execute must\n"
	"          be specified.\n\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -n, --no-output <STREAM>\n"
	"          Discard any data collected from the specified STREAM of the executed PROGRAM.\n"
	"          Where STREAM is a comma separated list of standard streams;\n"
	"          all    -- Discard the data collected from the error and output streams.\n"
	"          stderr -- Discard the data collected from the error stream.\n"
	"          stdout -- Discard the data collected from the output stream.\n\n"
	"    -s, --stdin <ARGUMENT>\n"
	"          The ARGUMENTs to pass to the standard input of the PROGRAM to execute. If this\n"
	"          option is not specified, the standard input of this program will be inherited.\n\n"
	"    -V, --version\n"
	"          Display the version and license information of this program and exit.\n\n"
	"    -v, --verbose\n"
	"          Show what action is being performed. Note that error messages will always be\n"
	"          printed to the standard error stream, even when this option is not specified.\n\n"
	"You can report bugs by opening a new issue at <https://codeberg.org/Lanre/Trondheim/>.\n"
};

//+=============================================================================================================+
//| Version information.                                                                                        |
//+=============================================================================================================+
static const char RunInfo[] = {
	RUN " " TRONDHEIM_VERSION "\n"
	"Copyright (C) 2024-2026, Kolade Ayomide.\n"
	"License GPLv3+: GNU GPL version 3 or later <https://www.gnu.org/licenses/gpl.html>.\n"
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
	//| The amount of environment variables in Ptr.                                                         |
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
	//| '--cwd' / '-d'.                                                                                     |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Cwd;

	//+=====================================================================================================+
	//| '--stdin' / '-s'.                                                                                   |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Stdin;

	//+=====================================================================================================+
	//| '--from-path' / '-f'.                                                                               |
	//+=====================================================================================================+
	unsigned short int FromPath;

	//+=====================================================================================================+
	//| '--help' / '-h'.                                                                                    |
	//+=====================================================================================================+
	unsigned short int Help;

	//+=====================================================================================================+
	//| '--version' / '-V'.                                                                                 |
	//+=====================================================================================================+
	unsigned short int Info;

	//+=====================================================================================================+
	//| '--no-output' / '-n'.                                                                               |
	//+=====================================================================================================+
	unsigned char NoOutput;

	//+=====================================================================================================+
	//| '--verbose' / '-v'.                                                                                 |
	//+=====================================================================================================+
	unsigned char Verbose;
};

//+=============================================================================================================+
//| Main function / entry point for Run.                                                                        |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as a non-NULL pointer and Heap->Cap must be    |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Argv:                                                                                                     |
//|   The array containing the command line arguments to parse. Argv must be passed in as a non-NULL pointer    |
//|   to a NULL terminated array of modifiable, NUL terminated strings.                                         |
//|                                                                                                             |
//| * Argc:                                                                                                     |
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
int RunMain(struct BifrostHeap *Heap, int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
