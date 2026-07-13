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
#if !defined(HERMES)

#include "Trondheim.h"

//+=============================================================================================================+
//| Program information.                                                                                        |
//+=============================================================================================================+
#define HERMES "Hermes"

//+=============================================================================================================+
//| Usage information.                                                                                          |
//+=============================================================================================================+
static const char HermesHelp[] = {
	HERMES " - Run the provided program as a child process.\n\n"
	"Usage:\n"
	"     " HERMES " [OPTION...] PROGRAM [ARGUMENT...]\n\n"
	"Options:\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -i, --input <ARG>\n"
	"          The ARGuments to pass to the standard input stream of the executed PROGRAM.\n"
	"          If this option is not specified, PROGRAM will inherit the standard input of\n"
	"          this program instead.\n\n"
	"    -n, --no-output <STREAM>\n"
	"          Discard any data collected from the specified STREAM of the executed PROGRAM.\n"
	"          Where STREAM is a comma seperated list of standard streams;\n"
	"          all    -- Discard the data collected from the error and output streams.\n"
	"          stderr -- Discard the data collected from the error stream.\n"
	"          stdout -- Discard the data collected from the output stream.\n\n"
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
static const char HermesInfo[] = {
	HERMES " " TRONDHEIM_VERSION "\n"
	"Copyright (C) 2024-2026, Kolade Ayomide.\n"
	"License GPLv3+: GNU GPL version 3 or later <https://www.gnu.org/licenses/gpl.html>.\n"
	"This is free software: you are free to change and redistribute it.\n"
	"There is NO WARRANTY, to the extent permitted by law.\n\n"
	"Written by Kolade Ayomide.\n"
};

//+=============================================================================================================+
//| User options.                                                                                               |
//+=============================================================================================================+
struct HermesOpt {
	//+=====================================================================================================+
	//| '--input' / '-i'.                                                                                   |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Input;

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
	unsigned short int NoOutput;

	//+=====================================================================================================+
	//| '--verbose' / '-v'.                                                                                 |
	//+=====================================================================================================+
	unsigned short int Verbose;
};

//+=============================================================================================================+
//| Main function / entry point for Hermes.                                                                     |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as non-NULL pointer and Heap->Cap must be      |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Argv:                                                                                                     |
//|   The array containing the command line arguments to parse. Argv must be passed in as a non-NULL pointer.   |
//|   Argv must contain modifiable, NUL terminated strings.                                                     |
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
//| Refer to ../Source/Hermes.c.                                                                                |
//+=============================================================================================================+
int HermesMain(struct BifrostHeap *Heap, int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
