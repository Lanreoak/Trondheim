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
#if !defined(CREATE)

#include "Trondheim.h"

//+=============================================================================================================+
//| Program information.                                                                                        |
//+=============================================================================================================+
#define CREATE "Create"

//+=============================================================================================================+
//| Usage information.                                                                                          |
//+=============================================================================================================+
static const char CreateHelp[] = {
	CREATE " - Create new FILEs.\n\n"
	"Usage:\n"
	"    " CREATE " OPTION... FILE...\n\n"
	"Options:\n"
	"    -b, --backup <SUFFIX>\n"
	"          Create a backup of the specified file if it already exists. The existing FILE\n"
	"          will be renamed by attaching SUFFIX to the original file name.\n\n"
	"    -c, --clobber\n"
	"          Overwrite existing FILEs without prompting the user.\n\n"
	"    -d, --device-number <MAJOR,MINOR>\n"
	"          Create the specified FILE with the MAJOR and MINOR device numbers. This option\n"
	"          must also be specified when '--filetype:block' or '--filetype:char' is specified.\n\n"
	"    -f, --filetype <FILETYPE>\n"
	"          Specify the FILETYPE to create each FILE with. Where FILETYPE is either of;\n"
	"          block     -- Create the new FILE as a block device.\n"
	"          char      -- Create the new FILE as a character device file.\n"
	"          directory -- Create the new FILE as a directory.\n"
	"          fifo      -- Create the new FILE as a named pipe (FIFO).\n"
	"          hardlink  -- Create the new FILE as a hard link.\n"
	"          regular   -- Create the new FILE as a regular file.\n"
	"          symlink   -- Create the new FILE as a symbolic link.\n\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -i, --interactive\n"
	"          Display an interactive prompt before overwriting any existing FILE.\n\n"
	"    -m, --mode <MODE>\n"
	"          Specify the file permission bits to create the new FILEs with.\n\n"
	"    -o, --owner <UID:GID>\n"
	"          Specify the user id and group id to create the new FILEs with.\n\n"
	"    -p, --parent\n"
	"          Iteratively create the missing parent directories of any specified FILE before\n"
	"          creating the FILE.\n\n"
	"    -t, --target <TARGET>\n"
	"          Create the specified FILE by linking it with TARGET. This option must also be\n"
	"          specified when the '--filetype:hardlink' or '--filetype:symlink' is specified.\n\n"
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
static const char CreateInfo[] = {
	CREATE " " TRONDHEIM_VERSION "\n"
	"Copyright (C) 2024-2026, Kolade Ayomide.\n"
	"License GPLv3+: GNU GPL version 3 or later <https://www.gnu.org/licenses/gpl.html>.\n"
	"This is free software: you are free to change and redistribute it.\n"
	"There is NO WARRANTY, to the extent permitted by law.\n\n"
	"Written by Kolade Ayomide.\n"
};

//+=============================================================================================================+
//| User options.                                                                                               |
//+=============================================================================================================+
struct CreateOpt {
	//+=====================================================================================================+
	//| '--backup' / '-b'.                                                                                  |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Backup;

	//+=====================================================================================================+
	//| '--device-number' / '-d'.                                                                           |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; unsigned int Major; unsigned int Minor; } Device;

	//+=====================================================================================================+
	//| '--filetype' / '-f'.                                                                                |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; size_t Val; } Type;

	//+=====================================================================================================+
	//| '--mode' / '-m'.                                                                                    |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; size_t Val; } Mode;

	//+=====================================================================================================+
	//| '--owner' / '-o'.                                                                                   |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; unsigned int Uid; unsigned int Gid; } Owner;

	//+=====================================================================================================+
	//| '--target' / '-t'.                                                                                  |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Target;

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
	//| '--verbose' / '-v'.                                                                                 |
	//+=====================================================================================================+
	unsigned short int Verbose;
};

//+=============================================================================================================+
//| Main function / entry point for Create.                                                                     |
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
//| Refer to ../Source/Create.c.                                                                                |
//+=============================================================================================================+
int CreateMain(struct BifrostHeap *Heap, int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
