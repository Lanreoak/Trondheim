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
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

#include "Prune.h"

#define DOMAINS "Test/Prune/Utils/Domains.txt"
#define RESULTS "Test/Prune/Utils"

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
	{
		.Ptr = NULL,
		.Len = 0,
		.Cap = 0,
	},
};

static void PruneReadHelper__(struct BifrostHeap *Heap, const char *Path) {
	int File = BifrostOpen(Heap, Path, O_RDONLY | O_NONBLOCK, 0);

	if (File < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to open `%s': %s.\n", PRUNE, Path, strerror(-File));
		abort();
	}

	int Error = BifrostRead((Heap->Len = 0, Heap), 0, File, BIFROST_IO_SIZEHINT); (void)close(File);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to read from `%s': %s.\n", PRUNE, Path, strerror(-Error));
		abort();
	}
}

static void RunTest__(struct BifrostHeap Heap[static TEST_HEAP_MAX]) {
	(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Prune tests.                                                                                          |\n"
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
	//| Prune --help.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "--help", NULL },
		NULL,
		NULL,
		"",
		"",
		PruneHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Prune -h.                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "-h", NULL },
		NULL,
		NULL,
		"",
		"",
		PruneHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Prune --version.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "--version", NULL },
		NULL,
		NULL,
		"",
		"",
		PruneInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Prune -V.                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "-V", NULL },
		NULL,
		NULL,
		"",
		"",
		PruneInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Prune --help=sdsd.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "--help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Prune: `--help' was specified with an unexpected argument `sdsd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune -- --help.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "--", "--help", NULL },
		NULL,
		NULL,
		"",
		"Prune: No OUTPUT argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --does-not-exist.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "--does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Prune: Unrecognized option `--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune -.                                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "-", NULL },
		NULL,
		NULL,
		"",
		"Prune: No OUTPUT argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune -esd.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "-esd", NULL },
		NULL,
		NULL,
		"",
		"Prune: Unrecognized option `-e' in `-esd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --/help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Prune: No INPUT argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --/help=sdsd.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "--/help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Prune: `--help' was specified with an unexpected argument `sdsd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --parent=test.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "--parent=test", NULL },
		NULL,
		NULL,
		"",
		"Prune: `--parent' was specified with an unexpected argument `test'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --parent=test.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "-p=test", NULL },
		NULL,
		NULL,
		"",
		"Prune: `-p' was specified with an unexpected argument `test'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --/.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "--/", NULL },
		NULL,
		NULL,
		"",
		"Prune: Unrecognized option `--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --/does-not-exist.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "--/does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Prune: Unrecognized option `--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune -/.                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, PRUNE, "-/", NULL },
		NULL,
		NULL,
		"",
		"Prune: Unrecognized option `-/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune CannotExist.txt PruneOutput/Does/Not/Exist.                                                   |
	//+=====================================================================================================+
	{
		char Output[] = "PruneOutput/Does/Not/Exist";
		char Remove[] = "PruneOutput";

		Error = BifrostRemove(&Heap[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test directory `%s': %s.\n", Remove, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, PRUNE, "CannotExist.txt", Output, NULL },
			NULL,
			NULL,
			"",
			"Prune: Failed to create target directory `PruneOutput/Does/Not/Exist': No such file or directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(&Heap[0], Remove, 0);

		if (Error != -ENOENT) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "`%s' Should not exist.\n", Remove);
			return;
		}
	}

	//+=====================================================================================================+
	//| Prune <DOMAINS> --verbose PruneOutput/Does/Not/Exist.                                               |
	//+=====================================================================================================+
	{
		char Output[] = "PruneOutput/Does/Not/Exist";
		char Remove[] = "PruneOutput";

		Error = BifrostRemove(&Heap[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test directory `%s': %s.\n", Remove, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, PRUNE, DOMAINS, "-v", Output, NULL },
			NULL,
			NULL,
			"",
			"Prune: Failed to create target directory `PruneOutput/Does/Not/Exist': No such file or directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(&Heap[0], Remove, 0);

		if (Error != -ENOENT) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "`%s' Should not exist.\n", Remove);
			return;
		}
	}

	//+=====================================================================================================+
	//| Prune <DOMAINS> --verbose PruneOutput/Does/Not/Exist --parent.                                      |
	//+=====================================================================================================+
	{
		char Output[] = "PruneOutput/Does/Not/Exist";
		char Remove[] = "PruneOutput";

		Error = BifrostRemove(&Heap[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test directory `%s': %s.\n", Remove, strerror(-Error));
			return;
		}

		struct { const char *Exp; const char *Act; } Result[] = {
			{
				.Exp = RESULTS "/Prune.txt",
				.Act = "PruneOutput/Does/Not/Exist/Prune.txt",
			},
			{
				.Exp = RESULTS "/Prune-Invalid.txt",
				.Act = "PruneOutput/Does/Not/Exist/Prune-Invalid.txt",
			},
			{
				.Exp = RESULTS "/Prune-Removed.txt",
				.Act = "PruneOutput/Does/Not/Exist/Prune-Removed.txt",
			},
		};

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, PRUNE, DOMAINS, "--verbose", Output, "--parent", NULL },
			NULL,
			NULL,
			"",
			"",
			"Prune: Input: `312995', Invalid: `415', Removed: `10351', Output: `302229'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		for (size_t Index = 0; Index < sizeof(Result) / sizeof(Result[0]); Index += 1) {
			PruneReadHelper__(&Heap[0], Result[Index].Exp), PruneReadHelper__(&Heap[2], Result[Index].Act);

			if (Heap[0].Len != Heap[2].Len || memcmp(Heap[0].Ptr, Heap[2].Ptr, Heap[0].Len) != 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "`%s' and `%s' do not match.\n", Result[Index].Exp, Result[Index].Act);
				return;
			}
		}

		Error = BifrostRemove(&Heap[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test directory `%s': %s.\n", Remove, strerror(-Error));
			return;
		}
	}

	//+=====================================================================================================+
	//| Prune <DOMAINS> --verbose PruneOutput.                                                              |
	//+=====================================================================================================+
	{
		char Output[] = "PruneOutput";
		char Remove[] = "PruneOutput";

		Error = BifrostRemove(&Heap[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test directory `%s': %s.\n", Remove, strerror(-Error));
			return;
		}

		struct { const char *Exp; const char *Act; } Result[] = {
			{
				.Exp = RESULTS "/Prune.txt",
				.Act = "PruneOutput/Prune.txt",
			},
			{
				.Exp = RESULTS "/Prune-Invalid.txt",
				.Act = "PruneOutput/Prune-Invalid.txt",
			},
			{
				.Exp = RESULTS "/Prune-Removed.txt",
				.Act = "PruneOutput/Prune-Removed.txt",
			},
		};

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, PRUNE, DOMAINS, "-v", Output, NULL },
			NULL,
			NULL,
			"",
			"",
			"Prune: Input: `312995', Invalid: `415', Removed: `10351', Output: `302229'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		for (size_t Index = 0; Index < sizeof(Result) / sizeof(Result[0]); Index += 1) {
			PruneReadHelper__(&Heap[0], Result[Index].Exp), PruneReadHelper__(&Heap[2], Result[Index].Act);

			if (Heap[0].Len != Heap[2].Len || memcmp(Heap[0].Ptr, Heap[2].Ptr, Heap[0].Len) != 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "`%s' and `%s' do not match.\n", Result[Index].Exp, Result[Index].Act);
				return;
			}
		}

		Error = BifrostRemove(&Heap[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test directory `%s': %s.\n", Remove, strerror(-Error));
			return;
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
