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
#if !defined(TRONDHEIM)

#include <Apollo.h>
#include <Bifrost.h>

//+=============================================================================================================+
//| Version guards.                                                                                             |
//+=============================================================================================================+
#if (APOLLO_VERSION != 20261030L)
	#error "Unsupported libApollo version detected."
#endif

#if (BIFROST_VERSION != 20261103L)
	#error "Unsupported libBifrost version detected."
#endif

//+=============================================================================================================+
//| Program information.                                                                                        |
//+=============================================================================================================+
#define TRONDHEIM "Trondheim"
#define TRONDHEIM_VERSION "v2026.10.20"

//+=============================================================================================================+
//| Usage information.                                                                                          |
//+=============================================================================================================+
static const char TrondheimHelp[] = {
	TRONDHEIM " - " TRONDHEIM_VERSION "\n\n"
	"Description:\n"
	"    " TRONDHEIM " [--] PROGRAM [OPTION...] [ARGUMENT...]\n\n"
	"    " TRONDHEIM " is a multi-call binary. Create symbolic (or hard) links to " TRONDHEIM " for each built-in\n"
	"    PROGRAM, and " TRONDHEIM " will act like whatever it was invoked as. Use '" TRONDHEIM " PROGRAM --help'\n"
	"    to learn about any built-in PROGRAM.\n\n"
	"Options:\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -I, --install <DIRECTORY>\n"
	"          Create symbolic links for all available built-in PROGRAMs in the specified DIRECTORY.\n\n"
	"    -l, --list\n"
	"          List all available built-in PROGRAMs.\n\n"
	"    -p, --parent\n"
	"          Create the missing dirname components of the specified DIRECTORY.\n\n"
	"    -V, --version\n"
	"          Display the version and license information of this program and exit.\n\n"
	"    -v, --verbose\n"
	"          Show what action is being performed. Note that error messages will always be printed\n"
	"          to the standard error stream, even when this option is not specified.\n\n"
	"Metadata:\n"
	"    Written by Kolade Ayomide.\n\n"
	"    " TRONDHEIM " is licensed under GPL-3.0-or-later. Copyright (C) 2024-2026 Kolade Ayomide.\n\n"
	"Reporting bugs:\n"
	"    You can report bugs by opening a new issue at <https://codeberg.org/Lanre/Trondheim/>.\n"
};

//+=============================================================================================================+
//| Version information.                                                                                        |
//+=============================================================================================================+
static const char TrondheimInfo[] = {
	TRONDHEIM " " TRONDHEIM_VERSION "\n"
	"Copyright (C) 2024-2026, Kolade Ayomide.\n"
	"License GPLv3+: GNU GPL version 3 or later <https://www.gnu.org/licenses/gpl.html>.\n"
	"This is free software: you are free to change and redistribute it.\n"
	"There is NO WARRANTY, to the extent permitted by law.\n\n"
	"Written by Kolade Ayomide.\n"
};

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

	//+=====================================================================================================+
	//| A race condition was detected.                                                                      |
	//+=====================================================================================================+
	#define TRONDHEIM_EXIT_RACEERR (6)
#endif

//+=============================================================================================================+
//| Built-in program.                                                                                           |
//+=============================================================================================================+
struct TrondheimApplet {
	//+=====================================================================================================+
	//| The built-in program.                                                                               |
	//+=====================================================================================================+
	const char *Name;

	//+=====================================================================================================+
	//| The main function of the built-in program.                                                          |
	//+=====================================================================================================+
	int (*Func)(struct BifrostHeap Stack[], int Argc, char *Argv[]);
};

//+=============================================================================================================+
//| User options.                                                                                               |
//+=============================================================================================================+
struct TrondheimOpt {
	//+=====================================================================================================+
	//| '--install' / '-I'.                                                                                 |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Install;

	//+=====================================================================================================+
	//| '--help' / '-h'.                                                                                    |
	//+=====================================================================================================+
	unsigned short int Help;

	//+=====================================================================================================+
	//| '--version' / '-V'.                                                                                 |
	//+=====================================================================================================+
	unsigned short int Info;

	//+=====================================================================================================+
	//| '--list' / '-l'.                                                                                    |
	//+=====================================================================================================+
	unsigned short int List;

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
//| Main function / entry point for Trondheim.                                                                  |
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
//| Refer to ../Source/Trondheim.c.                                                                             |
//+=============================================================================================================+
int TrondheimMain(struct BifrostHeap Stack[], int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
