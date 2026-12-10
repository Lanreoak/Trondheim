//+=============================================================================================================+
//| Copyright (C) 2024-2026 Kolade Ayomide                                                                      |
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
#include "Delete.h"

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
	(void)BifrostHeapWrite(
		&Heap[0],
		STDERR_FILENO,
		0,
		"+===============================================================================================================+\n"
		"| Running Delete tests.                                                                                         |\n"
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
	//| Delete --/help.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Delete: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete --help=sdsd.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "--help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Delete: Unexpected argument `sdsd' specified with `--help'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Delete --/help=sdsd.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "--/help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Delete: Unexpected argument `sdsd' specified with `--help'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Delete --does-not-exist.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "--does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Delete: Unrecognized option `--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Delete --.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "--", NULL },
		NULL,
		NULL,
		"",
		"Delete: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete --/.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "--/", NULL },
		NULL,
		NULL,
		"",
		"Delete: Unrecognized option `--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Delete --/does-not-exist.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "--/does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Delete: Unrecognized option `--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Delete -/.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "-/", NULL },
		NULL,
		NULL,
		"",
		"Delete: Invalid option -- `/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Delete -esd.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "-esd", NULL },
		NULL,
		NULL,
		"",
		"Delete: Invalid option -- `e'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Delete --verbose.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Delete: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete --verbose.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "-v", NULL },
		NULL,
		NULL,
		"",
		"Delete: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete --verbose /bin/bash.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "-v", "/bin/bash", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"Delete: Are you sure you want to delete regular file `/bin/bash'? [Y/n] ",
		"Delete: Skipped regular file `/bin/bash'." TAIL,
		TRONDHEIM_EXIT_USERERR
	);

	//+=====================================================================================================+
	//| Delete /bin/bash.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "/bin/bash", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"Delete: Are you sure you want to delete regular file `/bin/bash'? [Y/n] ",
		"",
		TRONDHEIM_EXIT_USERERR
	);

	//+=====================================================================================================+
	//| Delete /bin/bash.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "/bin/bash", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"Delete: Are you sure you want to delete regular file `/bin/bash'? [Y/n] ",
		"",
		TRONDHEIM_EXIT_USERERR
	);

	//+=====================================================================================================+
	//| Delete /bin/bash.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "/bin/bash", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Delete: Are you sure you want to delete regular file `/bin/bash'? [Y/n] "
		"Delete: Failed to delete regular file `/bin/bash': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete /bin.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "/bin", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Delete: Are you sure you want to delete symbolic link `/bin'? [Y/n] "
		"Delete: Failed to delete symbolic link `/bin': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete /bin/.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "/bin/", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Delete: Are you sure you want to delete directory `/bin/'? [Y/n] "
		"Delete: Failed to delete directory `/bin/': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete /bin/..                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "/bin/.", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Delete: Are you sure you want to delete directory `/bin/.'? [Y/n] "
		"Delete: Failed to delete directory `/bin/.': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete ..                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "././", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"Delete: Cannot delete the current directory `././': Operation not permitted." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete ..                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "././", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Delete: Cannot delete the current directory `././': Operation not permitted." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete ../..                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "../.", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Delete: Cannot delete the parent directory `../.': Operation not permitted." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete ../..                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "../.", NULL },
		NULL,
		NULL,
		"y" TAIL,
		"Delete: Cannot delete the parent directory `../.': Operation not permitted." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete /bin/bash /bin/ls /bin/cat --verbose --clobber.                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "/bin/bash", "/bin/ls", "/bin/cat", "-vc", NULL },
		NULL,
		NULL,
		"",
		"Delete: Failed to delete regular file `/bin/bash': Permission denied." TAIL
		"Delete: Failed to delete regular file `/bin/ls': Permission denied." TAIL
		"Delete: Failed to delete regular file `/bin/cat': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete /bin/bash /bin/ls /bin/cat --verbose.                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "/bin/bash", "/bin/ls", "/bin/cat", "-v", NULL },
		NULL,
		NULL,
		"",
		"Delete: Are you sure you want to delete regular file `/bin/bash'? [Y/n] "
		"Delete: Failed to enable interactive prompt: Resource temporarily unavailable." TAIL
		"Delete: Are you sure you want to delete regular file `/bin/ls'? [Y/n] "
		"Delete: Failed to enable interactive prompt: Resource temporarily unavailable." TAIL
		"Delete: Are you sure you want to delete regular file `/bin/cat'? [Y/n] "
		"Delete: Failed to enable interactive prompt: Resource temporarily unavailable." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete  --verbose.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, DELETE, "", "-v", NULL },
		NULL,
		NULL,
		"",
		"Delete: Failed to extract dirname from filepath `': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Delete new --clobber --verbose.                                                                     |
	//+=====================================================================================================+
	{
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-fsymlink", "-t/bin/bash", "new", "A", "-c", NULL },
			NULL,
			NULL,
			"",
			"",
			"",
			TRONDHEIM_EXIT_SUCCESS
		);

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, DELETE, "new", "A", "-cv", NULL },
			NULL,
			NULL,
			"",
			"",
			"Delete: Deleted symbolic link `new'." TAIL
			"Delete: Deleted symbolic link `A'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);
	}

	//+=====================================================================================================+
	//| Delete <LONG_PATH> --clobber.                                                                       |
	//+=====================================================================================================+
	{
		char Delete[] = { "Path" };
		char Create[] = {
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/"
			"Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/Path/File"
		};

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-fregular", Create, "-pc", NULL },
			NULL,
			NULL,
			"",
			"",
			"",
			TRONDHEIM_EXIT_SUCCESS
		);

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, DELETE, Delete, "-c", NULL },
			NULL,
			NULL,
			"",
			"",
			"",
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
