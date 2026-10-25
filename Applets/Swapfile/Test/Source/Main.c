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

#include <errno.h>
#include <string.h>

#include "Swapfile.h"

#define TAIL "\n"

static void RunTest__(struct BifrostHeap Stack[]) {
	(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Swapfile tests.                                                                                       |\n"
		"+===============================================================================================================+\n"
	);

	int Error = BifrostExecPath(&Stack[0]);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to resolve current executable filepath: %s.\n", strerror(-Error));
		return;
	}

	Error = BifrostDirname(&Stack[1], Stack[0].Ptr);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[1], STDERR_FILENO, 0, "Failed to extract '%s' basename: %s.\n", Stack[0].Ptr, strerror(-Error));
		return;
	}

	Error = BifrostHeapAppend(&Stack[1], "%s%s", (Stack[1].Ptr[Stack[1].Len - 1] == BIFROST_PATHSEP[0]) ? "" : BIFROST_PATHSEP, TRONDHEIM);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to append test executable filepath: %s.\n", strerror(-Error));
		return;
	}

	//+=====================================================================================================+
	//| Swapfile --/help.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --help=sdsd.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile --/help=sdsd.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--/help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile --does-not-exist.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Unrecognized option '--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile --.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --/.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--/", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Unrecognized option '--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile --/does-not-exist.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--/does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Unrecognized option '--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile -/.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "-/", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Invalid option -- '/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile -esd.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "-esd", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Invalid option -- 'e'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile --verbose.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --verbose.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "-v", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --help.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--help", NULL },
		NULL,
		NULL,
		"",
		"",
		SwapfileHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Swapfile -h.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "-h", NULL },
		NULL,
		NULL,
		"",
		"",
		SwapfileHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Swapfile --version.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--version", NULL },
		NULL,
		NULL,
		"",
		"",
		SwapfileInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Swapfile -V.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "-V", NULL },
		NULL,
		NULL,
		"",
		"",
		SwapfileInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Swapfile --priority <PRIORITY>.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--priority", "32768", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to parse directive '--priority:32768': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --priority <PRIORITY>.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--priority=-1", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to parse directive '--priority:-1': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --priority <PRIORITY>.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--priority", "0", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --priority <PRIORITY>.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--priority", "32767", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "20000000000000000000000000g", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to parse directive '--size:20000000000000000000000000g': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "1024g", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "1025g", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to parse directive '--size:1025g': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "1024m", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Cannot proceed: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "1025m", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to parse directive '--size:1025m': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "1024k", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to parse directive '--size:1024k': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "1024t", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to parse directive '--size:1024t': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "1024", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to parse directive '--size:1024': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", " ", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to parse directive '--size: ': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: An argument is required for '--size' but none was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "m", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to parse directive '--size:m': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size 202m /Swapfile.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "202m", "/Swapfile", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to create empty file '/Swapfile': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size 202m /Swapfile/.                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "202m", "/Swapfile/", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to create empty file '/Swapfile/': Is a directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size 202m /Swapfile --parent.                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "202m", "/Swapfile", "--parent", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to create empty file '/Swapfile': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size 202m /Swapfile/ --parent.                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "202m", "/Swapfile/", "--parent", NULL },
		NULL,
		NULL,
		"",
		"Swapfile: Failed to create empty file '/Swapfile/': Is a directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size 230m 'Output'.                                                                      |
	//+=====================================================================================================+
	{
		char Output[] = "TestSwapfile";

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "230m", Output, Output, NULL },
			NULL,
			NULL,
			"",
			"Swapfile: Unexpected argument 'TestSwapfile'." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "230mib", Output, NULL },
			NULL,
			NULL,
			"",
			"Swapfile: Failed to create swapfile 'TestSwapfile': Operation not permitted." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "230mb", Output, NULL },
			NULL,
			NULL,
			"",
			"Swapfile: Failed to create empty file 'TestSwapfile': File exists." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "2g", "--clobber", Output, NULL },
			NULL,
			NULL,
			"",
			"Swapfile: Failed to create swapfile 'TestSwapfile': Operation not permitted." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(&Stack[0], Output, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove '%s': %s.\n", Output, strerror(-Error));
			return;
		}
	}

	//+=====================================================================================================+
	//| Swapfile --size <SIZE> --parent 'Output'.                                                           |
	//+=====================================================================================================+
	{
		char Output[] = "TestDirectory/TestSwapfile";

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "99m", "--parent", Output, NULL },
			NULL,
			NULL,
			"",
			"Swapfile: Failed to parse directive '--size:99m': Numerical result out of range." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "100M", Output, NULL },
			NULL,
			NULL,
			"",
			"Swapfile: Failed to open target directory 'TestDirectory': No such file or directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "100mIB", "--parent", "--priority=23232", Output, NULL },
			NULL,
			NULL,
			"",
			"Swapfile: Failed to create swapfile 'TestDirectory/TestSwapfile': Operation not permitted." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "100mIB", "--parent", "--interactive", "--priority=23232", Output, NULL },
			NULL,
			NULL,
			"y" TAIL,
			"Swapfile: Do you want to overwrite 'TestDirectory/TestSwapfile'? Swapfile: Failed to create swapfile 'TestDirectory/TestSwapfile': Operation not permitted." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, SWAPFILE, "--size", "100mIB", "--parent", "-v", "--interactive", "--priority=23232", Output, NULL },
			NULL,
			NULL,
			"n" TAIL,
			"Swapfile: Do you want to overwrite 'TestDirectory/TestSwapfile'? Swapfile: Not replacing 'TestDirectory/TestSwapfile'." TAIL,
			"",
			TRONDHEIM_EXIT_USERERR
		);

		Error = BifrostRemove(&Stack[0], "TestDirectory", BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove '%s': %s.\n", Output, strerror(-Error));
			return;
		}
	}
}

int main(void) {
	struct BifrostHeap Stack[] = {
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

	RunTest__(Stack);

	for (size_t Index = 0; Index < sizeof(Stack) / sizeof(Stack[0]); Index += 1) {
		BifrostFree(Stack[Index].Ptr, Stack[Index].Cap, 1, BIFROST_MEM_ZEROED);
	}

	return 0;
}
