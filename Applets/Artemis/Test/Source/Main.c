//+=============================================================================================================+
//| Copyright (C) 2025-2026 Kolade Ayomide                                                                      |
//+=============================================================================================================+
//| This file is part of Artemis: <https://codeberg.org/Lanre/Artemis/>.                                        |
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

#include "Artemis.h"

#if defined(_WIN32)
	#define BIN "./Build/Trondheim.exe", "Artemis"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/Trondheim", "Artemis"
	#define TAIL "\n"
#endif

#define MT_DOMAINS "Applets/Artemis/Test/Utils/MultiThread/Domains.txt"
#define MT_RESULTS "Applets/Artemis/Test/Utils/MultiThread/Results.txt"

#define ST_DOMAINS "Applets/Artemis/Test/Utils/SingleThread/Domains.txt"
#define ST_RESULTS "Applets/Artemis/Test/Utils/SingleThread/Results.txt"

#define TESTRESULT "Applets/Artemis/Test/Utils/Results.txt"

static void ArtemisReadHelper__(struct BifrostHeap *Heap, const char *Path) {
	int File = open(Path, O_RDONLY | O_MSLOP);

	if (File < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to open '%s': %s.\n", ARTEMIS, Path, strerror(errno));
		abort();
	}

	int Error = BifrostRead(Heap, 0, File, BIFROST_IO_SIZEHINT);
	(void)close(File);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to read from '%s': %s.\n", ARTEMIS, Path, strerror(-Error));
		abort();
	}
}

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Artemis tests.                                                                                        |\n"
		"+===============================================================================================================+\n"
	);

	struct BifrostHeap Reap = { 0 }; long long int Error = 0;

#if !defined(_WIN32)

	//+=====================================================================================================+
	//| Artemis --help.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
		"",
		"",
		ArtemisHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Artemis -h.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-h", NULL },
		"",
		"",
		ArtemisHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Artemis --version.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--version", NULL },
		"",
		"",
		ArtemisInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Artemis -V.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-V", NULL },
		"",
		"",
		ArtemisInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

