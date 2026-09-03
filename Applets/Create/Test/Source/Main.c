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

#if !defined(_POSIX_C_SOURCE)
	#define _POSIX_C_SOURCE (200809L)
#endif

#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "Create.h"

#if defined(_WIN32)
	#define BIN "./Build/Trondheim.exe", "Create"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/Trondheim", "Create"
	#define TAIL "\n"
#endif

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Create tests.                                                                                         |\n"
		"+===============================================================================================================+\n"
	);

	//+=====================================================================================================+
	//| Create --/help.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Create: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --help=sdsd.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Create: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create --/help=sdsd.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Create: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create --does-not-exist.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Create: Unrecognized option '--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create --.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", NULL },
		NULL,
		NULL,
		"",
		"Create: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --/.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/", NULL },
		NULL,
		NULL,
		"",
		"Create: Unrecognized option '--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create --/does-not-exist.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Create: Unrecognized option '--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create -/.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/", NULL },
		NULL,
		NULL,
		"",
		"Create: Invalid option -- '/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create -esd.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-esd", NULL },
		NULL,
		NULL,
		"",
		"Create: Invalid option -- 'e'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create --verbose.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Create: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --verbose.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-v", NULL },
		NULL,
		NULL,
		"",
		"Create: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --backup.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--backup", NULL },
		NULL,
		NULL,
		"",
		"Create: An argument is required for '--backup' but none was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Create --backup ~ --backup ~.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--backup", "~", "-b", "~", NULL },
		NULL,
		NULL,
		"",
		"Create: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --backup ~ --backup .bak.                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--backup", "~", "-b", ".bak", NULL },
		NULL,
		NULL,
		"",
		"Create: Cannot proceed: '-b:.bak' conflicts with previous directive '--backup:~'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --target /bin/bash --backup /bin/cat.                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-t", "/bin/bash", "--target", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"Create: Cannot proceed: '--target:/bin/cat' conflicts with previous directive '-t:/bin/bash'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --device-number 0,1 --device-number 23,1.                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--device-number", "0,1", "-d23,1", NULL },
		NULL,
		NULL,
		"",
		"Create: Cannot proceed: '-d:23,1' conflicts with previous directive '--device-number:0,1'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --device-number -1,11.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--device-number=-1,11", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive '--device-number:-1,11': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --device-number 0,11,.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-d0,11,", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive '-d:0,11,': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --owner 0:11:.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-o0:11:", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive '-o:0:11:': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --owner -1:11.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--owner=-1:11", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive '--owner:-1:11': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype block --filetype char.                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-fblock", "-fchar", NULL },
		NULL,
		NULL,
		"",
		"Create: Cannot proceed: '-f:char' conflicts with previous directive '-f:block'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype bloc.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--filetype=bloc", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive '--filetype:bloc': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --mode 077771                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--mode", "077771", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive '--mode:077771': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --mode -1                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-m-1", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive '-m:-1': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --mode 07778                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--mode", "07778", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to parse directive '--mode:07778': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype regular .                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-fregular", "", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to create regular file '': No such file or directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype regular Build.c --interactive.                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-fregular", "Build.c", "--interactive", "--verbose", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"Create: Do you want to overwrite 'Build.c'? Create: Not replacing 'Build.c'." TAIL,
		"",
		TRONDHEIM_EXIT_USERERR
	);

