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
#if !defined (CREATE)

#include "Trondheim.h"

//+=============================================================================================================+
//| Program information.                                                                                        |
//+=============================================================================================================+
#define CREATE "Create"

//+=============================================================================================================+
//| --filetype flags.                                                                                           |
//+=============================================================================================================+
#if 1
	//+=====================================================================================================+
	//| Block device file.                                                                                  |
	//+=====================================================================================================+
	#define CREATE_FT_BLOCKDEV (1)

	//+=====================================================================================================+
	//| Character device file.                                                                              |
	//+=====================================================================================================+
	#define CREATE_FT_CHARDEV (2)

	//+=====================================================================================================+
	//| Directory.                                                                                          |
	//+=====================================================================================================+
	#define CREATE_FT_DIRECTORY (3)

	//+=====================================================================================================+
	//| Named pipe.                                                                                         |
	//+=====================================================================================================+
	#define CREATE_FT_FIFO (4)

	//+=====================================================================================================+
	//| Hardlink.                                                                                           |
	//+=====================================================================================================+
	#define CREATE_FT_HARDLINK (5)

	//+=====================================================================================================+
	//| Symbolic link.                                                                                      |
	//+=====================================================================================================+
	#define CREATE_FT_REGULAR (6)

	//+=====================================================================================================+
	//| Regular file.                                                                                       |
	//+=====================================================================================================+
	#define CREATE_FT_SYMLINK (7)
#endif

//+=============================================================================================================+
//| Usage information.                                                                                          |
//+=============================================================================================================+
static const char CreateHelp[] = {
	CREATE " - " TRONDHEIM_VERSION "\n\n"
	"Description:\n"
	"    " CREATE " OPTION... [--] FILE...\n\n"
	"    " CREATE " is a system utility for creating files with precise control\n"
	"    over the filetype, permissions and ownership.\n\n"
	"Options:\n"
	"    -b, --backup <SUFFIX>\n"
	"          Rename any existing file. The existing file will be renamed by\n"
	"          appending SUFFIX to its filename.\n\n"
	"    -c, --clobber\n"
	"          Overwrite any existing file without requesting user approval.\n\n"
	"    -d, --device-number <MAJOR:MINOR>\n"
	"          Create the specified file as a special file with the specified\n"
	"          MAJOR and MINOR device numbers. This option must be specified\n"
	"          with `--filetype:block' or `--filetype:char'.\n\n"
	"    -f, --filetype <FILETYPE>\n"
	"          Create the specified files with the specified FILETYPE, where\n"
	"          FILETYPE is either of:\n"
	"          block:     Block device.\n"
	"          char:      Character device file.\n"
	"          directory: Directory.\n"
	"          fifo:      Named pipe (FIFO).\n"
	"          hardlink:  Hard link.\n"
	"          regular:   Regular file.\n"
	"          symlink:   Symbolic link.\n\n"
	"    -h, --help\n"
	"          Display this help message and exit.\n\n"
	"    -i, --interactive\n"
        "          Request explicit user approval in an interactive prompt, before\n"
	"          overwriting any existing file.\n\n"
	"    -m, --mode <MODE>\n"
	"          Create the specified files with the specified file permission\n"
	"          bits (MODE).\n\n"
	"    -o, --owner <UID:GID>\n"
	"          Create the specified files with the specified UID and GID.\n\n"
	"    -p, --parent\n"
	"          Create all missing dirname components in the filepath of the\n"
	"          specified files.\n\n"
	"    -t, --target <TARGET>\n"
	"          Create the specified files as links to TARGET. This option must\n"
	"          be specified with `--filetype:hardlink' or `--filetype:symlink'.\n\n"
	"    -V, --version\n"
	"          Display the version and license information of this program and\n"
	"          exit.\n\n"
	"    -v, --verbose\n"
	"          Show what action is being performed. Note that error messages\n"
	"          will always be printed to the standard error stream, even when\n"
	"          this option is not specified.\n\n"
	"Metadata:\n"
	"    Copyright (C) 2024-2026 Kolade Ayomide.\n\n"
	"    " CREATE " was written by Kolade Ayomide, and is licensed under the GNU\n"
	"    General Public License, version 3 or later (GNU GPLv3+).\n\n"
	"You can report bugs by opening a new issue at `" TRONDHEIM_CONTACT "'.\n"
};

//+=============================================================================================================+
//| Version information.                                                                                        |
//+=============================================================================================================+
static const char CreateInfo[] = {
	CREATE " " TRONDHEIM_VERSION "\n"
	"Copyright (C) 2024-2026, Kolade Ayomide.\n"
	"License GPLv3+: GNU GPL version 3 or later `https://www.gnu.org/licenses/gpl.html'.\n"
	"This is free software: you are free to change and redistribute it.\n"
	"There is NO WARRANTY, to the extent permitted by law.\n\n"
	"Written by Kolade Ayomide.\n"
};

//+=============================================================================================================+
//| User options.                                                                                               |
//+=============================================================================================================+
struct CreateOpt {
	//+=====================================================================================================+
	//| `--backup' / `-b'.                                                                                  |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Backup;

	//+=====================================================================================================+
	//| `--device-number' / `-d'.                                                                           |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; unsigned int Major; unsigned int Minor; } Device;

	//+=====================================================================================================+
	//| `--filetype' / `-f'.                                                                                |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; size_t Val; } Type;

	//+=====================================================================================================+
	//| `--mode' / `-m'.                                                                                    |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; size_t Val; } Mode;

	//+=====================================================================================================+
	//| `--owner' / `-o'.                                                                                   |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; unsigned int Uid; unsigned int Gid; } Owner;

	//+=====================================================================================================+
	//| `--target' / `-t'.                                                                                  |
	//+=====================================================================================================+
	struct { const char *Opt; const char *Arg; } Target;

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
	//| `--verbose' / `-v'.                                                                                 |
	//+=====================================================================================================+
	unsigned short int Verbose;
};

//+=============================================================================================================+
//| Main function / entry point for Create.                                                                     |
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
//| Refer to ../Source/Create.c.                                                                                |
//+=============================================================================================================+
int CreateMain(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[]);

//+=============================================================================================================+
//| INCLUDE GUARD.                                                                                              |
//+=============================================================================================================+
#endif
