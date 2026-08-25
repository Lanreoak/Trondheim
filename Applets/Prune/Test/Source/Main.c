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

#if defined(_WIN32)
	#define BIN "./Build/Trondheim.exe", "Prune"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/Trondheim", "Prune"
	#define TAIL "\n"
#endif

#define MT_DOMAINS "Applets/Prune/Test/Utils/MultiThread/Domains.txt"
#define MT_RESULTS "Applets/Prune/Test/Utils/MultiThread/Results.txt"

#define ST_DOMAINS "Applets/Prune/Test/Utils/SingleThread/Domains.txt"
#define ST_RESULTS "Applets/Prune/Test/Utils/SingleThread/Results.txt"

#define TESTRESULT "Applets/Prune/Test/Utils/Results.txt"

static void PruneReadHelper__(struct BifrostHeap *Heap, const char *Path) {
	int File = open(Path, O_RDONLY | O_MSLOP);

	if (File < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to open '%s': %s.\n", PRUNE, Path, strerror(errno));
		abort();
	}

	int Error = BifrostRead(Heap, 0, File, BIFROST_IO_SIZEHINT);
	(void)close(File);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to read from '%s': %s.\n", PRUNE, Path, strerror(-Error));
		abort();
	}
}

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Prune tests.                                                                                          |\n"
		"+===============================================================================================================+\n"
	);

	struct BifrostHeap Reap = { 0 }; long long int Error = 0;

#if !defined(_WIN32)

	//+=====================================================================================================+
	//| Prune --help.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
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
		Heap,
		(char *[]) { BIN, "-h", NULL },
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
		Heap,
		(char *[]) { BIN, "--version", NULL },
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
		Heap,
		(char *[]) { BIN, "-V", NULL },
		NULL,
		NULL,
		"",
		"",
		PruneInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