#if defined (_WIN32)

	//+=====================================================================================================+
	//| Create --mode 233 --filetype symlink --target Build.c 'Output'.                                     |
	//+=====================================================================================================+
	{
		char Output[] = "CreateOutputFile";

		//+=============================================================================================+
		//| Create --mode 233 --filetype symlink --target Build.c 'Output'.                             |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--mode", "232", "--filetype", "symlink", "--target", "Build.c", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Cannot proceed: The '--filetype:symlink' directive is not supported on Windows." TAIL,
			"",
			TRONDHEIM_EXIT_HOSTERR
		);

		if (stat(Output, &(struct stat) { 0 }) == 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Fatal error: %s Should not exist.\n", Output);
			abort();
		}

		//+=============================================================================================+
		//| Create --filetype block --device-number 10,22 'Output'.                                     |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "-f", "block", "--device-number", "10,22", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Cannot proceed: The '-f:block' directive is not supported on Windows." TAIL,
			"",
			TRONDHEIM_EXIT_HOSTERR
		);

		if (stat(Output, &(struct stat) { 0 }) == 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Fatal error: %s Should not exist.\n", Output);
			abort();
		}

		//+=============================================================================================+
		//| Create --mode 233 --filetype regular 'Output'.                                              |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--mode", "232", "--filetype", "regular", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Cannot proceed: The '--mode' option is not supported on Windows." TAIL,
			"",
			TRONDHEIM_EXIT_HOSTERR
		);

		if (stat(Output, &(struct stat) { 0 }) == 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Fatal error: %s Should not exist.\n", Output);
			abort();
		}

		//+=============================================================================================+
		//| Create --owner 1000:1000 --filetype regular 'Output'.                                       |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--owner", "1000:1000", "--filetype", "regular", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Cannot proceed: The '--owner' option is not supported on Windows." TAIL,
			"",
			TRONDHEIM_EXIT_HOSTERR
		);

		if (stat(Output, &(struct stat) { 0 }) == 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Fatal error: %s Should not exist.\n", Output);
			abort();
		}
	}

