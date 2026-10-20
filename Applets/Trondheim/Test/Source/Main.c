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
#include <string.h>

#include "Create.h"
#include "Swapfile.h"
#include "Trondheim.h"

#define TAIL "\n"

static void RunTest__(struct BifrostHeap Stack[]) {
	(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Trondheim tests.                                                                                      |\n"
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
	//| Trondheim -- Create.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", CREATE ".exe", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: 'Create.exe' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim -- Create -- --help.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", CREATE, "--", "--help", NULL },
		NULL,
		NULL,
		"",
		"Create: Cannot proceed: The '--filetype' option was not specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim Create --does-not-exist.                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, CREATE, "--does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Create: Unrecognized option '--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Trondheim -- --help.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "--help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "--help", "--", "dsd", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--verbose", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-v", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Cannot proceed: No built-in program was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondeim --/help=sdsd.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--/help=sdsd", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--/", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--/does-not-exist", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-/", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "\xFF", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "--", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "-", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-esd", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--esd", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "-esd", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "--esd", "--", "--help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "--esd", "--help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Test", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Test", "--help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Test", "--", "--help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Test", "--", "--esd", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "Test", "--help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Trondheim", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Trondheim.exe", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "Trondheim", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--verbose", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-v", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-Iv", "Newfolder", NULL },
		NULL,
		NULL,
		"",
		"Trondheim: Unexpected argument 'Newfolder'. Built-in programs cannot be invoked when '-I' is specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Trondheim \0.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "", "--help", NULL },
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
	//| Trondheim --help.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-h", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--version", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-V", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, CREATE, "--help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", CREATE, "--help", NULL },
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

		if ((unlink(Applet) < 0 && errno != ENOENT) || symlink(Stack[1].Ptr, Applet) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to create '%s': %s.\n", Applet, strerror(errno));
			return;
		}

		Error = BifrostDirname(&Stack[2], Applet);

		if (Error < 0 || (Error = BifrostOpen(&Stack[0], Stack[2].Ptr, O_RDONLY | O_DIRECTORY, 0)) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to open '%s': %s.\n", Applet, strerror(-Error));
			return;
		}

		int File = Error; Error = BifrostGetPath(&Stack[2], File), close(File);

		if (Error < 0 || (Error = BifrostHeapAppend(&Stack[2], "%s%s", BIFROST_PATHSEP, Applet)) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to get absolute filepath of '%s': %s.\n", Applet, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[2].Ptr, "--help", NULL },
			NULL,
			NULL,
			"",
			"Trondheim: 'FakeApplet' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove '%s': %s.\n", Applet, strerror(errno));
			return;
		}
	}

	//+=====================================================================================================+
	//| FakeApplet.exe --help.                                                                              |
	//+=====================================================================================================+
	{
		char Applet[] = { "FakeApplet.exe" };

		if ((unlink(Applet) < 0 && errno != ENOENT) || symlink(Stack[1].Ptr, Applet) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to create '%s': %s.\n", Applet, strerror(errno));
			return;
		}

		Error = BifrostDirname(&Stack[2], Applet);

		if (Error < 0 || (Error = BifrostOpen(&Stack[0], Stack[2].Ptr, O_RDONLY | O_DIRECTORY, 0)) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to open '%s': %s.\n", Applet, strerror(-Error));
			return;
		}

		int File = Error; Error = BifrostGetPath(&Stack[2], File), close(File);

		if (Error < 0 || (Error = BifrostHeapAppend(&Stack[2], "%s%s", BIFROST_PATHSEP, Applet)) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to get absolute filepath of '%s': %s.\n", Applet, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[2].Ptr, "--help", NULL },
			NULL,
			NULL,
			"",
			"Trondheim: 'FakeApplet.exe' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove '%s': %s.\n", Applet, strerror(errno));
			return;
		}
	}

	//+=====================================================================================================+
	//| Trondheim --help.                                                                                   |
	//+=====================================================================================================+
	{
		char Applet[] = { "Trondheim" };

		if ((unlink(Applet) < 0 && errno != ENOENT) || symlink(Stack[1].Ptr, Applet) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to create '%s': %s.\n", Applet, strerror(errno));
			return;
		}

		Error = BifrostDirname(&Stack[2], Applet);

		if (Error < 0 || (Error = BifrostOpen(&Stack[0], Stack[2].Ptr, O_RDONLY | O_DIRECTORY, 0)) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to open '%s': %s.\n", Applet, strerror(-Error));
			return;
		}

		int File = Error; Error = BifrostGetPath(&Stack[2], File), close(File);

		if (Error < 0 || (Error = BifrostHeapAppend(&Stack[2], "%s%s", BIFROST_PATHSEP, Applet)) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to get absolute filepath of '%s': %s.\n", Applet, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[2].Ptr, "--help", NULL },
			NULL,
			NULL,
			"",
			"",
			TrondheimHelp,
			TRONDHEIM_EXIT_SUCCESS
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove '%s': %s.\n", Applet, strerror(errno));
			return;
		}
	}

	//+=====================================================================================================+
	//| Trondheim.exe --help.                                                                               |
	//+=====================================================================================================+
	{
		char Applet[] = { "Trondheim.exe" };

		if ((unlink(Applet) < 0 && errno != ENOENT) || symlink(Stack[1].Ptr, Applet) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to create '%s': %s.\n", Applet, strerror(errno));
			return;
		}

		Error = BifrostDirname(&Stack[2], Applet);

		if (Error < 0 || (Error = BifrostOpen(&Stack[0], Stack[2].Ptr, O_RDONLY | O_DIRECTORY, 0)) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to open '%s': %s.\n", Applet, strerror(-Error));
			return;
		}

		int File = Error; Error = BifrostGetPath(&Stack[2], File), close(File);

		if (Error < 0 || (Error = BifrostHeapAppend(&Stack[2], "%s%s", BIFROST_PATHSEP, Applet)) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to get absolute filepath of '%s': %s.\n", Applet, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[2].Ptr, "--help", NULL },
			NULL,
			NULL,
			"",
			"Trondheim: 'Trondheim.exe' is not a built-in program. Check 'Trondheim --list' for available built-in programs." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		if (unlink(Applet) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove '%s': %s.\n", Applet, strerror(errno));
			return;
		}
	}

	//+=====================================================================================================+
	//| Trondheim --install TestFolder.                                                                     |
	//+=====================================================================================================+
	{
		char InstallDir[] = { "TestFolder" }; Error = BifrostRemove(&Stack[0], InstallDir, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove '%s': %s.\n", InstallDir, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, "--verbose", "--install", InstallDir, NULL },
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

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, "--install", InstallDir, NULL },
			NULL,
			NULL,
			"",
			"",
			"",
			TRONDHEIM_EXIT_SUCCESS
		);

		int File = BifrostOpen(&Stack[0], "TestFolder", O_RDONLY | O_DIRECTORY, 0);

		if (File < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to open 'TestFolder': %s.\n", strerror(-File));
			return;
		}

		Error = BifrostGetPath(&Stack[2], File), close(File);

		if (Error < 0 || (Error = BifrostHeapAppend(&Stack[2], "%s%s", BIFROST_PATHSEP, CREATE)) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to get absolute filepath of 'TestFolder/Create': %s.\n", strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[2].Ptr, NULL },
			NULL,
			NULL,
			"",
			"Create: Cannot proceed: No FILE argument was specified." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(&Stack[0], InstallDir, BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove '%s': %s.\n", InstallDir, strerror(-Error));
			return;
		}
	}

	//+=====================================================================================================+
	//| Trondheim --install TestFolder/Trondheim/Folder.                                                    |
	//+=====================================================================================================+
	{
		char Output[] = { "TestFolder/Trondheim/Folder" };
		char Remove[] = { "TestFolder" };

		Error = BifrostRemove(&Stack[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0 && Error != -ENOENT) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove '%s': %s.\n", Remove, strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, "--verbose", "--install", Output, NULL },
			NULL,
			NULL,
			"",
			"Trondheim: Failed to create target directory 'TestFolder/Trondheim/Folder': No such file or directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(&Stack[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error != -ENOENT) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "'%s' Should not exist.\n", Remove);
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, "--verbose", "--install", Output, "--parent", NULL },
			NULL,
			NULL,
			"",
			"",
			"Trondheim: Created link 'Create' to 'Trondheim' in 'TestFolder/Trondheim/Folder'." TAIL
			"Trondheim: Created link 'Prune' to 'Trondheim' in 'TestFolder/Trondheim/Folder'." TAIL
			"Trondheim: Created link 'Run' to 'Trondheim' in 'TestFolder/Trondheim/Folder'." TAIL
			"Trondheim: Created link 'Swapfile' to 'Trondheim' in 'TestFolder/Trondheim/Folder'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Error = BifrostRemove(&Stack[0], Remove, BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to remove '%s': %s.\n", Remove, strerror(-Error));
			return;
		}
	}

	//+=====================================================================================================+
	//| Trondheim --install <BUILD_DIR>.                                                                    |
	//+=====================================================================================================+
	{
		Error = BifrostDirname(&Stack[2], Stack[1].Ptr);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to extract '%s' dirname: %s.\n", Stack[1].Ptr, strerror(-Error));
			return;
		}

		if (Stack[2].Ptr[Stack[2].Len - 1] == BIFROST_PATHSEP[0]) {
			Stack[2].Ptr[Stack[2].Len -= 1] = '\0';
		}

		Error = BifrostHeapAppend(
			&Stack[3],
			"Trondheim: Created link 'Create' to 'Trondheim' in '%s'." TAIL
			"Trondheim: Created link 'Prune' to 'Trondheim' in '%s'." TAIL
			"Trondheim: Created link 'Run' to 'Trondheim' in '%s'." TAIL
			"Trondheim: Created link 'Swapfile' to 'Trondheim' in '%s'." TAIL,
			Stack[2].Ptr, Stack[2].Ptr, Stack[2].Ptr, Stack[2].Ptr
		);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to construct output arguments: %s.\n", strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, "--verbose", "--install", Stack[2].Ptr, NULL },
			NULL,
			NULL,
			"",
			"",
			Stack[3].Ptr,
			TRONDHEIM_EXIT_SUCCESS
		);

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, "--verbose", "--install", Stack[2].Ptr, NULL },
			NULL,
			NULL,
			"",
			"",
			Stack[3].Ptr,
			TRONDHEIM_EXIT_SUCCESS
		);

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, "--install", Stack[2].Ptr, NULL },
			NULL,
			NULL,
			"",
			"",
			"",
			TRONDHEIM_EXIT_SUCCESS
		);

		Error = BifrostHeapAppend((Stack[3].Len = 0, &Stack[3]), "Trondheim: Failed to create target directory '%s': Not a directory." TAIL, Stack[1].Ptr);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to construct output arguments: %s.\n", strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[1].Ptr, "--install", Stack[1].Ptr, NULL },
			NULL,
			NULL,
			"",
			Stack[3].Ptr,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostHeapAppend(&Stack[2], "%s%s", BIFROST_PATHSEP, CREATE);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to construct test binary path: %s\n", strerror(-Error));
			return;
		}

		BifrostTestBin(
			&Stack[0],
			(char *[]) { Stack[2].Ptr, NULL },
			NULL,
			NULL,
			"",
			"Create: Cannot proceed: No FILE argument was specified." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);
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