//+=============================================================================================================+
//| _WIN32.                                                                                                     |
//+=============================================================================================================+
#endif

	//+=====================================================================================================+
	//| Prune --help=sdsd.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help=sdsd", NULL },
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
		Heap,
		(char *[]) { BIN, "--", "--help", NULL },
		NULL,
		NULL,
		"",
		"Prune: Cannot proceed: No OUTPUT file argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --backup something --backup anotherthing.                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--backup", "something", "--backup", "anotherthing", NULL },
		NULL,
		NULL,
		"",
		"Prune: Cannot proceed: '--backup:anotherthing' conflicts with previous directive '--backup:something'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --backup something --backup something.                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--backup", "something", "--backup", "something", NULL },
		NULL,
		NULL,
		"",
		"Prune: Cannot proceed: No INPUT file argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --does-not-exist.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--does-not-exist", NULL },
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
		Heap,
		(char *[]) { BIN, "-", NULL },
		NULL,
		NULL,
		"",
		"Prune: Cannot proceed: No OUTPUT file argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune -esd.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-esd", NULL },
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
		Heap,
		(char *[]) { BIN, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Prune: Cannot proceed: No INPUT file argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --/help=sdsd.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help=sdsd", NULL },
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
		Heap,
		(char *[]) { BIN, "--parent=test", NULL },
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
		Heap,
		(char *[]) { BIN, "-p=test", NULL },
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
		Heap,
		(char *[]) { BIN, "--/", NULL },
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
		Heap,
		(char *[]) { BIN, "--/does-not-exist", NULL },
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
		Heap,
		(char *[]) { BIN, "-/", NULL },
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
		Heap,
		(char *[]) { BIN, "-/t=655361222323232323232323", NULL },
		NULL,
		NULL,
		"",
		"Prune: Cannot proceed: No INPUT file argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune --threads 2040m.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--threads", "2040m", NULL },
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
		Heap,
		(char *[]) { BIN, "--threads= 2040m", NULL },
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
		Heap,
		(char *[]) { BIN, "--threads=2040 ", NULL },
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
		Heap,
		(char *[]) { BIN, "--threads=-2040", NULL },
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
		Heap,
		(char *[]) { BIN, "-t", "0", NULL },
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
		Heap,
		(char *[]) { BIN, "--threads", "1001", NULL },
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
		Heap,
		(char *[]) { BIN, "--threads", "65536122", NULL },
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
		Heap,
		(char *[]) { BIN, "-t=655361222323232323232323", NULL },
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
		Heap,
		(char *[]) { BIN, "--threads", "20 40", NULL },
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
		Heap,
		(char *[]) { BIN, "--threads", " ", NULL },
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
		Heap,
		(char *[]) { BIN, "--threads=", NULL },
		NULL,
		NULL,
		"",
		"Prune: An argument is required for '--threads' but none was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Prune --threads 8 CannotExist.txt Does/not/exist.txt.                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--threads", "8", "CannotExist.txt", "Does/not/exist.txt", NULL },
		NULL,
		NULL,
		"",
		"Prune: Failed to open input file 'CannotExist.txt': No such file or directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Prune <ST_DOMAINS> --verbose OutputFile.txt --parent.                                               |
	//+=====================================================================================================+
	{
		char Output[] = "OutputFile.txt";
		(void)BifrostRemove(Heap, Output, 0);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "-v", Output, "--parent", NULL },
			NULL,
			NULL,
			"",
			"",
			"Prune: Input: '10049', Invalid: '54', Duplicates: '43', Output: '9952', Threads: '1'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Reap.Len = 0;
		PruneReadHelper__(&Reap, Output);

		Heap->Len = 0;
		PruneReadHelper__(Heap, ST_RESULTS);

		if (Heap->Len != Reap.Len || memcmp(Heap->Ptr, Reap.Ptr, Heap->Len) != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Reap.Ptr and Heap->Ptr do not match.\n", PRUNE);
			abort();
		}

		Error = BifrostRemove(Heap, Output, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", PRUNE, Output, strerror((int)-Error));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Prune <ST_DOMAINS> --verbose Build/Not/Exist/OutputFile.txt.                                        |
	//+=====================================================================================================+
	{
		char Output[] = "Build/Not/Exist/OutputFile.txt";
		(void)BifrostRemove(Heap, Output, 0);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "-v", Output, NULL },
			NULL,
			NULL,
			"",
			"Prune: Failed to open output file 'Build/Not/Exist/OutputFile.txt': No such file or directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(Heap, Output, 0);

		if (Error == 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: '%s' Should not exist.\n", PRUNE, Output);
			abort();
		}
	}

	//+=====================================================================================================+
	//| Prune <ST_DOMAINS> --verbose Build/Not/Exist/OutputFile.txt --parent.                               |
	//+=====================================================================================================+
	{
		char Output[] = "Build/Not/Exist/OutputFile.txt";
		(void)BifrostRemove(Heap, Output, 0);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "-v", Output, "-p", NULL },
			NULL,
			NULL,
			"",
			"",
			"Prune: Input: '10049', Invalid: '54', Duplicates: '43', Output: '9952', Threads: '1'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Reap.Len = 0;
		PruneReadHelper__(&Reap, Output);

		Heap->Len = 0;
		PruneReadHelper__(Heap, ST_RESULTS);

		if (Heap->Len != Reap.Len || memcmp(Heap->Ptr, Reap.Ptr, Heap->Len) != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Reap.Ptr and Heap->Ptr do not match.\n", PRUNE);
			abort();
		}

		Error = BifrostRemove(Heap, "Build/Not", BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", PRUNE, Output, strerror((int)-Error));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Prune <ST_DOMAINS> --verbose <TESTRESULT>.                                                          |
	//+=====================================================================================================+
	{
		char Output[] = TESTRESULT;
		(void)BifrostRemove(Heap, Output, 0);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "--verbose", Output, NULL },
			NULL,
			NULL,
			"",
			"",
			"Prune: Input: '10049', Invalid: '54', Duplicates: '43', Output: '9952', Threads: '1'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Reap.Len = 0;
		PruneReadHelper__(&Reap, Output);

		Heap->Len = 0;
		PruneReadHelper__(Heap, ST_RESULTS);

		if (Heap->Len != Reap.Len || memcmp(Heap->Ptr, Reap.Ptr, Heap->Len) != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Reap.Ptr and Heap->Ptr do not match.\n", PRUNE);
			abort();
		}

		Error = BifrostRemove(Heap, Output, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", PRUNE, Output, strerror((int)-Error));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Prune <ST_DOMAINS> --verbose <TESTRESULT> --threads 8.                                              |
	//+=====================================================================================================+
	{
		char Output[] = TESTRESULT;
		(void)BifrostRemove(Heap, Output, 0);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "--verbose", Output, "--threads", "8", NULL },
			NULL,
			NULL,
			"",
			"",
			"Prune: Input: '10049', Invalid: '54', Duplicates: '43', Output: '9952', Threads: '9'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Reap.Len = 0;
		PruneReadHelper__(&Reap, Output);

		Heap->Len = 0;
		PruneReadHelper__(Heap, ST_RESULTS);

		if (Heap->Len != Reap.Len || memcmp(Heap->Ptr, Reap.Ptr, Heap->Len) != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Reap.Ptr and Heap->Ptr do not match.\n", PRUNE);
			abort();
		}

		//+=============================================================================================+
		//| Prune <ST_DOMAINS> --verbose <TESTRESULT>.                                                  |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "-v", TESTRESULT, NULL },
			NULL,
			NULL,
			"",
			"Prune: Failed to open output file 'Applets/Prune/Test/Utils/Results.txt': File exists." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(Heap, Output, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", PRUNE, Output, strerror((int)-Error));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Prune <MT_DOMAINS> --verbose <TESTRESULT> --threads 128.                                            |
	//+=====================================================================================================+
	{
		char Output[] = TESTRESULT;
		(void)BifrostRemove(Heap, Output, 0);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, MT_DOMAINS, "-v", TESTRESULT, "-t128", NULL },
			NULL,
			NULL,
			"",
			"",
			"Prune: Input: '312998', Invalid: '421', Duplicates: '10348', Output: '302229', Threads: '129'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Reap.Len = 0;
		PruneReadHelper__(&Reap, Output);

		Heap->Len = 0;
		PruneReadHelper__(Heap, MT_RESULTS);

		if (Heap->Len != Reap.Len || memcmp(Heap->Ptr, Reap.Ptr, Heap->Len) != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Reap.Ptr and Heap->Ptr do not match.\n", PRUNE);
			abort();
		}

		Error = BifrostRemove(Heap, Output, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", PRUNE, Output, strerror((int)-Error));
			abort();
		}
	}

	BifrostMemFree(Reap.Ptr, Reap.Cap, 1, BIFROST_MEM_ZEROED);
}

int main(void) {
	struct BifrostHeap Heap = { 0 };
	return RunTest__(&Heap), BifrostMemFree(Heap.Ptr, Heap.Cap, 1, BIFROST_MEM_ZEROED), 0;
}
