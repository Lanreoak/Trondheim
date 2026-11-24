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

#include <errno.h>
#include <string.h>

#include "Create.h"
#include "Remove.h"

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
		"| Running Remove tests.                                                                                         |\n"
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
	//| Remove --/help.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Remove: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove --help=sdsd.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "--help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Remove: `--help' was specified with an unexpected argument `sdsd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Remove --/help=sdsd.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "--/help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Remove: `--help' was specified with an unexpected argument `sdsd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Remove --does-not-exist.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "--does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Remove: Unrecognized option `--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Remove --.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "--", NULL },
		NULL,
		NULL,
		"",
		"Remove: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove --/.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "--/", NULL },
		NULL,
		NULL,
		"",
		"Remove: Unrecognized option `--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Remove --/does-not-exist.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "--/does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Remove: Unrecognized option `--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Remove -/.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "-/", NULL },
		NULL,
		NULL,
		"",
		"Remove: Unrecognized option `-/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Remove -esd.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "-esd", NULL },
		NULL,
		NULL,
		"",
		"Remove: Unrecognized option `-e' in `-esd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Remove --verbose.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Remove: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove --verbose.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "-v", NULL },
		NULL,
		NULL,
		"",
		"Remove: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove --verbose /bin/bash.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "-v", "/bin/bash", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"Remove: Are you sure you want to delete regular file `/bin/bash'? [Y/n] ",
		"Remove: Skipped regular file `/bin/bash'." TAIL,
		TRONDHEIM_EXIT_USERERR
	);

	//+=====================================================================================================+
	//| Remove /bin/bash.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "/bin/bash", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"Remove: Are you sure you want to delete regular file `/bin/bash'? [Y/n] ",
		"",
		TRONDHEIM_EXIT_USERERR
	);

	//+=====================================================================================================+
	//| Remove /bin/bash.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "/bin/bash", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"Remove: Are you sure you want to delete regular file `/bin/bash'? [Y/n] ",
		"",
		TRONDHEIM_EXIT_USERERR
	);

	//+=====================================================================================================+
	//| Remove /bin/bash.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "/bin/bash", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Remove: Are you sure you want to delete regular file `/bin/bash'? [Y/n] "
		"Remove: Failed to remove regular file `/bin/bash': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove /bin.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "/bin", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Remove: Are you sure you want to delete symbolic link `/bin'? [Y/n] "
		"Remove: Failed to remove symbolic link `/bin': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove /bin/.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "/bin/", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Remove: Are you sure you want to delete directory `/bin/'? [Y/n] "
		"Remove: Failed to remove directory `/bin/': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove /bin/..                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "/bin/.", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Remove: Are you sure you want to delete directory `/bin/.'? [Y/n] "
		"Remove: Failed to remove directory `/bin/.': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove ..                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "././", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"Remove: Cannot remove the current directory `././': Operation not permitted." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove ..                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "././", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Remove: Cannot remove the current directory `././': Operation not permitted." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove ../..                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "../.", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Remove: Cannot remove the parent directory `../.': Operation not permitted." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove ../..                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "../.", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Remove: Cannot remove the parent directory `../.': Operation not permitted." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove /bin/bash /bin/ls /bin/cat --verbose --clobber.                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "/bin/bash", "/bin/ls", "/bin/cat", "-vc", NULL },
		NULL,
		NULL,
		"",
		"Remove: Failed to remove regular file `/bin/bash': Permission denied." TAIL
		"Remove: Failed to remove regular file `/bin/ls': Permission denied." TAIL
		"Remove: Failed to remove regular file `/bin/cat': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove /bin/bash /bin/ls /bin/cat --verbose.                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "/bin/bash", "/bin/ls", "/bin/cat", "-v", NULL },
		NULL,
		NULL,
		"",
		"Remove: Are you sure you want to delete regular file `/bin/bash'? [Y/n] "
		"Remove: Failed to enable interactive prompt: Resource temporarily unavailable." TAIL
		"Remove: Are you sure you want to delete regular file `/bin/ls'? [Y/n] "
		"Remove: Failed to enable interactive prompt: Resource temporarily unavailable." TAIL
		"Remove: Are you sure you want to delete regular file `/bin/cat'? [Y/n] "
		"Remove: Failed to enable interactive prompt: Resource temporarily unavailable." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove  --verbose.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, REMOVE, "", "-v", NULL },
		NULL,
		NULL,
		"",
		"Remove: Failed to extract dirname from filepath `': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Remove new --clobber --verbose.                                                                     |
	//+=====================================================================================================+
	{
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-fsymlink", "-t/bin/bash", "new", "-cv", NULL },
			NULL,
			NULL,
			"",
			"",
			"Create: Created symbolic link `new' to `/bin/bash'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, REMOVE, "new", "-cv", NULL },
			NULL,
			NULL,
			"",
			"",
			"Remove: Removed symbolic link `new'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);
	}
}

int main(void) {
	RunTest__(TestHeap);

	for (size_t Index = 0; Index < TEST_HEAP_MAX; Index += 1) {
		BifrostFree(TestHeap[Index].Ptr, TestHeap[Index].Cap, 1, BIFROST_MEM_ZEROED);
	}

	return 0;
}
