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

#include "Athena.h"

#if defined(_WIN32)
	#define BIN "./Build/Trondheim.exe", "Athena"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/Trondheim", "Athena"
	#define TAIL "\n"
#endif

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Athena tests.                                                                                         |\n"
		"+===============================================================================================================+\n"
	);

#if defined (_WIN32)

	//+=====================================================================================================+
	//| Athena --help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
		"",
		"Trondheim: 'Athena' is not a built-in program. Use 'Trondheim --list' to list available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN ".exe", "--help", NULL },
		"",
		"Trondheim: 'Athena.exe' is not a built-in program. Use 'Trondheim --list' to list available built-in programs." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

//+=============================================================================================================+
//| #if !defined(_WIN32).                                                                                       |
//+=============================================================================================================+
#else

	//+=====================================================================================================+
	//| Athena --/help.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", NULL },
		"",
		"Athena: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --help=sdsd.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help=sdsd", NULL },
		"",
		"Athena: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Athena --/help=sdsd.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help=sdsd", NULL },
		"",
		"Athena: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Athena --does-not-exist.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--does-not-exist", NULL },
		"",
		"Athena: Unrecognized option '--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Athena --.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", NULL },
		"",
		"Athena: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --/.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/", NULL },
		"",
		"Athena: Unrecognized option '--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Athena --/does-not-exist.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/does-not-exist", NULL },
		"",
		"Athena: Unrecognized option '--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Athena -/.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/", NULL },
		"",
		"Athena: Invalid option -- '/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Athena -esd.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-esd", NULL },
		"",
		"Athena: Invalid option -- 'e'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Athena --verbose.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--verbose", NULL },
		"",
		"Athena: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --verbose.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-v", NULL },
		"",
		"Athena: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
		"",
		"",
		AthenaHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Athena -h.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-h", NULL },
		"",
		"",
		AthenaHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Athena --version.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--version", NULL },
		"",
		"",
		AthenaInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Athena -V.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-V", NULL },
		"",
		"",
		AthenaInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Athena --priority <PRIORITY>.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--priority", "32768", NULL },
		"",
		"Athena: Failed to parse directive '32768' for '--priority': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --priority <PRIORITY>.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--priority=-1", NULL },
		"",
		"Athena: Failed to parse directive '-1' for '--priority': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --priority <PRIORITY>.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--priority", "0", NULL },
		"",
		"Athena: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --priority <PRIORITY>.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--priority", "32767", NULL },
		"",
		"Athena: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --size <SIZE>.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "20000000000000000000000000g", NULL },
		"",
		"Athena: Failed to parse directive '20000000000000000000000000g' for '--size': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --size <SIZE>.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "20000g", NULL },
		"",
		"Athena: Cannot proceed. Missing file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --size <SIZE>.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "20000k", NULL },
		"",
		"Athena: Failed to parse directive '20000k' for '--size': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --size <SIZE>.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "20000t", NULL },
		"",
		"Athena: Failed to parse directive '20000t' for '--size': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --size <SIZE>.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "20000", NULL },
		"",
		"Athena: Failed to parse directive '20000' for '--size': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --size <SIZE>.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", " ", NULL },
		"",
		"Athena: Failed to parse directive ' ' for '--size': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --size <SIZE>.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "", NULL },
		"",
		"Athena: An argument is required for '--size' but none was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Athena --size <SIZE>.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--size", "m", NULL },
		"",
		"Athena: Failed to parse directive 'm' for '--size': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Athena --size 2303m 'Output'.                                                                       |
	//+=====================================================================================================+
	{
		char Output[] = "TestSwapfile";

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "2303m", Output, Output, NULL },
			"",
			"Athena: Unexpected argument 'TestSwapfile'." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "2303mib", Output, NULL },
			"",
			"Athena: Failed to create swapfile 'TestSwapfile': Operation not permitted." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "2303mb", Output, NULL },
			"",
			"Athena: Failed to create empty file 'TestSwapfile': File exists." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "2g", "--force", Output, NULL },
			"",
			"Athena: Failed to create swapfile 'TestSwapfile': Operation not permitted." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		long long int Error = BifrostRemove(Heap, Output, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", ATHENA, Output, strerror((int)-Error));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Athena --size 2303m --parent 'Output'.                                                              |
	//+=====================================================================================================+
	{
		char Output[] = "TestDirectory/TestSwapfile";

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "99m", "--parent", Output, NULL },
			"",
			"Athena: Cannot proceed. The file size '99m' specified with the '--size' option is too small." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "100M", Output, NULL },
			"",
			"Athena: Failed to create empty file 'TestDirectory/TestSwapfile': No such file or directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, "--size", "100mIB", "--parent", "--priority=23232", Output, NULL },
			"",
			"Athena: Failed to create swapfile 'TestDirectory/TestSwapfile': Operation not permitted." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		long long int Error = BifrostRemove(Heap, "TestDirectory", BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", ATHENA, Output, strerror((int)-Error));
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
