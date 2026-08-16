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
	SWAPFILE " - Create and setup a FILE for paging and swapping.\n\n"
	"Usage:\n"
	"     " SWAPFILE " OPTION... FILE\n\n"
	"Options:\n"
	"    -b, --backup <SUFFIX>\n"
	"          Create a backup of the specified file if it already exists. The existing FILE\n"
	"          will be renamed by attaching SUFFIX to the original file name.\n\n"
	"    -c, --clobber\n"
	"          Overwrite the specified FILE without prompting the user.\n\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -i, --interactive\n"
	"          Display an interactive prompt before overwriting the specified FILE.\n\n"
	"    -p, --parent\n"
	"          Iteratively create the missing parent directories of the specified FILE.\n\n"
	"    -P, --priority <PRIORITY>\n"
	"          Specify the swapfile PRIORITY. Where PRIORITY is an integer between 0 and\n"
	"          32767.\n\n"
	"    -S, --sparse-file\n"
	"          Create the new FILE by preallocating blocks instead of filling a file with\n"
	"          zeroes. Support for this option depends on the underlying filesystem.\n\n"
	"    -s, --size <SIZE>\n"
	"          Specify the SIZE of the swap FILE. The SIZE must be specified with a size\n"
	"          suffix, which is either (case insensitive) MiB or GiB (The 'iB' is optional).\n\n"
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
//| Refer to ../Source/Swapfile.c.                                                                              |
//+=============================================================================================================+
int SwapfileMain(struct BifrostHeap *Heap, int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
