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
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
	#if !defined(WIN32_LEAN_AND_MEAN)
		#define WIN32_LEAN_AND_MEAN (1)
	#endif
	#include <windows.h>
#endif

#include "Prune.h"
#include "Swapfile.h"
#include "Trondheim.h"

#if defined(_WIN32)
	#define BIN "./Build/Trondheim.exe"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/Trondheim"
	#define TAIL "\n"
#endif

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Trondheim tests.                                                                                      |\n"
		"+===============================================================================================================+\n"
	);

	//+=====================================================================================================+
	//| Trondheim -- Prune.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", PRUNE ".exe", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: 'Prune.exe' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- Prune -- --help.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", PRUNE, "--", "--help", NULL },
		NULL,
		NULL,
		"",
		"Prune: Cannot proceed: No OUTPUT file argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Prune --does-not-exist.                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, PRUNE, "--does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Prune: Unrecognized option '--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim -- --help.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '--help' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- --help -- dsd.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--help", "--", "dsd", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '--help' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Cannot proceed: No built-in program was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --verbose.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Cannot proceed: No built-in program was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --verbose.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-v", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Cannot proceed: No built-in program was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --/help.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Cannot proceed: No built-in program was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondeim --/help=sdsd.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim --/.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Unrecognized option '--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim --/does-not-exist.                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Unrecognized option '--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim -/.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Invalid option -- '/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim \xFF.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "\xFF", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '\xFF' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Cannot proceed: No built-in program was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- --.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '--' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- -.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "-", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '-' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -esd.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-esd", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Invalid option -- 'e'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim --esd.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--esd", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Unrecognized option '--esd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim -- -esd.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "-esd", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '-esd' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- --esd -- --help.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--esd", "--", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '--esd' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- --esd --help.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--esd", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '--esd' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Test.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Test", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: 'Test' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Test --help.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Test", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: 'Test' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Test -- --help.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Test", "--", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: 'Test' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Test -- --esd.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Test", "--", "--esd", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: 'Test' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- Test --help.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "Test", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: 'Test' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Trondheim.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Trondheim", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: 'Trondheim' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Trondheim.exe.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Trondheim.exe", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: 'Trondheim.exe' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- Trondheim.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "Trondheim", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: 'Trondheim' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --verbose.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Cannot proceed: No built-in program was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --verbose.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-v", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Cannot proceed: No built-in program was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -Iv Newfolder.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-Iv", "Newfolder", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Unexpected argument 'Newfolder'. Built-in programs cannot be invoked when '-I' is specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim --install TestFolder.                                                                     |
	//+=====================================================================================================+
	{
		char InstallDir[] = { "TestFolder" };
		long long int Error = BifrostRemove(Heap, InstallDir, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", InstallDir, strerror((int)-Error));
			abort();
		}

	#if defined (_WIN32)
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--verbose", "--install", InstallDir, NULL },
			NULL,
			NULL,
			"",
			"",
			"Trondheim: Created link 'Create.exe' to 'Trondheim.exe' in 'TestFolder'." TAIL
			"Trondheim: Created link 'Prune.exe' to 'Trondheim.exe' in 'TestFolder'." TAIL
			"Trondheim: Created link 'Run.exe' to 'Trondheim.exe' in 'TestFolder'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);
	#else
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--verbose", "--install", InstallDir, NULL },
			NULL,
			NULL,
			"",
			"",
			"Trondheim: Created link 'Create' to 'Trondheim' in 'TestFolder'." TAIL
			"Trondheim: Created link 'Prune' to 'Trondheim' in 'TestFolder'." TAIL
			"Trondheim: Created link 'Run' to 'Trondheim' in 'TestFolder'." TAIL
			"Trondheim: Created link 'Swapfile' to 'Trondheim' in 'TestFolder'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);
	#endif

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--install", InstallDir, NULL },
			NULL,
			NULL,
			"",
			"",
			"",
			TRONDHEIM_EXIT_SUCCESS
		);

	#if defined(_WIN32)
		BifrostTestBin(
			Heap,
			(char *[]) { "TestFolder/Prune.exe", NULL },
			NULL,
			NULL,
			"",
			"Prune: Cannot proceed: No INPUT file argument was specified." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);
	#else
		BifrostTestBin(
			Heap,
			(char *[]) { "TestFolder/Prune", NULL },
			NULL,
			NULL,
			"",
			"Prune: Cannot proceed: No INPUT file argument was specified." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);
	#endif

		Error = BifrostRemove(Heap, InstallDir, BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", InstallDir, strerror((int)-Error));
			abort();
		}
	}

