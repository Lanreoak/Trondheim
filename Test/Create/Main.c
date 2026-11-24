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

#if !defined(_POSIX_C_SOURCE)
	#define _POSIX_C_SOURCE (200809L)
#endif

#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>

#include "Create.h"

#define TAIL "\n"
#define TEST_HEAP_MAX (sizeof(TestHeap) / sizeof(TestHeap[0]))

struct BifrostHeap TestHeap[] = {
	{
		.Ptr = NULL,
		.Len = 0,
		.Cap = 0,
	},
	{
		.Ptr = NULL,
		.Len = 0,
		.Cap = 0,
	},
};

static void RunTest__(struct BifrostHeap Heap[static TEST_HEAP_MAX]) {
	(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Create tests.                                                                                         |\n"
		"+===============================================================================================================+\n"
	);

	int Error = BifrostExecPath(&Heap[0]);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to resolve executable filepath: %s.\n", strerror(-Error));
		return;
	}

	Error = BifrostDirname(&Heap[1], Heap[0].Ptr);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[1], STDERR_FILENO, 0, "Failed to extract basename from filepath `%s': %s.\n", Heap[0].Ptr, strerror(-Error));
		return;
	}

	Error = BifrostHeapAppend(&Heap[1], "%s%s", (Heap[1].Ptr[Heap[1].Len - 1] == BIFROST_PATHSEP[0]) ? "" : BIFROST_PATHSEP, TRONDHEIM);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to construct executable filepath: %s.\n", strerror(-Error));
		return;
	}

	//+=====================================================================================================+
	//| Create --/help.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Create: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --help=sdsd.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Create: `--help' was specified with an unexpected argument `sdsd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create --/help=sdsd.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--/help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Create: `--help' was specified with an unexpected argument `sdsd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create --does-not-exist.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Create: Unrecognized option `--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create --.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--", NULL },
		NULL,
		NULL,
		"",
		"Create: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --/.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--/", NULL },
		NULL,
		NULL,
		"",
		"Create: Unrecognized option `--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create --/does-not-exist.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--/does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Create: Unrecognized option `--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create -/.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-/", NULL },
		NULL,
		NULL,
		"",
		"Create: Unrecognized option `-/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create -csd.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-csd", NULL },
		NULL,
		NULL,
		"",
		"Create: Unrecognized option `-s' in `-csd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create --verbose.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Create: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --verbose.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-v", NULL },
		NULL,
		NULL,
		"",
		"Create: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --backup.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--backup", NULL },
		NULL,
		NULL,
		"",
		"Create: No argument was specified with `--backup'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create --backup ~ --backup ~.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--backup", "~", "-b", "~", NULL },
		NULL,
		NULL,
		"",
		"Create: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --backup ~ --backup .bak.                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--backup", "~", "-b", ".bak", NULL },
		NULL,
		NULL,
		"",
		"Create: `-b:.bak' conflicts with previous directive `--backup:~'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --target /bin/bash --backup /bin/cat.                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-t", "/bin/bash", "--target", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"Create: `--target:/bin/cat' conflicts with previous directive `-t:/bin/bash'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --device-number 0,1 --device-number 23:1.                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--device-number", "0:1", "-d23:1", NULL },
		NULL,
		NULL,
		"",
		"Create: `-d:23:1' conflicts with previous directive `--device-number:0:1'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --device-number -1:11.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--device-number=-1:11", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive `--device-number:-1:11': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --device-number 0,11,.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-d0,11,", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive `-d:0,11,': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --owner 0:11:.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-o0:11:", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive `-o:0:11:': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --owner -1:11.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--owner=-1:11", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive `--owner:-1:11': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype block --filetype char.                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-fblock", "-fchar", NULL },
		NULL,
		NULL,
		"",
		"Create: `-f:char' conflicts with previous directive `-f:block'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype bloc.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--filetype=bloc", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive `--filetype:bloc': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --mode 077771                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--mode", "077771", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive `--mode:077771': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --mode 07777a                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--mode", "07777a", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive `--mode:07777a': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --mode -1                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-m-1", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive `-m:-1': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --mode 07778                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--mode", "07778", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive `--mode:07778': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype regular .                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-fregular", "", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to extract dirname from filepath `': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype regular /Cake.c --verbose.                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-fregular", "/Cake.c", "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to create regular file `/Cake.c': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype regular /Cake.c --verbose --parent.                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-fregular", "/Cake.c", "--verbose", "--parent", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to create regular file `/Cake.c': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype regular /Cake.c/ --verbose.                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-fregular", "/Cake.c/", "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to create regular file `/Cake.c/': Is a directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype regular /Cake.c/ --verbose --parent.                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-fregular", "/Cake.c/", "--verbose", "--parent", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to create regular file `/Cake.c/': Is a directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype regular Cake.c --interactive --verbose.                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-fregular", "Cake.c", "--interactive", "--verbose", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"Create: `Cake.c' already exists. Do you want to overwrite it? [Y/n] ",
		"Create: Not overwriting regular file `Cake.c'." TAIL,
		TRONDHEIM_EXIT_USERERR
	);

	//+=====================================================================================================+
	//| Create --filetype regular /bin/bash --interactive --verbose.                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-fregular", "/bin/bash", "--interactive", "--verbose", NULL },
		NULL,
		NULL,
		"" TAIL,
		"Create: `/bin/bash' already exists. Do you want to overwrite it? [Y/n] ",
		"Create: Not overwriting regular file `/bin/bash'." TAIL,
		TRONDHEIM_EXIT_USERERR
	);

	//+=====================================================================================================+
	//| Create --filetype regular /bin/bash --interactive --verbose.                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-fregular", "/bin/bash", "--interactive", "--verbose", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Create: `/bin/bash' already exists. Do you want to overwrite it? [Y/n] "
		"Create: Failed to remove regular file `/bin/bash': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --backup .backup --filetype regular /bin/cat /bin/ls.                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-b", ".backup", "-fregular", "/bin/cat", "/bin/ls", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to rename regular file `/bin/cat' to `/bin/cat.backup': Permission denied." TAIL
		"Create: Failed to rename regular file `/bin/ls' to `/bin/ls.backup': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --clobber --filetype regular /bin/cat /bin/ls.                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--clobber", "-fregular", "/bin/cat", "/bin/ls", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to remove regular file `/bin/cat': Permission denied." TAIL
		"Create: Failed to remove regular file `/bin/ls': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype hardlink /root/.bashrc Bashrc1 Bashrc2.                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--filetype", "hardlink", "Bashrc1", "Bashrc2",  "--target", "/root/.bashrc", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to create hard link `Bashrc1': Permission denied." TAIL
		"Create: Failed to create hard link `Bashrc2': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--help", NULL },
		NULL,
		NULL,
		"",
		"",
		CreateHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Create -h.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-h", NULL },
		NULL,
		NULL,
		"",
		"",
		CreateHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Create --version.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "--version", NULL },
		NULL,
		NULL,
		"",
		"",
		CreateInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Create -V.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, CREATE, "-V", NULL },
		NULL,
		NULL,
		"",
		"",
		CreateInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Create --mode 700 --filetype fifo --verbose `CreateFolder/OutputPipe'.                              |
	//+=====================================================================================================+
	{
		char Output[] = "CreateFolder/Output/Pipe";
		char Remove[] = "CreateFolder";

		Error = BifrostRemove(&Heap[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test directory `%s': %s.\n", Remove, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-m700", "-f", "fifo", "--verbose", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Failed to open target directory `CreateFolder/Output': No such file or directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		//+=============================================================================================+
		//| Create --mode 700 --filetype fifo --verbose `CreateFolder/OutputPipe' --parent.             |
		//+=============================================================================================+
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-m700", "-f", "fifo", "--verbose", Output, "--parent", NULL },
			NULL,
			NULL,
			"",
			"",
			"Create: Created named pipe `CreateFolder/Output/Pipe'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Error = BifrostRemove(&Heap[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test directory `%s': %s.\n", Remove, strerror(-Error));
			return;
		}
	}

	//+=====================================================================================================+
	//| Create --mode 233 --filetype symlink --target Cake.c `Output'.                                      |
	//+=====================================================================================================+
	{
		struct stat Stat = { 0 };

		char Output[] = "CreateOutputFile";
		char Backup[] = "CreateOutputFile.bak";

		//+=============================================================================================+
		//| Create --mode 233 --filetype symlink --target Cake.c `Output'.                              |
		//+=============================================================================================+
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "--mode", "232", "--filetype", "symlink", "--target", "Cake.c", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Failed to set mode `232' for symbolic link `CreateOutputFile': Operation not supported." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (lstat(Output, &Stat) < 0 || Stat.st_mode != (S_IFLNK | 0777)) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to stat `%s'.\n", Output);
			return;
		}

		//+=============================================================================================+
		//| Create --mode 233 --filetype symlink --target Cake.c --clobber `Output'.                    |
		//+=============================================================================================+
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-m", "232", "-fsymlink", "-tCake.c", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Failed to create symbolic link `CreateOutputFile': File exists." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (lstat(Output, &Stat) < 0 || Stat.st_mode != (S_IFLNK | 0777)) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to stat `%s'.\n", Output);
			return;
		}

		//+=============================================================================================+
		//| Create --mode 233 --filetype symlink --target Cake.c --clobber `Output'.                    |
		//+=============================================================================================+
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-m232", "-f", "symlink", "-tCake.c", "--clobber", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Failed to set mode `232' for symbolic link `CreateOutputFile': Operation not supported." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (lstat(Output, &Stat) < 0 || Stat.st_mode != (S_IFLNK | 0777)) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to stat `%s'.\n", Output);
			return;
		}

		//+=============================================================================================+
		//| Create --mode 233 --filetype directory --target Cake.c --clobber --verbose `Output'.        |
		//+=============================================================================================+
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-m232", "-f", "directory", "-tCake.c", "-cv", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: The `-t' option cannot be specified with the `-f:directory' directive." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		//+=============================================================================================+
		//| Create --mode 233 --filetype directory --clobber --verbose `Output'.                        |
		//+=============================================================================================+
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-m232", "-f", "directory", "-cv", Output, NULL },
			NULL,
			NULL,
			"",
			"",
			"Create: Created directory `CreateOutputFile'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		if (lstat(Output, &Stat) < 0 || Stat.st_mode != (S_IFDIR | 0232)) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to stat `%s'.\n", Output);
			return;
		}

		//+=============================================================================================+
		//| Create --mode 7771 --filetype fifo --target Cake.c --clobber --verbose `Output'.            |
		//+=============================================================================================+
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-m7771", "-f", "fifo", "-tCake.c", "-c", "--verbose", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: The `-t' option cannot be specified with the `-f:fifo' directive." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		//+=============================================================================================+
		//| Create --mode 7771 --filetype fifo --clobber --verbose `Output'.                            |
		//+=============================================================================================+
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-m7771", "-f", "fifo", "-c", "--verbose", Output, NULL },
			NULL,
			NULL,
			"",
			"",
			"Create: Created named pipe `CreateOutputFile'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		if (lstat(Output, &Stat) < 0 || Stat.st_mode != (S_IFIFO | 07771)) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to stat `%s'.\n", Output);
			return;
		}

		//+=============================================================================================+
		//| Create --mode 0700 --filetype fifo --backup .bak --verbose `Output'.                        |
		//+=============================================================================================+
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-m0700", "-f", "fifo", "-b", ".bak", "--verbose", Output, NULL },
			NULL,
			NULL,
			"",
			"",
			"Create: Created named pipe `CreateOutputFile' (Backup: `CreateOutputFile.bak')." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		if (lstat(Backup, &Stat) < 0 || Stat.st_mode != (S_IFIFO | 07771)) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to stat `%s'.\n", Backup);
			return;
		}

		if (lstat(Output, &Stat) < 0 || Stat.st_mode != (S_IFIFO | 0700)) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to stat `%s'.\n", Output);
			return;
		}

		if (unlink(Output) < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove `%s': %s.\n", Output, strerror(errno));
			return;
		}

		if (unlink(Backup) < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove `%s': %s.\n", Backup, strerror(errno));
			return;
		}
	}

	//+=====================================================================================================+
	//| Create --mode 701 --filetype --verbose regular --target Cake.c `Output...'.                         |
	//+=====================================================================================================+
	{
		struct stat Stat = { 0 };
		char *Output[] = { "CreateOutputFile1", "CreateOutputFile2", "CreateOutputFile3" };

		//+=============================================================================================+
		//| Create --mode 701 --filetype --verbose regular --target Cake.c `Output...'.                 |
		//+=============================================================================================+
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "--mode", "0701", "--filetype", "regular", "--verbose", Output[0], Output[1], Output[2], NULL },
			NULL,
			NULL,
			"",
			"",
			"Create: Created regular file `CreateOutputFile1'." TAIL
			"Create: Created regular file `CreateOutputFile2'." TAIL
			"Create: Created regular file `CreateOutputFile3'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		for (size_t Index = 0; Index < sizeof(Output) / sizeof(Output[0]); Index += 1) {
			if (lstat(Output[Index], &Stat) < 0 || Stat.st_mode != (S_IFREG | 0701)) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to stat `%s'.\n", Output[Index]);
				return;
			}
		}

		//+=============================================================================================+
		//| Create --filetype hardlink --verbose --target Cake.c --clobber, `Output...'.                |
		//+=============================================================================================+
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "--filetype", "hardlink", "--verbose", "--target", "Cake.c", "-c",  Output[0], Output[1], Output[2], NULL },
			NULL,
			NULL,
			"",
			"",
			"Create: Created hard link `CreateOutputFile1' to `Cake.c'." TAIL
			"Create: Created hard link `CreateOutputFile2' to `Cake.c'." TAIL
			"Create: Created hard link `CreateOutputFile3' to `Cake.c'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		for (size_t Index = 0; Index < sizeof(Output) / sizeof(Output[0]); Index += 1) {
			if (lstat(Output[Index], &Stat) < 0 || Stat.st_mode != (S_IFREG | 0644)) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to stat `%s'.\n", Output[Index]);
				return;
			}

			if (unlink(Output[Index]) < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove `%s': %s.\n", Output[Index], strerror(errno));
				return;
			}
		}
	}
}

int main(void) {
	RunTest__(TestHeap);

	for (size_t Index = 0; Index < TEST_HEAP_MAX; Index += 1) {
		BifrostFree(TestHeap[Index].Ptr, TestHeap[Index].Cap, 1, BIFROST_MEM_ZEROED);
	}

	return 0;
}
