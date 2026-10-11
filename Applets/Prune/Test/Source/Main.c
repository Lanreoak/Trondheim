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
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

#include "Prune.h"

#define TAIL "\n"
#define MT_DOMAINS "Applets/Prune/Test/Utils/MultiThread/Domains.txt"
#define MT_RESULTS "Applets/Prune/Test/Utils/MultiThread"

#define ST_DOMAINS "Applets/Prune/Test/Utils/SingleThread/Domains.txt"
#define ST_RESULTS "Applets/Prune/Test/Utils/SingleThread"

static void PruneReadHelper__(struct BifrostHeap *Heap, const char *Path) {
	int File = BifrostOpen(Heap, Path, O_RDONLY | O_NONBLOCK, 0, 0);

	if (File < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to open '%s': %s.\n", PRUNE, Path, strerror(-File));
		abort();
	}

	int Error = BifrostRead((Heap->Len = 0, Heap), 0, File, BIFROST_IO_SIZEHINT); (void)close(File);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to read from '%s': %s.\n", PRUNE, Path, strerror(-Error));
		abort();
	}
}

static void RunTest__(struct BifrostHeap Stack[]) {
	(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Prune tests.                                                                                          |\n"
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

	if (Stack[1].Ptr[Stack[1].Len - 1] == BIFROST_PATHSEP[0]) {
		Stack[1].Ptr[Stack[1].Len -= 1] = '\0';
	}

	Error = BifrostHeapAppend(&Stack[1], "%s%s", BIFROST_PATHSEP, TRONDHEIM);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to append test executable filepath: %s.\n", strerror(-Error));
		return;
	}

	//+=====================================================================================================+
	//| Prune --help.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "-h", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--version", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "-V", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Prune: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune -- --help.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--", "--help", NULL },
		NULL,
		NULL,
		"",
		"Prune: Cannot proceed: No OUTPUT argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --does-not-exist.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Prune: Unrecognized option '--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune -.                                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "-", NULL },
		NULL,
		NULL,
		"",
		"Prune: Cannot proceed: No OUTPUT argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune -esd.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "-esd", NULL },
		NULL,
		NULL,
		"",
		"Prune: Invalid option -- 'e'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --/help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Prune: Cannot proceed: No INPUT argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --/help=sdsd.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--/help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Prune: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --parent=test.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--parent=test", NULL },
		NULL,
		NULL,
		"",
		"Prune: '--parent' does not accept any arguments but 'test' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --parent=test.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "-p=test", NULL },
		NULL,
		NULL,
		"",
		"Prune: '-p' does not accept any arguments but 'test' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --/.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--/", NULL },
		NULL,
		NULL,
		"",
		"Prune: Unrecognized option '--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --/does-not-exist.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--/does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Prune: Unrecognized option '--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune -/.                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "-/", NULL },
		NULL,
		NULL,
		"",
		"Prune: Invalid option -- '/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --/threads 655361222323232323232323.                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "-/t=655361222323232323232323", NULL },
		NULL,
		NULL,
		"",
		"Prune: Cannot proceed: No INPUT argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --threads 2040m.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--threads", "2040m", NULL },
		NULL,
		NULL,
		"",
		"Prune: Failed to parse directive '--threads:2040m': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --threads " 2040m".                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--threads= 2040m", NULL },
		NULL,
		NULL,
		"",
		"Prune: Failed to parse directive '--threads: 2040m': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --threads "2040 ".                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--threads=2040 ", NULL },
		NULL,
		NULL,
		"",
		"Prune: Failed to parse directive '--threads:2040 ': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --threads=-2040.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--threads=-2040", NULL },
		NULL,
		NULL,
		"",
		"Prune: Failed to parse directive '--threads:-2040': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --threads 0.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "-t", "0", NULL },
		NULL,
		NULL,
		"",
		"Prune: Failed to parse directive '-t:0': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --threads 1001.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--threads", "1001", NULL },
		NULL,
		NULL,
		"",
		"Prune: Failed to parse directive '--threads:1001': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --threads 65536122.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--threads", "65536122", NULL },
		NULL,
		NULL,
		"",
		"Prune: Failed to parse directive '--threads:65536122': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --threads 655361222323232323232323.                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "-t=655361222323232323232323", NULL },
		NULL,
		NULL,
		"",
		"Prune: Failed to parse directive '-t:655361222323232323232323': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --threads "20 40".                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--threads", "20 40", NULL },
		NULL,
		NULL,
		"",
		"Prune: Failed to parse directive '--threads:20 40': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --threads " ".                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--threads", " ", NULL },
		NULL,
		NULL,
		"",
		"Prune: Failed to parse directive '--threads: ': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --threads "".                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, PRUNE, "--threads=", NULL },
		NULL,
		NULL,
		"",
		"Prune: An argument is required for '--threads' but none was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --threads 8 CannotExist.txt PruneOutput/Does/Not/Exist.                                       |
	//+=====================================================================================================+
	{
		char Output[] = "PruneOutput/Does/Not/Exist";
		char Remove[] = "PruneOutput";

		Error = BifrostRemove(&Stack[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove test directory '%s': %s.\n", Remove, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, PRUNE, "--threads", "8", "CannotExist.txt", Output, NULL },
			NULL,
			NULL,
			"",
			"Prune: Failed to create target directory 'PruneOutput/Does/Not/Exist': No such file or directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(&Stack[0], Remove, 0);

		if (Error != -ENOENT) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "'%s' Should not exist.\n", Remove);
			return;
		}
	}

	//+=====================================================================================================+
	//| Prune <ST_DOMAINS> --verbose PruneOutput/Does/Not/Exist.                                            |
	//+=====================================================================================================+
	{
		char Output[] = "PruneOutput/Does/Not/Exist";
		char Remove[] = "PruneOutput";

		Error = BifrostRemove(&Stack[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove test directory '%s': %s.\n", Remove, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, PRUNE, ST_DOMAINS, "-v", Output, NULL },
			NULL,
			NULL,
			"",
			"Prune: Failed to create target directory 'PruneOutput/Does/Not/Exist': No such file or directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(&Stack[0], Remove, 0);

		if (Error != -ENOENT) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "'%s' Should not exist.\n", Remove);
			return;
		}
	}

	//+=====================================================================================================+
	//| Prune <ST_DOMAINS> --verbose PruneOutput/Does/Not/Exist --parent.                                   |
	//+=====================================================================================================+
	{
		char Output[] = "PruneOutput/Does/Not/Exist";
		char Remove[] = "PruneOutput";

		Error = BifrostRemove(&Stack[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove test directory '%s': %s.\n", Remove, strerror(-Error));
			return;
		}

		struct { const char *Exp; const char *Act; } Result[] = {
			{
				.Exp = ST_RESULTS "/Prune.txt",
				.Act = "PruneOutput/Does/Not/Exist/Prune.txt",
			},
			{
				.Exp = ST_RESULTS "/Prune.Invalid.txt",
				.Act = "PruneOutput/Does/Not/Exist/Prune.Invalid.txt",
			},
			{
				.Exp = ST_RESULTS "/Prune.Removed.txt",
				.Act = "PruneOutput/Does/Not/Exist/Prune.Removed.txt",
			},
		};

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, PRUNE, ST_DOMAINS, "--verbose", Output, "--parent", NULL },
			NULL,
			NULL,
			"",
			"",
			"Prune: Input: '10046', Invalid: '49', Duplicates: '44', Output: '9953', WorkerThreads: '0'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		for (size_t Index = 0; Index < sizeof(Result) / sizeof(Result[0]); Index += 1) {
			PruneReadHelper__(&Stack[0], Result[Index].Exp), PruneReadHelper__(&Stack[2], Result[Index].Act);

			if (Stack[0].Len != Stack[2].Len || memcmp(Stack[0].Ptr, Stack[2].Ptr, Stack[0].Len) != 0) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "'%s' and '%s' do not match.\n", Result[Index].Exp, Result[Index].Act);
				return;
			}
		}

		Error = BifrostRemove(&Stack[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove test directory '%s': %s.\n", Remove, strerror(-Error));
			return;
		}
	}

	//+=====================================================================================================+
	//| Prune <ST_DOMAINS> --verbose PruneOutput.                                                           |
	//+=====================================================================================================+
	{
		char Output[] = "PruneOutput";
		char Remove[] = "PruneOutput";

		Error = BifrostRemove(&Stack[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove test directory '%s': %s.\n", Remove, strerror(-Error));
			return;
		}

		struct { const char *Exp; const char *Act; } Result[] = {
			{
				.Exp = ST_RESULTS "/Prune.txt",
				.Act = "PruneOutput/Prune.txt",
			},
			{
				.Exp = ST_RESULTS "/Prune.Invalid.txt",
				.Act = "PruneOutput/Prune.Invalid.txt",
			},
			{
				.Exp = ST_RESULTS "/Prune.Removed.txt",
				.Act = "PruneOutput/Prune.Removed.txt",
			},
		};

		{
			BifrostTestBin(
				&Stack[0],
				(char *[]) { Stack[1].Ptr, PRUNE, ST_DOMAINS, "-v", Output, NULL },
				NULL,
				NULL,
				"",
				"",
				"Prune: Input: '10046', Invalid: '49', Duplicates: '44', Output: '9953', WorkerThreads: '0'." TAIL,
				TRONDHEIM_EXIT_SUCCESS
			);

			for (size_t Index = 0; Index < sizeof(Result) / sizeof(Result[0]); Index += 1) {
				PruneReadHelper__(&Stack[0], Result[Index].Exp), PruneReadHelper__(&Stack[2], Result[Index].Act);

				if (Stack[0].Len != Stack[2].Len || memcmp(Stack[0].Ptr, Stack[2].Ptr, Stack[0].Len) != 0) {
					(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "'%s' and '%s' do not match.\n", Result[Index].Exp, Result[Index].Act);
					return;
				}
			}
		}

		{
			BifrostTestBin(
				&Stack[0],
				(char *[]) { Stack[1].Ptr, PRUNE, ST_DOMAINS, "-v", Output, "--threads", "8", NULL },
				NULL,
				NULL,
				"",
				"",
				"Prune: Input: '10046', Invalid: '49', Duplicates: '44', Output: '9953', WorkerThreads: '8'." TAIL,
				TRONDHEIM_EXIT_SUCCESS
			);

			for (size_t Index = 0; Index < sizeof(Result) / sizeof(Result[0]); Index += 1) {
				PruneReadHelper__(&Stack[0], Result[Index].Exp), PruneReadHelper__(&Stack[2], Result[Index].Act);

				if (Stack[0].Len != Stack[2].Len || memcmp(Stack[0].Ptr, Stack[2].Ptr, Stack[0].Len) != 0) {
					(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "'%s' and '%s' do not match.\n", Result[Index].Exp, Result[Index].Act);
					return;
				}
			}
		}

		Error = BifrostRemove(&Stack[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove test directory '%s': %s.\n", Remove, strerror(-Error));
			return;
		}
	}

	//+=====================================================================================================+
	//| Prune <MT_DOMAINS> --verbose PruneOutput.                                                           |
	//+=====================================================================================================+
	{
		char Output[] = "PruneOutput";
		char Remove[] = "PruneOutput";

		Error = BifrostRemove(&Stack[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove test directory '%s': %s.\n", Remove, strerror(-Error));
			return;
		}

		struct { const char *Exp; const char *Act; } Result[] = {
			{
				.Exp = MT_RESULTS "/Prune.txt",
				.Act = "PruneOutput/Prune.txt",
			},
			{
				.Exp = MT_RESULTS "/Prune.Invalid.txt",
				.Act = "PruneOutput/Prune.Invalid.txt",
			},
			{
				.Exp = MT_RESULTS "/Prune.Removed.txt",
				.Act = "PruneOutput/Prune.Removed.txt",
			},
		};

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, PRUNE, MT_DOMAINS, "-vt128", Output, NULL },
			NULL,
			NULL,
			"",
			"",
			"Prune: Input: '312995', Invalid: '417', Duplicates: '10349', Output: '302229', WorkerThreads: '128'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		for (size_t Index = 0; Index < sizeof(Result) / sizeof(Result[0]); Index += 1) {
			PruneReadHelper__(&Stack[0], Result[Index].Exp), PruneReadHelper__(&Stack[2], Result[Index].Act);

			if (Stack[0].Len != Stack[2].Len || memcmp(Stack[0].Ptr, Stack[2].Ptr, Stack[0].Len) != 0) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "'%s' and '%s' do not match.\n", Result[Index].Exp, Result[Index].Act);
				return;
			}
		}

		Error = BifrostRemove(&Stack[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove test directory '%s': %s.\n", Remove, strerror(-Error));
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
		{
			.Ptr = NULL,
			.Len = 0,
			.Cap = 0,
		},
	};

	RunTest__(Stack);

	for (size_t Index = 0; Index < sizeof(Stack) / sizeof(Stack[0]); Index += 1) {
		BifrostMemFree(Stack[Index].Ptr, Stack[Index].Cap, 1, BIFROST_MEM_ZEROED);
	}

	return 0;
}