#if defined(_WIN32)

	//+=====================================================================================================+
	//| Trondheim \0.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim \0 --help.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Swapfile --help.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, SWAPFILE, "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: 'Swapfile' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --help.                                                                                    |
	//+=====================================================================================================+
	{
		char Applet[] = { SWAPFILE };

		if (unlink(Applet) < 0 && errno != ENOENT) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}

		if (CreateHardLink(Applet, BIN, NULL) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to create '%s': %s\n", Applet, strerror(BifrostMapError(GetLastError())));
			abort();
		}

		BifrostTestBin(
			Heap,
			(char *[]) { Applet, "--help", NULL },
			NULL,
			NULL,
			"",
			"Trondheim: 'Swapfile' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}
	}

	//+=====================================================================================================+
	//| FakeApplet --help.                                                                                  |
	//+=====================================================================================================+
	{
		char Applet[] = { "FakeApplet" };

		if (unlink(Applet) < 0 && errno != ENOENT) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}

		if (CreateHardLink(Applet, BIN, NULL) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to create '%s': %s\n", Applet, strerror(BifrostMapError(GetLastError())));
			abort();
		}

		BifrostTestBin(
			Heap,
			(char *[]) { Applet, "--help", NULL },
			NULL,
			NULL,
			"",
			"Trondheim: 'FakeApplet' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}
	}

	//+=====================================================================================================+
	//| FakeApplet.exe --help.                                                                              |
	//+=====================================================================================================+
	{
		char Applet[] = { "FakeApplet.exe" };

		if (unlink(Applet) < 0 && errno != ENOENT) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}

		if (CreateHardLink(Applet, BIN, NULL) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to create '%s': %s\n", Applet, strerror(BifrostMapError(GetLastError())));
			abort();
		}

		BifrostTestBin(
			Heap,
			(char *[]) { Applet, "--help", NULL },
			NULL,
			NULL,
			"",
			"Trondheim: 'FakeApplet.exe' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Trondheim.                                                                                          |
	//+=====================================================================================================+
	{
		char Applet[] = { "Trondheim" };

		if (unlink(Applet) < 0 && errno != ENOENT) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}

		if (CreateHardLink(Applet, BIN, NULL) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to create '%s': %s\n", Applet, strerror(BifrostMapError(GetLastError())));
			abort();
		}

		BifrostTestBin(
			Heap,
			(char *[]) { Applet, NULL },
			NULL,
			NULL,
			"",
			"Trondheim: Cannot proceed: No built-in program was specified." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Trondheim.exe.                                                                                      |
	//+=====================================================================================================+
	{
		char Applet[] = { "Trondheim.exe" };

		if (unlink(Applet) < 0 && errno != ENOENT) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}

		if (CreateHardLink(Applet, BIN, NULL) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to create '%s': %s\n", Applet, strerror(BifrostMapError(GetLastError())));
			abort();
		}

		BifrostTestBin(
			Heap,
			(char *[]) { Applet, NULL },
			NULL,
			NULL,
			"",
			"Trondheim: Cannot proceed: No built-in program was specified." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}
	}

//+=============================================================================================================+
//| #if !defined(_WIN32).                                                                                       |
//+=============================================================================================================+
#else

	//+=====================================================================================================+
	//| Trondheim \0.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim \0 --help.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "", "--help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: '' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Swapfile --help.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, SWAPFILE, "--help", NULL },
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
		Heap,
		(char *[]) { BIN, "--help", NULL },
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
		Heap,
		(char *[]) { BIN, "-h", NULL },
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
		Heap,
		(char *[]) { BIN, "--version", NULL },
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
		Heap,
		(char *[]) { BIN, "-V", NULL },
		NULL,
		NULL,
		"",
		"",
		TrondheimInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Trondheim Prune --help.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, PRUNE, "--help", NULL },
		NULL,
		NULL,
		"",
		"",
		PruneHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Trondheim -- Prune --help.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", PRUNE, "--help", NULL },
		NULL,
		NULL,
		"",
		"",
		PruneHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| FakeApplet --help.                                                                                  |
	//+=====================================================================================================+
	{
		char Applet[] = { "FakeApplet" };

		if ((unlink(Applet) < 0 && errno != ENOENT) || symlink(BIN, Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to create '%s': %s\n", Applet, strerror(errno));
			abort();
		}

		BifrostTestBin(
			Heap,
			(char *[]) { Applet, "--help", NULL },
			NULL,
			NULL,
			"",
			"Trondheim: 'FakeApplet' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}
	}

	//+=====================================================================================================+
	//| FakeApplet.exe --help.                                                                              |
	//+=====================================================================================================+
	{
		char Applet[] = { "FakeApplet.exe" };

		if ((unlink(Applet) < 0 && errno != ENOENT) || symlink(BIN, Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to create '%s': %s\n", Applet, strerror(errno));
			abort();
		}

		BifrostTestBin(
			Heap,
			(char *[]) { Applet, "--help", NULL },
			NULL,
			NULL,
			"",
			"Trondheim: 'FakeApplet.exe' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Trondheim --help.                                                                                   |
	//+=====================================================================================================+
	{
		char Applet[] = { "Trondheim" };

		if ((unlink(Applet) < 0 && errno != ENOENT) || symlink(BIN, Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to create '%s': %s\n", Applet, strerror(errno));
			abort();
		}

		BifrostTestBin(
			Heap,
			(char *[]) { Applet, "--help", NULL },
			NULL,
			NULL,
			"",
			"",
			TrondheimHelp,
			TRONDHEIM_EXIT_SUCCESS
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Trondheim.exe --help.                                                                               |
	//+=====================================================================================================+
	{
		char Applet[] = { "Trondheim.exe" };

		if ((unlink(Applet) < 0 && errno != ENOENT) || symlink(BIN, Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to create '%s': %s\n", Applet, strerror(errno));
			abort();
		}

		BifrostTestBin(
			Heap,
			(char *[]) { Applet, "--help", NULL },
			NULL,
			NULL,
			"",
			"Trondheim: 'Trondheim.exe' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "Failed to remove '%s': %s\n", Applet, strerror(errno));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Trondheim --install Build.                                                                          |
	//+=====================================================================================================+
	{
		char InstallDir[] = { "Build" };

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--verbose", "--install", InstallDir, NULL },
			NULL,
			NULL,
			"",
			"",
			"Trondheim: Created link 'Create' to 'Trondheim' in 'Build'." TAIL
			"Trondheim: Created link 'Prune' to 'Trondheim' in 'Build'." TAIL
			"Trondheim: Created link 'Run' to 'Trondheim' in 'Build'." TAIL
			"Trondheim: Created link 'Swapfile' to 'Trondheim' in 'Build'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--verbose", "--install", InstallDir, NULL },
			NULL,
			NULL,
			"",
			"",
			"Trondheim: Created link 'Create' to 'Trondheim' in 'Build'." TAIL
			"Trondheim: Created link 'Prune' to 'Trondheim' in 'Build'." TAIL
			"Trondheim: Created link 'Run' to 'Trondheim' in 'Build'." TAIL
			"Trondheim: Created link 'Swapfile' to 'Trondheim' in 'Build'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--install", InstallDir, NULL },
			NULL,
			NULL,
			"",
			"",
			"",
			TRONDHEIM_EXIT_SUCCESS
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--install", "Build/Trondheim", NULL },
			NULL,
			NULL,
			"",
			"Trondheim: Failed to clone the current executable: Not a directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			Heap,
			(char *[]) { "Build/Prune", NULL },
			NULL,
			NULL,
			"",
			"Prune: Cannot proceed: No INPUT file argument was specified." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);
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