//+=============================================================================================================+
//| _WIN32.                                                                                                     |
//+=============================================================================================================+
#endif

	//+=====================================================================================================+
	//| Artemis --help=sdsd.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help=sdsd", NULL },
		"",
		"Artemis: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Artemis -- --help.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--help", NULL },
		"",
		"Artemis: Cannot proceed. The '--output' option was not specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --output something --output anotherthing.                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--output", "something", "--output", "anotherthing", NULL },
		"",
		"Artemis: Cannot proceed. '--output:anotherthing' conflicts with previous directive '--output:something'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --does-not-exist.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--does-not-exist", NULL },
		"",
		"Artemis: Unrecognized option '--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Artemis -.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-", NULL },
		"",
		"Artemis: Cannot proceed. The '--output' option was not specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis -esd.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-esd", NULL },
		"",
		"Artemis: Invalid option -- 'e'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Artemis --/help.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", NULL },
		"",
		"Artemis: Cannot proceed. Missing input file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --/help=sdsd.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help=sdsd", NULL },
		"",
		"Artemis: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Artemis --parent=test.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--parent=test", NULL },
		"",
		"Artemis: '--parent' does not accept any arguments but 'test' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Artemis --parent=test.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-p=test", NULL },
		"",
		"Artemis: '-p' does not accept any arguments but 'test' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Artemis --/.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/", NULL },
		"",
		"Artemis: Unrecognized option '--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Artemis --/does-not-exist.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/does-not-exist", NULL },
		"",
		"Artemis: Unrecognized option '--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Artemis -/.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/", NULL },
		"",
		"Artemis: Invalid option -- '/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Artemis --/threads 655361222323232323232323.                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/t=655361222323232323232323", NULL },
		"",
		"Artemis: Cannot proceed. Missing input file argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --threads 2040m.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--threads", "2040m", NULL },
		"",
		"Artemis: Failed to parse directive '2040m' for '--threads': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --threads " 2040m".                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--threads= 2040m", NULL },
		"",
		"Artemis: Failed to parse directive ' 2040m' for '--threads': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --threads "2040 ".                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--threads=2040 ", NULL },
		"",
		"Artemis: Failed to parse directive '2040 ' for '--threads': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --threads=-2040.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--threads=-2040", NULL },
		"",
		"Artemis: Failed to parse directive '-2040' for '--threads': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --threads 0.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-t", "0", NULL },
		"",
		"Artemis: Failed to parse directive '0' for '-t': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --threads 1001.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--threads", "1001", NULL },
		"",
		"Artemis: Failed to parse directive '1001' for '--threads': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --threads 65536122.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--threads", "65536122", NULL },
		"",
		"Artemis: Failed to parse directive '65536122' for '--threads': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --threads 655361222323232323232323.                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-t=655361222323232323232323", NULL },
		"",
		"Artemis: Failed to parse directive '655361222323232323232323' for '-t': Numerical result out of range." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --threads "20 40".                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--threads", "20 40", NULL },
		"",
		"Artemis: Failed to parse directive '20 40' for '--threads': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --threads " ".                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--threads", " ", NULL },
		"",
		"Artemis: Failed to parse directive ' ' for '--threads': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis --threads "".                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--threads=", NULL },
		"",
		"Artemis: An argument is required for '--threads' but none was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Artemis --threads 8 CannotExist.txt -o Does/not/exist.txt.                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--threads", "8", "CannotExist.txt", "-o", "Does/not/exist.txt", NULL },
		"",
		"Artemis: Failed to open 'CannotExist.txt': No such file or directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Artemis <ST_DOMAINS> --verbose --output OutputFile.txt --parent.                                    |
	//+=====================================================================================================+
	{
		char *Output = "OutputFile.txt";
		(void)BifrostRemove(Heap, Output, 0);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "-vo", Output, "--parent", NULL },
			"",
			"",
			"Artemis: Input: '10049', Invalid: '54', Duplicates: '43', Output: '9952', Threads: '1'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Reap.Len = 0;
		ArtemisReadHelper__(&Reap, Output);

		Heap->Len = 0;
		ArtemisReadHelper__(Heap, ST_RESULTS);

		if (Heap->Len != Reap.Len || memcmp(Heap->Ptr, Reap.Ptr, Heap->Len) != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Reap.Ptr and Heap->Ptr do not match.\n", ARTEMIS);
			abort();
		}

		Error = BifrostRemove(Heap, Output, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", ARTEMIS, Output, strerror((int)-Error));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Artemis <ST_DOMAINS> --verbose --output Build/Not/Exist/OutputFile.txt.                             |
	//+=====================================================================================================+
	{
		char *Output = "Build/Not/Exist/OutputFile.txt";
		(void)BifrostRemove(Heap, Output, 0);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "-vo", Output, NULL },
			"",
			"Artemis: Failed to open 'Build/Not/Exist/OutputFile.txt' for writing: No such file or directory." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		Error = BifrostRemove(Heap, Output, 0);

		if (Error == 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: '%s' Should not exist.\n", ARTEMIS, Output);
			abort();
		}
	}

	//+=====================================================================================================+
	//| Artemis <ST_DOMAINS> --verbose --output Build/Not/Exist/OutputFile.txt --parent.                    |
	//+=====================================================================================================+
	{
		char *Output = "Build/Not/Exist/OutputFile.txt";
		(void)BifrostRemove(Heap, Output, 0);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "-vo", Output, "-p", NULL },
			"",
			"",
			"Artemis: Input: '10049', Invalid: '54', Duplicates: '43', Output: '9952', Threads: '1'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Reap.Len = 0;
		ArtemisReadHelper__(&Reap, Output);

		Heap->Len = 0;
		ArtemisReadHelper__(Heap, ST_RESULTS);

		if (Heap->Len != Reap.Len || memcmp(Heap->Ptr, Reap.Ptr, Heap->Len) != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Reap.Ptr and Heap->Ptr do not match.\n", ARTEMIS);
			abort();
		}

		Error = BifrostRemove(Heap, "Build/Not", BIFROST_PATH_REMOVEALL);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", ARTEMIS, Output, strerror((int)-Error));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Artemis <ST_DOMAINS> --verbose --output <TESTRESULT>.                                               |
	//+=====================================================================================================+
	{
		char *Output = TESTRESULT;
		(void)BifrostRemove(Heap, Output, 0);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "-vo", Output, NULL },
			"",
			"",
			"Artemis: Input: '10049', Invalid: '54', Duplicates: '43', Output: '9952', Threads: '1'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Reap.Len = 0;
		ArtemisReadHelper__(&Reap, Output);

		Heap->Len = 0;
		ArtemisReadHelper__(Heap, ST_RESULTS);

		if (Heap->Len != Reap.Len || memcmp(Heap->Ptr, Reap.Ptr, Heap->Len) != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Reap.Ptr and Heap->Ptr do not match.\n", ARTEMIS);
			abort();
		}

		Error = BifrostRemove(Heap, Output, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", ARTEMIS, Output, strerror((int)-Error));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Artemis <ST_DOMAINS> --verbose --output <TESTRESULT> --threads 8.                                   |
	//+=====================================================================================================+
	{
		char *Output = TESTRESULT;
		(void)BifrostRemove(Heap, Output, 0);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "-vo", Output, "-t", "8", NULL },
			"",
			"",
			"Artemis: Input: '10049', Invalid: '54', Duplicates: '43', Output: '9952', Threads: '9'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Reap.Len = 0;
		ArtemisReadHelper__(&Reap, Output);

		Heap->Len = 0;
		ArtemisReadHelper__(Heap, ST_RESULTS);

		if (Heap->Len != Reap.Len || memcmp(Heap->Ptr, Reap.Ptr, Heap->Len) != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Reap.Ptr and Heap->Ptr do not match.\n", ARTEMIS);
			abort();
		}

		//+=============================================================================================+
		//| Artemis <ST_DOMAINS> --no-clobber --verbose --output <TESTRESULT>.                          |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "-nvo" TESTRESULT, NULL },
			"",
			"Artemis: Not overwriting existing file '" TESTRESULT "'." TAIL,
			"",
			TRONDHEIM_EXIT_USERERR
		);

		//+=============================================================================================+
		//| Artemis <ST_DOMAINS> --no-clobber --no-limit --verbose --output <TESTRESULT>.               |
		//+=============================================================================================+
		BifrostTestBin(
			Heap,
			(char *[]) { BIN, ST_DOMAINS, "--no-clobber", "--no-limit", "-l", "-vo" TESTRESULT, NULL },
			"",
			"Artemis: Not overwriting existing file '" TESTRESULT "'." TAIL,
			"",
			TRONDHEIM_EXIT_USERERR
		);

		Error = BifrostRemove(Heap, Output, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", ARTEMIS, Output, strerror((int)-Error));
			abort();
		}
	}

	//+=====================================================================================================+
	//| Artemis <MT_DOMAINS> --verbose --output <TESTRESULT> --threads 128.                                    |
	//+=====================================================================================================+
	{
		char *Output = TESTRESULT;
		(void)BifrostRemove(Heap, Output, 0);

		BifrostTestBin(
			Heap,
			(char *[]) { BIN, MT_DOMAINS, "-vo" TESTRESULT, "--threads", "128", NULL },
			"",
			"",
			"Artemis: Input: '312998', Invalid: '421', Duplicates: '10348', Output: '302229', Threads: '129'." TAIL,
			TRONDHEIM_EXIT_SUCCESS
		);

		Reap.Len = 0;
		ArtemisReadHelper__(&Reap, Output);

		Heap->Len = 0;
		ArtemisReadHelper__(Heap, MT_RESULTS);

		if (Heap->Len != Reap.Len || memcmp(Heap->Ptr, Reap.Ptr, Heap->Len) != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Reap.Ptr and Heap->Ptr do not match.\n", ARTEMIS);
			abort();
		}

		Error = BifrostRemove(Heap, Output, 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s': %s.", ARTEMIS, Output, strerror((int)-Error));
			abort();
		}
	}

	BifrostMemFree(Reap.Ptr, Reap.Cap, 1, BIFROST_MEM_ZEROED);
}

int main(void) {
	struct BifrostHeap Heap = { 0 };
	return RunTest__(&Heap), BifrostMemFree(Heap.Ptr, Heap.Cap, 1, BIFROST_MEM_ZEROED), 0;
}
