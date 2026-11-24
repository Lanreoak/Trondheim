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

#if !defined(_GNU_SOURCE)
	#define _GNU_SOURCE (1)
#endif

#include <errno.h>
#include <fcntl.h>
#include <string.h>

#include "Create.h"
#include "Swapfile.h"
#include "Trondheim.h"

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
	{
		.Ptr = NULL,
		.Len = 0,
		.Cap = 0,
	},
};

static void RunTest__(struct BifrostHeap Heap[static TEST_HEAP_MAX]) {
	(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Trondheim tests.                                                                                      |\n"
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
	//| Trondheim -- Create.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", CREATE ".exe", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `Create.exe' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- Create -- --help.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", CREATE, "--", "--help", NULL },
		NULL,
		NULL,
		"",
		"Create: The `--filetype' option was not specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Create --does-not-exist.                                                                  |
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
	//| Trondheim -- --help.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `--help' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- --help -- dsd.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", "--help", "--", "dsd", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `--help' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, NULL },
		NULL,
		NULL,
		"",
		"Trondheim: No built-in program was specified. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --verbose.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: No built-in program was specified. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --verbose.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "-v", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: No built-in program was specified. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --/help.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: No built-in program was specified. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondeim --/help=sdsd.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--/help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `--help' was specified with an unexpected argument `sdsd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim --/.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--/", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Unrecognized option `--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim --/does-not-exist.                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--/does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Unrecognized option `--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim -/.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "-/", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Unrecognized option `-/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim \xFF.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "\xFF", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `\xFF' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: No built-in program was specified. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- --.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", "--", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `--' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- -.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", "-", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `-' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -l퀀.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "-l퀀", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Unrecognized option `-퀀' in `-l퀀'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim -esd.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "-esd", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Unrecognized option `-e' in `-esd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim --esd.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--esd", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Unrecognized option `--esd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim -- -esd.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", "-esd", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `-esd' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- --esd -- --help.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", "--esd", "--", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `--esd' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- --esd --help.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", "--esd", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `--esd' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Test.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "Test", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `Test' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Test --help.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "Test", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `Test' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Test -- --help.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "Test", "--", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `Test' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Test -- --esd.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "Test", "--", "--esd", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `Test' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- Test --help.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", "Test", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `Test' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Trondheim.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "Trondheim", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `Trondheim' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Trondheim.exe.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "Trondheim.exe", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `Trondheim.exe' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- Trondheim.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", "Trondheim", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `Trondheim' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --verbose.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: No built-in program was specified. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --verbose.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "-v", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: No built-in program was specified. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -Iv Newfolder.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "-Iv", "Newfolder", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Unexpected argument `Newfolder'. Built-in programs cannot be invoked when `-I' is specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim \0.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim \0 --help.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: `' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Swapfile --help.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, SWAPFILE, "--help", NULL },
		NULL,
		NULL,
		"",
		"",
		SwapfileHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Trondheim --help.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--help", NULL },
		NULL,
		NULL,
		"",
		"",
		TrondheimHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Trondheim -h.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "-h", NULL },
		NULL,
		NULL,
		"",
		"",
		TrondheimHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Trondheim --version.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--version", NULL },
		NULL,
		NULL,
		"",
		"",
		TrondheimInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Trondheim -V.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "-V", NULL },
		NULL,
		NULL,
		"",
		"",
		TrondheimInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Trondheim Create --help.                                                                            |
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
	//| Trondheim -- Create --help.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, "--", CREATE, "--help", NULL },
		NULL,
		NULL,
		"",
		"",
		CreateHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| FakeApplet --help.                                                                                  |
	//+=====================================================================================================+
	{
		char Applet[] = { "FakeApplet" };

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-cfsymlink", Applet, "-t", Heap[1].Ptr, NULL },
			NULL,
			NULL,
			"",
			"",
			"",
			TRONDHEIM_EXIT_SUCCESS
		);

		int BinFd = BifrostOpen(&Heap[0], Applet, O_RDONLY | O_PATH | O_NOFOLLOW, 0);

		if (BinFd < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to open `%s': %s.\n", Applet, strerror(-BinFd));
			return;
		}

		Error = BifrostGetPath(&Heap[2], BinFd);
		(void)close(BinFd);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to resolve filepath of `%s': %s.\n", Applet, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[2].Ptr, "--help", NULL },
			NULL,
			NULL,
			"",
			"Trondheim: `FakeApplet' is not a built-in program. Check `Trondheim --list' for available built-in programs." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(&Heap[0], Applet, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove `%s': %s.\n", Applet, strerror(-Error));
			return;
		}
	}

	//+=====================================================================================================+
	//| Trondheim --help.                                                                                   |
	//+=====================================================================================================+
	{
		char Applet[] = { "Trondheim" };

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-cfsymlink", Applet, "-t", Heap[1].Ptr, NULL },
			NULL,
			NULL,
			"",
			"",
			"",
			TRONDHEIM_EXIT_SUCCESS
		);

		int BinFd = BifrostOpen(&Heap[0], Applet, O_RDONLY | O_PATH | O_NOFOLLOW, 0);

		if (BinFd < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to open `%s': %s.\n", Applet, strerror(-BinFd));
			return;
		}

		Error = BifrostGetPath(&Heap[2], BinFd);
		(void)close(BinFd);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to resolve absolute filepath of `%s': %s.\n", Applet, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[2].Ptr, "--help", NULL },
			NULL,
			NULL,
			"",
			"",
			TrondheimHelp,
			TRONDHEIM_EXIT_SUCCESS
		);

		Error = BifrostRemove(&Heap[0], Applet, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove `%s': %s.\n", Applet, strerror(-Error));
			return;
		}
	}

	//+=====================================================================================================+
	//| Trondheim --install TestFolder.                                                                     |
	//+=====================================================================================================+
	{
		char InstallDir[] = { "TestFolder" };
		Error = BifrostRemove(&Heap[0], InstallDir, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove `%s': %s.\n", InstallDir, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, "--verbose", "--install", InstallDir, NULL },
			NULL,
			NULL,
			"",
			"",
			"Trondheim: Created regular file `Trondheim' in `TestFolder'." TAIL
			"Trondheim: Created symbolic link `Create' to `Trondheim' in `TestFolder'." TAIL
			"Trondheim: Created symbolic link `Prune' to `Trondheim' in `TestFolder'." TAIL
			"Trondheim: Created symbolic link `Remove' to `Trondheim' in `TestFolder'." TAIL
			"Trondheim: Created symbolic link `Run' to `Trondheim' in `TestFolder'." TAIL
			"Trondheim: Created symbolic link `Swapfile' to `Trondheim' in `TestFolder'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, "--install", InstallDir, NULL },
			NULL,
			NULL,
			"",
			"Trondheim: Failed to create regular file `Trondheim' in `TestFolder': File exists." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, "--install", InstallDir, "--clobber", NULL },
			NULL,
			NULL,
			"",
			"",
			"",
			TRONDHEIM_EXIT_SUCCESS
		);

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, "--install", InstallDir, "--clobber", "--verbose", NULL },
			NULL,
			NULL,
			"",
			"",
			"Trondheim: Created regular file `Trondheim' in `TestFolder'." TAIL
			"Trondheim: Created symbolic link `Create' to `Trondheim' in `TestFolder'." TAIL
			"Trondheim: Created symbolic link `Prune' to `Trondheim' in `TestFolder'." TAIL
			"Trondheim: Created symbolic link `Remove' to `Trondheim' in `TestFolder'." TAIL
			"Trondheim: Created symbolic link `Run' to `Trondheim' in `TestFolder'." TAIL
			"Trondheim: Created symbolic link `Swapfile' to `Trondheim' in `TestFolder'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, "--install", InstallDir, "--verbose", "--clobber", "--backup", ".bak", NULL },
			NULL,
			NULL,
			"",
			"",
			"Trondheim: Created regular file `Trondheim' in `TestFolder' (Backup: `Trondheim.bak')." TAIL
			"Trondheim: Created symbolic link `Create' to `Trondheim' in `TestFolder' (Backup: `Create.bak')." TAIL
			"Trondheim: Created symbolic link `Prune' to `Trondheim' in `TestFolder' (Backup: `Prune.bak')." TAIL
			"Trondheim: Created symbolic link `Remove' to `Trondheim' in `TestFolder' (Backup: `Remove.bak')." TAIL
			"Trondheim: Created symbolic link `Run' to `Trondheim' in `TestFolder' (Backup: `Run.bak')." TAIL
			"Trondheim: Created symbolic link `Swapfile' to `Trondheim' in `TestFolder' (Backup: `Swapfile.bak')." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		int BinFd = BifrostOpen(&Heap[0], "TestFolder" BIFROST_PATHSEP CREATE, O_RDONLY | O_PATH | O_NOFOLLOW, 0);

		if (BinFd < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to open `TestFolder%s%s': %s.\n", BIFROST_PATHSEP, CREATE, strerror(-BinFd));
			return;
		}

		Error = BifrostGetPath(&Heap[2], BinFd);
		(void)close(BinFd);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to resolve absolute filepath of `TestFolder%s%s': %s.\n", BIFROST_PATHSEP, CREATE, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[2].Ptr, NULL },
			NULL,
			NULL,
			"",
			"Create: No FILE argument was specified." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(&Heap[0], InstallDir, BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove `%s': %s.\n", InstallDir, strerror(-Error));
			return;
		}
	}

	//+=====================================================================================================+
	//| Trondheim --install TestFolder/Trondheim/Folder.                                                    |
	//+=====================================================================================================+
	{
		char Output[] = { "TestFolder/Trondheim/Folder" };
		char Remove[] = { "TestFolder" };

		Error = BifrostRemove(&Heap[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove `%s': %s.\n", Remove, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, "--verbose", "--install", Output, NULL },
			NULL,
			NULL,
			"",
			"Trondheim: Failed to create target directory `TestFolder/Trondheim/Folder': No such file or directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(&Heap[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error != -ENOENT) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "`%s' Should not exist.\n", Remove);
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, "--verbose", "--install", Output, "--parent", NULL },
			NULL,
			NULL,
			"",
			"",
			"Trondheim: Created regular file `Trondheim' in `TestFolder/Trondheim/Folder'." TAIL
			"Trondheim: Created symbolic link `Create' to `Trondheim' in `TestFolder/Trondheim/Folder'." TAIL
			"Trondheim: Created symbolic link `Prune' to `Trondheim' in `TestFolder/Trondheim/Folder'." TAIL
			"Trondheim: Created symbolic link `Remove' to `Trondheim' in `TestFolder/Trondheim/Folder'." TAIL
			"Trondheim: Created symbolic link `Run' to `Trondheim' in `TestFolder/Trondheim/Folder'." TAIL
			"Trondheim: Created symbolic link `Swapfile' to `Trondheim' in `TestFolder/Trondheim/Folder'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Error = BifrostRemove(&Heap[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove `%s': %s.\n", Remove, strerror(-Error));
			return;
		}
	}

	//+=====================================================================================================+
	//| Trondheim --install <BUILD_DIR>.                                                                    |
	//+=====================================================================================================+
	{
		Error = BifrostDirname(&Heap[2], Heap[1].Ptr);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to extract dirname from filepath `%s': %s.\n", Heap[1].Ptr, strerror(-Error));
			return;
		}

		Heap[3].Len = 0;
		Error = BifrostHeapAppend(
			&Heap[3],
			"Trondheim: Failed to create regular file `Trondheim' in `%s': File exists." TAIL,
				Heap[2].Ptr
		);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to construct test results: %s.\n", strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, "--verbose", "--install", Heap[2].Ptr, NULL },
			NULL,
			NULL,
			"",
			Heap[3].Ptr,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Heap[3].Len = 0;
		Error = BifrostHeapAppend(
			&Heap[3],
			"Trondheim: Created regular file `Trondheim' in `%s'." TAIL
			"Trondheim: Created symbolic link `Create' to `Trondheim' in `%s'." TAIL
			"Trondheim: Created symbolic link `Prune' to `Trondheim' in `%s'." TAIL
			"Trondheim: Created symbolic link `Remove' to `Trondheim' in `%s'." TAIL
			"Trondheim: Created symbolic link `Run' to `Trondheim' in `%s'." TAIL
			"Trondheim: Created symbolic link `Swapfile' to `Trondheim' in `%s'." TAIL,
				Heap[2].Ptr,
				Heap[2].Ptr,
				Heap[2].Ptr,
				Heap[2].Ptr,
				Heap[2].Ptr,
				Heap[2].Ptr
		);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to construct test results: %s.\n", strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, "--verbose", "--install", Heap[2].Ptr, "--clobber", NULL },
			NULL,
			NULL,
			"",
			"",
			Heap[3].Ptr,
			TRONDHEIM_EXIT_SUCCESS
		);

		Heap[3].Len = 0;
		Error = BifrostHeapAppend(
			&Heap[3],
			"Trondheim: Failed to create target directory `%s': Not a directory."
				TAIL,
				Heap[1].Ptr
		);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to construct output arguments: %s.\n", strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, "--install", Heap[1].Ptr, NULL },
			NULL,
			NULL,
			"",
			Heap[3].Ptr,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostHeapAppend(&Heap[2], "%s%s", BIFROST_PATHSEP, CREATE);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to construct test binary path: %s\n", strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[2].Ptr, NULL },
			NULL,
			NULL,
			"",
			"Create: No FILE argument was specified." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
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
