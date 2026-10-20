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
	RUN " - " TRONDHEIM_VERSION "\n\n"
	"Description:\n"
	"    " RUN " [OPTION...] [--] PROGRAM [ARGUMENT...]\n\n"
	"    " RUN " is a system utility for executing PROGRAMs as child processes, with precise control over\n"
	"    their environment and context.\n\n"
	"    Unless otherwise specified, the executed PROGRAM will inherit the current working directory,\n"
	"    environment variables, and standard input-output streams from this program.\n\n"
	"Options:\n"
	"    -d, --cwd <DIRECTORY>\n"
	"          Change the current working directory of PROGRAM to DIRECTORY.\n\n"
	"    -E, --stderr <FILE>\n"
	"          Use FILE as the standard error stream of the specified PROGRAM.\n\n"
	"    -e, --env <VARIABLE>\n"
	"          Execute PROGRAM with only the specified environment VARIABLEs. Only one environment\n"
	"          variable can be specified per option, i.e., --env HOME=/home/user --env PATH=/bin...\n\n"
	"    -f, --from-path\n"
	"          Search for the specified PROGRAM using the PATH environment variable. If this option\n"
	"          is not specified, PROGRAM must be specified with its absolute filepath.\n\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -I, --stdinp <FILE>\n"
	"          Use FILE as the standard input stream of the specified PROGRAM.\n\n"
	"    -O, --stdout <FILE>\n"
	"          Use FILE as the standard output stream of the specified PROGRAM.\n\n"
	"    -p, --parent\n"
	"          Create the missing dirname components of the specified FILE.\n\n"
	"    -V, --version\n"
	"          Display the version and license information of this program and exit.\n\n"
	"    -v, --verbose\n"
	"          Show what action is being performed. Note that error messages will always be printed\n"
	"          to the standard error stream, even when this option is not specified.\n\n"
	"Metadata:\n"
	"    Written by Kolade Ayomide.\n\n"
	"    " RUN " is licensed under GPL-3.0-or-later. Copyright (C) 2024-2026 Kolade Ayomide.\n\n"
	"Reporting bugs:\n"
	"    You can report bugs by opening a new issue at <https://codeberg.org/Lanre/Trondheim/>.\n"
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
	//| '--cwd' / '-d'.                                                                                     |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Cwd;

	//+=====================================================================================================+
	//| '--stdinp' / '-I'.                                                                                  |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Stdinp;

	//+=====================================================================================================+
	//| '--stderr' / '-E'.                                                                                  |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Stderr;

	//+=====================================================================================================+
	//| '--stdout' / '-O'.                                                                                  |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Stdout;

	//+=====================================================================================================+
	//| '--from-path' / '-f'.                                                                               |
	//+=====================================================================================================+
	struct { const char *Opt; size_t Arg; } FromPath;

	//+=====================================================================================================+
	//| '--help' / '-h'.                                                                                    |
	//+=====================================================================================================+
	unsigned short int Help;

	//+=====================================================================================================+
	//| '--version' / '-V'.                                                                                 |
	//+=====================================================================================================+
	unsigned short int Info;

	//+=====================================================================================================+
	//| '--parent' / '-p'.                                                                                  |
	//+=====================================================================================================+
	unsigned short int Parent;

	//+=====================================================================================================+
	//| '--verbose' / '-v'.                                                                                 |
	//+=====================================================================================================+
	unsigned short int Verbose;
};

//+=============================================================================================================+
//| Main function / entry point for Run.                                                                        |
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
//| Refer to ../Source/Run.c.                                                                                   |
//+=============================================================================================================+
int RunMain(struct BifrostHeap Stack[], int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
