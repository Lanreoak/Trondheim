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
#if !defined(SWAPFILE)

#include "Trondheim.h"

//+=============================================================================================================+
//| Program information.                                                                                        |
//+=============================================================================================================+
#define SWAPFILE "Swapfile"

//+=============================================================================================================+
//| Usage information.                                                                                          |
//+=============================================================================================================+
static const char SwapfileHelp[] = {
	SWAPFILE " - " TRONDHEIM_VERSION "\n\n"
	"Description:\n"
	"    " SWAPFILE " OPTION... [--] FILE\n\n"
	"    " SWAPFILE " is a system utility for creating and setting-up a FILE for paging and swapping.\n\n"
	"Options:\n"
	"    -b, --backup <SUFFIX>\n"
	"          Create a backup of the specified FILE if it already exists. The existing FILE will be\n"
	"          renamed by attaching SUFFIX to the original file name.\n\n"
	"    -c, --clobber\n"
	"          Overwrite the specified FILE without prompting the user.\n\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -i, --interactive\n"
	"          Display an interactive prompt before overwriting the specified FILE.\n\n"
	"    -P, --priority <PRIORITY>\n"
	"          Change the swapfile priority to PRIORITY, where PRIORITY is a positive integer between\n"
	"          0 and 32767.\n\n"
	"    -p, --parent\n"
	"          Create the missing dirname components of the specified FILE.\n\n"
	"    -S, --sparse-file\n"
	"          Create the specified FILE by preallocating blocks instead of filling it with zeroes.\n"
	"          Support for this option depends on the underlying filesystem.\n\n"
	"    -s, --size <SIZE>\n"
	"          Specify the SIZE of the swapfile. SIZE must be specified as a positive integer with a\n"
	"          size suffix, which is either (case insensitive) MiB or GiB (The 'iB' is optional).\n\n"
	"    -V, --version\n"
	"          Display the version and license information of this program and exit.\n\n"
	"    -v, --verbose\n"
	"          Show what action is being performed. Note that error messages will always be printed\n"
	"          to the standard error stream, even when this option is not specified.\n\n"
	"Metadata:\n"
	"    Written by Kolade Ayomide.\n\n"
	"    " SWAPFILE " is licensed under GPL-3.0-or-later. Copyright (C) 2024-2026 Kolade Ayomide.\n\n"
	"Reporting bugs:\n"
	"    You can report bugs by opening a new issue at <https://codeberg.org/Lanre/Trondheim/>.\n"
};

//+=============================================================================================================+
//| Version information.                                                                                        |
//+=============================================================================================================+
static const char SwapfileInfo[] = {
	SWAPFILE " " TRONDHEIM_VERSION "\n"
	"Copyright (C) 2024-2026, Kolade Ayomide.\n"
	"License GPLv3+: GNU GPL version 3 or later <https://www.gnu.org/licenses/gpl.html>.\n"
	"This is free software: you are free to change and redistribute it.\n"
	"There is NO WARRANTY, to the extent permitted by law.\n\n"
	"Written by Kolade Ayomide.\n"
};

//+=============================================================================================================+
//| User options.                                                                                               |
//+=============================================================================================================+
struct SwapfileOpt {
	//+=====================================================================================================+
	//| '--backup' / '-b'.                                                                                  |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Backup;

	//+=====================================================================================================+
	//| '--priority' / '-P'.                                                                                |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; size_t Val; } Priority;

	//+=====================================================================================================+
	//| '--size' / '-s'.                                                                                    |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; size_t Val; } Size;

	//+=====================================================================================================+
	//| '--clobber' / '-c'.                                                                                 |
	//+=====================================================================================================+
	const char *Clobber;

	//+=====================================================================================================+
	//| '--interactive' / '-i'.                                                                             |
	//+=====================================================================================================+
	const char *Interactive;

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
	//| '--sparse-file' / '-S'.                                                                             |
	//+=====================================================================================================+
	unsigned char Sparse;

	//+=====================================================================================================+
	//| '--verbose' / '-v'.                                                                                 |
	//+=====================================================================================================+
	unsigned char Verbose;
};

//+=============================================================================================================+
//| Main function / entry point for Swapfile.                                                                   |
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
//| Refer to ../Source/Swapfile.c.                                                                              |
//+=============================================================================================================+
int SwapfileMain(struct BifrostHeap Stack[], int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
