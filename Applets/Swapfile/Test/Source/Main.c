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
#include <stdlib.h>
#include <string.h>

#include "Swapfile.h"

#if defined(_WIN32)
	#define BIN "./Build/Trondheim.exe", "Swapfile"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/Trondheim", "Swapfile"
	#define TAIL "\n"
#endif

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Swapfile tests.                                                                                       |\n"
		"+===============================================================================================================+\n"
	);

#if defined (_WIN32)

	//+=====================================================================================================+
	//| Swapfile --help.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
		"",
		"Trondheim: 'Swapfile' is not a built-in program. Use 'Trondheim --list' to list available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --help.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN ".exe", "--help", NULL },
		"",
		"Trondheim: 'Swapfile.exe' is not a built-in program. Use 'Trondheim --list' to list available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

//+=============================================================================================================+
//| #if !defined(_WIN32).                                                                                       |
//+=============================================================================================================+
#else

	//+=====================================================================================================+
	//| Swapfile --/help.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", NULL },
		"",
		"Swapfile: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --help=sdsd.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help=sdsd", NULL },
		"",
		"Swapfile: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile --/help=sdsd.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help=sdsd", NULL },
		"",
		"Swapfile: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile --does-not-exist.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--does-not-exist", NULL },
		"",
		"Swapfile: Unrecognized option '--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile --.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", NULL },
		"",
		"Swapfile: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --/.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/", NULL },
		"",
		"Swapfile: Unrecognized option '--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile --/does-not-exist.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/does-not-exist", NULL },
		"",
		"Swapfile: Unrecognized option '--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile -/.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/", NULL },
		"",
		"Swapfile: Invalid option -- '/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile -esd.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-esd", NULL },
		"",
		"Swapfile: Invalid option -- 'e'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile --verbose.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--verbose", NULL },
		"",
		"Swapfile: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --verbose.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-v", NULL },
		"",
		"Swapfile: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --help.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
		"",
		"",
		SwapfileHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Swapfile -h.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-h", NULL },
		"",
		"",
		SwapfileHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Swapfile --version.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--version", NULL },
		"",
		"",
		SwapfileInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Swapfile -V.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-V", NULL },
		"",
		"",
		SwapfileInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Swapfile --priority <PRIORITY>.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--priority", "32768", NULL },
		"",
		"Swapfile: Failed to parse directive '32768' for '--priority': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --priority <PRIORITY>.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--priority=-1", NULL },
		"",
		"Swapfile: Failed to parse directive '-1' for '--priority': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --priority <PRIORITY>.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--priority", "0", NULL },
		"",
		"Swapfile: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --priority <PRIORITY>.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--priority", "32767", NULL },
		"",
		"Swapfile: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "20000000000000000000000000g", NULL },
		"",
		"Swapfile: Failed to parse directive '20000000000000000000000000g' for '--size': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "20000g", NULL },
		"",
		"Swapfile: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "20000k", NULL },
		"",
		"Swapfile: Failed to parse directive '20000k' for '--size': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "20000t", NULL },
		"",
		"Swapfile: Failed to parse directive '20000t' for '--size': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "20000", NULL },
		"",
		"Swapfile: Failed to parse directive '20000' for '--size': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", " ", NULL },
		"",
		"Swapfile: Failed to parse directive ' ' for '--size': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "", NULL },
		"",
		"Swapfile: An argument is required for '--size' but none was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Swapfile --size <SIZE>.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "m", NULL },
		"",
		"Swapfile: Failed to parse directive 'm' for '--size': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Swapfile --size 2303m 'Output'.                                                                     |
	//+=====================================================================================================+
	{
		char Output[] = "TestSwapfile";

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "2303m", Output, Output, NULL },
			"",
			"Swapfile: Unexpected argument 'TestSwapfile'." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "2303mib", Output, NULL },
			"",
			"Swapfile: Failed to create swapfile 'TestSwapfile': Operation not permitted." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "2303mb", Output, NULL },
			"",
			"Swapfile: Failed to create empty file 'TestSwapfile': File exists." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "2g", "--force", Output, NULL },
			"",
			"Swapfile: Failed to create swapfile 'TestSwapfile': Operation not permitted." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		long long int Error = BifrostRemove(Heap, Output, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", SWAPFILE, Output, strerror((int)-Error));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Swapfile --size 2303m --parent 'Output'.                                                            |
	//+=====================================================================================================+
	{
		char Output[] = "TestDirectory/TestSwapfile";

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "99m", "--parent", Output, NULL },
			"",
			"Swapfile: Cannot proceed. The file size '99m' specified with the '--size' option is too small." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "100M", Output, NULL },
			"",
			"Swapfile: Failed to create empty file 'TestDirectory/TestSwapfile': No such file or directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "100mIB", "--parent", "--priority=23232", Output, NULL },
			"",
			"Swapfile: Failed to create swapfile 'TestDirectory/TestSwapfile': Operation not permitted." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		long long int Error = BifrostRemove(Heap, "TestDirectory", BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", SWAPFILE, Output, strerror((int)-Error));
			abort();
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