//+=============================================================================================================+
//| #if !defined(_WIN32).                                                                                       |
//+=============================================================================================================+
#else

	//+=====================================================================================================+
	//| Create --backup .backup --filetype regular /bin/cat /bin/ls.                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-b", ".backup", "-fregular", "/bin/cat", "/bin/ls", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to rename '/bin/cat' to '/bin/cat.backup': Permission denied." TAIL
		"Create: Failed to rename '/bin/ls' to '/bin/ls.backup': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --clobber --filetype regular /bin/cat /bin/ls.                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--clobber", "-fregular", "/bin/cat", "/bin/ls", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to overwrite '/bin/cat': Permission denied." TAIL
		"Create: Failed to overwrite '/bin/ls': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --filetype hardlink /root/.bashrc Bashrc1 Bashrc2.                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--filetype", "hardlink", "Bashrc1", "Bashrc2",  "--target", "/root/.bashrc", NULL },
		NULL,
		NULL,
		"",
		"Create: Failed to create hard link 'Bashrc1': Permission denied." TAIL
		"Create: Failed to create hard link 'Bashrc2': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Create --help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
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
		Heap,
		(char *[]) { BIN, "-h", NULL },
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
		Heap,
		(char *[]) { BIN, "--version", NULL },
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
		Heap,
		(char *[]) { BIN, "-V", NULL },
		NULL,
		NULL,
		"",
		"",
		CreateInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Create --mode 233 --filetype symlink --target Build.c 'Output'.                                     |
	//+=====================================================================================================+
	{
		struct stat Stat = { 0 }; char Output[] = "CreateOutputFile"; char Backup[] = "CreateOutputFile.bak";

		//+=============================================================================================+
		//| Create --mode 233 --filetype symlink --target Build.c 'Output'.                             |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--mode", "232", "--filetype", "symlink", "--target", "Build.c", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Failed to set mode '232' for symbolic link 'CreateOutputFile': Operation not supported." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (lstat(Output, &Stat) < 0 || Stat.st_mode != (S_IFLNK | 0777)) {
			abort();
		}

		//+=============================================================================================+
		//| Create --mode 233 --filetype symlink --target Build.c --clobber 'Output'.                   |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "-m", "232", "-fsymlink", "-tBuild.c", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Failed to create symbolic link 'CreateOutputFile': File exists." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (lstat(Output, &Stat) < 0 || Stat.st_mode != (S_IFLNK | 0777)) {
			abort();
		}

		//+=============================================================================================+
		//| Create --mode 233 --filetype symlink --target Build.c --clobber 'Output'.                   |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "-m232", "-f", "symlink", "-tBuild.c", "--clobber", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Failed to set mode '232' for symbolic link 'CreateOutputFile': Operation not supported." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (lstat(Output, &Stat) < 0 || Stat.st_mode != (S_IFLNK | 0777)) {
			abort();
		}

		//+=============================================================================================+
		//| Create --mode 233 --filetype directory --target Build.c --clobber --verbose 'Output'.       |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "-m232", "-f", "directory", "-tBuild.c", "-cv", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Cannot proceed: The '-t' option cannot be specified with the '-f:directory' directive." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		//+=============================================================================================+
		//| Create --mode 233 --filetype directory --clobber --verbose 'Output'.                        |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "-m232", "-f", "directory", "-cv", Output, NULL },
			NULL,
			NULL,
			"",
			"",
			"Create: Created directory 'CreateOutputFile'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		if (lstat(Output, &Stat) < 0 || Stat.st_mode != (S_IFDIR | 0232)) {
			abort();
		}

		//+=============================================================================================+
		//| Create --mode 7771 --filetype fifo --target Build.c --clobber --verbose 'Output'.           |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "-m7771", "-f", "fifo", "-tBuild.c", "-c", "--verbose", Output, NULL },
			NULL,
			NULL,
			"",
			"Create: Cannot proceed: The '-t' option cannot be specified with the '-f:fifo' directive." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		//+=============================================================================================+
		//| Create --mode 7771 --filetype fifo --clobber --verbose 'Output'.                            |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "-m7771", "-f", "fifo", "-c", "--verbose", Output, NULL },
			NULL,
			NULL,
			"",
			"",
			"Create: Created named pipe 'CreateOutputFile'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		if (lstat(Output, &Stat) < 0 || Stat.st_mode != (S_IFIFO | 07771)) {
			abort();
		}

		//+=============================================================================================+
		//| Create --mode 7771 --filetype fifo --backup .bak --verbose 'Output'.                        |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "-m0700", "-f", "fifo", "-b", ".bak", "--verbose", Output, NULL },
			NULL,
			NULL,
			"",
			"",
			"Create: Created named pipe 'CreateOutputFile' (Backup: 'CreateOutputFile.bak')." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		if (lstat(Backup, &Stat) < 0 || Stat.st_mode != (S_IFIFO | 07771) || lstat(Output, &Stat) < 0 || Stat.st_mode != (S_IFIFO | 0700)) {
			abort();
		}

		if (unlink(Output) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.\n", CREATE, Output, strerror(errno));
			abort();
		}

		if (unlink(Backup) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.\n", CREATE, Backup, strerror(errno));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Create --mode 701 --filetype --verbose regular --target Build.c 'Output...'.                        |
	//+=====================================================================================================+
	{
		struct stat Stat = { 0 }; char *Output[] = { "CreateOutputFile1", "CreateOutputFile2", "CreateOutputFile3" };

		//+=============================================================================================+
		//| Create --mode 701 --filetype --verbose regular --target Build.c 'Output...'.                |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--mode", "0701", "--filetype", "regular", "--verbose", Output[0], Output[1], Output[2], NULL },
			NULL,
			NULL,
			"",
			"",
			"Create: Created regular file 'CreateOutputFile1'." TAIL
			"Create: Created regular file 'CreateOutputFile2'." TAIL
			"Create: Created regular file 'CreateOutputFile3'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		for (size_t Index = 0; Index < sizeof(Output) / sizeof(Output[0]); Index += 1) {
			if (lstat(Output[Index], &Stat) < 0 || Stat.st_mode != (S_IFREG | 0701)) {
				abort();
			}
		}

		//+=============================================================================================+
		//| Create --filetype hardlink --verbose --target Build.c --clobber, 'Output...'.               |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--filetype", "hardlink", "--verbose", "--target", "Build.c", "-c",  Output[0], Output[1], Output[2], NULL },
			NULL,
			NULL,
			"",
			"",
			"Create: Created hard link 'CreateOutputFile1'." TAIL
			"Create: Created hard link 'CreateOutputFile2'." TAIL
			"Create: Created hard link 'CreateOutputFile3'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		for (size_t Index = 0; Index < sizeof(Output) / sizeof(Output[0]); Index += 1) {
			if (lstat(Output[Index], &Stat) < 0 || Stat.st_mode != (S_IFREG | 0644)) {
				abort();
			}

			if (unlink(Output[Index]) < 0) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.\n", CREATE, Output[Index], strerror(errno));
				abort();
			}
		}
	}

//+=============================================================================================================+
//| _WIN32.                                                                                                     |
//+=============================================================================================================+
#endif
}

int main(void) {
	struct BifrostHeap Heap = { 0 };
	return RunTest__(&Heap), BifrostMemFree(Heap.Ptr, Heap.Cap, 1, BIFROST_MEM_ZEROED), 0;
}
