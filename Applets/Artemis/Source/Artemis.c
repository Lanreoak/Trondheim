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
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "Artemis.h"

//+=============================================================================================================+
//| Runtime limits.                                                                                             |
//+=============================================================================================================+
enum { DOMAIN_MAX = (255), LABEL_MAX = (63), READ_MAX = (512 * 1024 * 1024), THREAD_MAX = (1000) };

//+=============================================================================================================+
//| Converts the characters in Ptr to lowercase and reverses their order.                                       |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Ptr:                                                                                                      |
//|   The string to process. Ptr must be passed in as a non-NULL pointer to a modifiable string.                |
//|                                                                                                             |
//| * Len:                                                                                                      |
//|   The length of Ptr. Len must be the exact length of Ptr, excluding the terminating NUL byte.               |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return the processed string.                                                             |
//+=============================================================================================================+
static char *ArtemisProcessDomain__(char *Ptr, size_t Len) {
	char Tmp = '\0';

	for (size_t Cursor = 0; Cursor < (Len / 2); Cursor += 1) {
		Tmp = BifrostToLower(Ptr[Cursor]);
		Ptr[Cursor] = Ptr[Len - 1 - Cursor];
		Ptr[Len - 1 - Cursor] = Tmp;
	}

	return Ptr;
}

//+=============================================================================================================+
//| Helper function that provides string comparison results for qsort(3).                                       |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * S1, S2:                                                                                                   |
//|   The strings to compare. S1 and S2 must be passed in as non-NULL pointers to NUL terminated strings.       |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return an int, following memcmp(3) semantics for ordering.                               |
//+=============================================================================================================+
static int ArtemisQSortHelper__(const void *S1, const void *S2) {
	const unsigned char *S1__ = *(const unsigned char **)S1;
	const unsigned char *S2__ = *(const unsigned char **)S2;

	unsigned char S1Len = S1__[0];
	unsigned char S2Len = S2__[0];

	if (S1Len == 0 || S2Len == 0) {
		return S2Len - S1Len;
	}

	for (int Len = (S1Len > S2Len) ? S2Len : S1Len, Diff = 0; Len != 0; Len -= 1) {
		Diff = (S1__ += 1)[0] - (S2__ += 1)[0];

		if (Diff != 0) {
			return Diff;
		}
	}

	return S1Len - S2Len;
}

//+=============================================================================================================+
//| Counts and returns the number of valid domain names in Heap.                                                |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory containing the data read from the input file. Heap must be passed in as a non-NULL pointer.    |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return the number of valid wildcard domain names in Heap.                                |
//+=============================================================================================================+
static size_t ArtemisCountDomains__(struct BifrostHeap *Heap) {
	size_t Domains = 0;

	for (struct BifrostToken Line = { 0 }, Host = { 0 }; BifrostSplit(&Line, Heap->Ptr, Heap->Len, "\n") == 0; Host.Ind = 0) {
		if (Line.Len < 3 || Line.Len > DOMAIN_MAX || Line.Ptr[0] != '*' || Line.Ptr[1] != '.') {
			goto ResumeParsing;
		}

		while (BifrostSplit(&Host, Line.Ptr, Line.Len, ".") == 0) {
			if (Host.Len == 0 || Host.Len > LABEL_MAX || Host.Ptr[0] == '-' || Host.Ptr[Host.Len - 1] == '-') {
				goto ResumeParsing;
			}

			for (size_t Cursor = (Host.Ind == 2 && Host.Ptr[0] == '*') ? 1 : 0; Cursor < Host.Len; Cursor += 1) {
				if (Host.Ptr[Cursor] != '-' && BifrostIsAlnum(Host.Ptr[Cursor]) == -1) {
					goto ResumeParsing;
				}
			}
		}

		Domains += 1;
	ResumeParsing:;
	}

	return Domains;
}

//+=============================================================================================================+
//| Encodes and collects all the valid domain names in Heap.                                                    |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory containing the data read from the input file. Heap must be passed in as a non-NULL pointer.    |
//|                                                                                                             |
//| * Array:                                                                                                    |
//|   The array to store the domain names into. Array must be passed in as a non-NULL pointer to a dynamic      |
//|   array already allocated using the result of ArtemisCountDomains__().                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return the number of invalid wildcard domain names in Heap.                              |
//+=============================================================================================================+
static size_t ArtemisCollectDomains__(struct BifrostHeap *Heap, struct ArtemisArray *Array) {
	size_t Invalid = 0;

	for (struct BifrostToken Line = { 0 }, Host = { 0 }; BifrostSplit(&Line, Heap->Ptr, Heap->Len, "\n") == 0; Host.Ind = 0) {
		if (Line.Len < 3 || Line.Len > DOMAIN_MAX || Line.Ptr[0] != '*' || Line.Ptr[1] != '.') {
			goto ResumeParsing;
		}

		while (BifrostSplit(&Host, Line.Ptr, Line.Len, ".") == 0) {
			if (Host.Len == 0 || Host.Len > LABEL_MAX || Host.Ptr[0] == '-' || Host.Ptr[Host.Len - 1] == '-') {
				goto ResumeParsing;
			}

			for (size_t Cursor = (Host.Ind == 2 && Host.Ptr[0] == '*') ? 1 : 0; Cursor < Host.Len; Cursor += 1) {
				if (Host.Ptr[Cursor] != '-' && BifrostIsAlnum(Host.Ptr[Cursor]) == -1) {
					goto ResumeParsing;
				}
			}
		}

		Line.Ptr[Line.Len] = (char)Line.Len, Array->Ptr[Array->Len -= 1] = ArtemisProcessDomain__(Line.Ptr, Line.Len + 1);
		continue;

	ResumeParsing:
		Invalid += 1;
	}

	return qsort(Array->Ptr, Array->Len = Array->Cap, sizeof(Array->Ptr[0]), ArtemisQSortHelper__), Invalid;
}

//+=============================================================================================================+
//| Efficiently removes redundant wildcard (sub)domain names from Ptr.                                          |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Ptr:                                                                                                      |
//|   The array containing the domain names to process. Ptr must be passed in as a non-NULL pointer.            |
//|                                                                                                             |
//| * Len:                                                                                                      |
//|   The total number of domain names stored in Ptr.                                                           |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return the number of domains names "removed" from Ptr.                                   |
//+=============================================================================================================+
static size_t ArtemisRemoveDuplicates__(char *Ptr[], size_t Len) {
	struct BifrostSlice Outer = { 0 }, Inner = { 0 };
	size_t Removed = 0;

	for (size_t OuterIndex = 0, InnerIndex = 0, Min = 0; OuterIndex < Len; OuterIndex += 1) {
		Outer.Len = (unsigned char)Ptr[OuterIndex][0];

		if (Outer.Len == 0) {
			continue;
		}

		Outer.Ptr = &Ptr[OuterIndex][1];

		for (InnerIndex = OuterIndex + 1; InnerIndex < Len; InnerIndex += 1) {
			Inner.Len = (unsigned char)Ptr[InnerIndex][0];

			if (Inner.Len == 0) {
				continue;
			}

			Inner.Ptr = &Ptr[InnerIndex][1];
			Min = (Inner.Len < Outer.Len) ? Inner.Len : Outer.Len;

			if (Outer.Ptr[Min - 2] == Inner.Ptr[Min - 2] && Outer.Ptr[Min - 3] == Inner.Ptr[Min - 3] && memcmp(Outer.Ptr, Inner.Ptr, Min - 3) == 0) {
				Ptr[InnerIndex][0] = 0; Removed += 1;
			}
		}
	}

	return Removed;
}

//+=============================================================================================================+
//| Helper function that provides domain name processing for pthread_create(3).                                 |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Arg:                                                                                                      |
//|   The structure containing the information about the current thread. Arg must be passed in as a non-NULL    |
//|   pointer.                                                                                                  |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return a pointer to an ArtemisThread structure.                                          |
//+=============================================================================================================+
static void *ArtemisThreadHelper__(void *Arg) {
	for (struct ArtemisThread *Thread = Arg; Thread->Ptr != NULL; /* ( x _ x) */) {
		Thread->Removed = ArtemisRemoveDuplicates__(Thread->Ptr, Thread->Len);
		(void)pthread_barrier_wait(Thread->Barrier);
		(void)pthread_barrier_wait(Thread->Barrier);
	}

	return Arg;
}

//+=============================================================================================================+
//| Processes wildcard domain names in chunks across multiple threads.                                          |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory containing the data read from the input file. Heap must be passed in as a non-NULL pointer.    |
//|                                                                                                             |
//| * Thread:                                                                                                   |
//|   The array of thread information structures. Thread must be passed in as a non-NULL pointer.               |
//|                                                                                                             |
//| * Array:                                                                                                    |
//|   The array containing the domain names to process. Array must be passed in as a non-NULL pointer.          |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing user specified options.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int ArtemisThreadDispatch__(struct BifrostHeap *Heap, struct ArtemisThread Thread[], struct ArtemisArray *Array, struct ArtemisOpt UserOpt) {
	pthread_barrier_t Barrier = { 0 };
	int Error = pthread_barrier_init(&Barrier, NULL, (unsigned int)UserOpt.Thread.Arg + 1);

	if (Error != 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to create thread barrier: %s.\n", ARTEMIS, strerror(Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	size_t Len = Array->Len / UserOpt.Thread.Arg;
	size_t Rem = Array->Len % UserOpt.Thread.Arg;

	for (size_t Index = 0; Index < UserOpt.Thread.Arg; Index += 1) {
		Thread[Index].Ptr = &Array->Ptr[Len * Index];
		Thread[Index].Len = (Index + 1 == UserOpt.Thread.Arg) ? Len + Rem : Len;
		Thread[Index].Barrier = &Barrier;

		Error = pthread_create(&Thread[Index].Id, NULL, ArtemisThreadHelper__, &Thread[Index]);

		if (Error != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to spawn thread '%zu': %s.\n", ARTEMIS, Index, strerror(Error));
			exit(Error);
		}
	}

	for (size_t Index = 0, Removed = 0; /* ( x _ x ) */; /* ( x _ x) */) {
		(void)pthread_barrier_wait(&Barrier);

		for (Index = 0, Removed = 0; Index < UserOpt.Thread.Arg; Index += 1) {
			Removed += Thread[Index].Removed;
		}

		if (Removed == 0) {
			for (Index = 0; Index < UserOpt.Thread.Arg; Index += 1) {
				Thread[Index].Ptr = NULL;
			}

			(void)pthread_barrier_wait(&Barrier);

			for (Index = 0; Index < UserOpt.Thread.Arg; Index += 1) {
				(void)pthread_join(Thread[Index].Id, NULL);
			}

			return pthread_barrier_destroy(&Barrier), TRONDHEIM_EXIT_SUCCESS;
		}

		qsort(Array->Ptr, Array->Len, sizeof(Array->Ptr[0]), ArtemisQSortHelper__);

		Array->Len -= Removed;
		Len = Array->Len / UserOpt.Thread.Arg;
		Rem = Array->Len % UserOpt.Thread.Arg;

		for (Index = 0; Index < UserOpt.Thread.Arg; Index += 1) {
			Thread[Index].Ptr = &Array->Ptr[Len * Index];
			Thread[Index].Len = (Index + 1 == UserOpt.Thread.Arg) ? Len + Rem : Len;
		}

		(void)pthread_barrier_wait(&Barrier);
	}
}

//+=============================================================================================================+
//| Decodes and writes all the domains names in Array into UserOpt.Output.                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory containing the data read from the input file. Heap must be passed in as a non-NULL pointer.    |
//|                                                                                                             |
//| * Array:                                                                                                    |
//|   The array containing the processed domain names. Array must be passed in as a non-NULL pointer.           |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing user specified options.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return either of the TRONDHEIM_EXIT_* constants, depending on the exit state.            |
//+=============================================================================================================+
static int ArtemisPostProcess__(struct BifrostHeap *Heap, struct BifrostHeap Reap, struct ArtemisArray *Array, struct ArtemisOpt UserOpt) {
	int File = open(UserOpt.Output.Arg, O_WRONLY | O_MSLOP | O_CREAT | O_TRUNC | ((UserOpt.NoClobber == 1) ? O_EXCL : 0), S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

	if (File < 0) {
		if (errno == EEXIST && UserOpt.NoClobber == 1) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Not overwriting existing file '%s'.\n", ARTEMIS, UserOpt.Output.Arg);
			return TRONDHEIM_EXIT_USERERR;
		}
		else {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to open '%s' for writing: %s.\n", ARTEMIS, UserOpt.Output.Arg, strerror(errno));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	{
		for (size_t Index = 0; Index < Array->Len; Index += 1) {
			(void)ArtemisProcessDomain__(&Array->Ptr[Index][1], (unsigned char)Array->Ptr[Index][0]);
		}

		qsort(Array->Ptr, Array->Len, sizeof(Array->Ptr[0]), ArtemisQSortHelper__);

		for (size_t Index = Reap.Len = 0, Len = 0; Index < Array->Len; Index += 1) {
			(void)memcpy(&Reap.Ptr[Reap.Len], &Array->Ptr[Index][1], Len = (unsigned char)Array->Ptr[Index][0]);
			Reap.Ptr[Reap.Len += Len] = '\n'; Reap.Len += 1;
		}
	}

	int Error = BifrostWrite(Reap.Ptr, Reap.Len, File, 0);
	(void)close(File);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to write into '%s': %s.\n", ARTEMIS, UserOpt.Output.Arg, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}
	
	if (UserOpt.Verbose == 1) {
		(void)BifrostHeapWrite(Heap, STDOUT_FILENO, 0,
			"%s: Input: '%zu', Invalid: '%zu', Duplicates: '%zu', Output: '%zu', Threads: '%zu'.\n",
			ARTEMIS, Array->Cap + Array->Inv, Array->Inv, Array->Cap - Array->Len, Array->Len, UserOpt.Thread.Arg + 1
		);
	}
	
	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Removes redundant wildcard (sub)domain names from Source.                                                   |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as non-NULL pointer and Heap->Cap must be      |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Source:                                                                                                   |
//|   The filepath of the input file. Source must be passed in as a non-NULL pointer to a NUL terminated        |
//|   string.                                                                                                   |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing user specified options.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Artemis__(struct BifrostHeap *Heap, const char *Source, struct ArtemisOpt UserOpt) {
	// Create the output directory first, so the memory can be safely reused.
	if (UserOpt.Parent == 1) {
		long long int Error = BifrostCreateDirname(Heap, UserOpt.Output.Arg, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH);

		if (Error < 0 && Error != -EEXIST) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to create output directory: %s.\n", ARTEMIS, strerror((int)-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	int File = open(Source, O_RDONLY | O_MSLOP);

	if (File < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to open '%s': %s.\n", ARTEMIS, Source, strerror(errno));
		return TRONDHEIM_EXIT_FAILURE;
	}

	int Error = BifrostRead((Heap->Len = 0, Heap), (UserOpt.NoLimit == 1) ? 0 : READ_MAX, File, BIFROST_IO_SIZEHINT);
	(void)close(File);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to read from '%s': %s.\n", ARTEMIS, Source, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	struct ArtemisArray Array = { .Len = ArtemisCountDomains__(Heap), .Cap = Array.Len };

	if (Array.Len == 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: No valid wildcard domain names were found in '%s'.\n", ARTEMIS, Source);
		return TRONDHEIM_EXIT_FAILURE;
	}

	size_t New = ((Heap->Len + 1) * 2) + BifrostAlignLen(Array.Len, sizeof(char *), __alignof__(char *));

	// Only spawn threads when the user explicitly requests it.
	if (UserOpt.Thread.Arg != 0 && Array.Len > UserOpt.Thread.Arg) {
		New += BifrostAlignLen(UserOpt.Thread.Arg, sizeof(struct ArtemisThread), __alignof__(struct ArtemisThread));
	}

	if (New > Heap->Cap) {
		Error = BifrostMemAlloc((void **)&Heap->Ptr, &Heap->Cap, 1, New, BIFROST_MEM_RALLOC);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to allocate memory for the domain name array: %s.\n", ARTEMIS, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	Array.Inv = ArtemisCollectDomains__(Heap, (Array.Ptr = BifrostAlignPtr(&Heap->Ptr[Heap->Len + 1], __alignof__(char *)), &Array));

	if (UserOpt.Thread.Arg != 0 && Array.Len > UserOpt.Thread.Arg) {
		Error = ArtemisThreadDispatch__(Heap, BifrostAlignPtr(&Array.Ptr[Array.Len], __alignof__(struct ArtemisThread)), &Array, UserOpt);

		if (Error != TRONDHEIM_EXIT_SUCCESS) {
			return Error;
		}
	}
	else {
		size_t Removed = ArtemisRemoveDuplicates__(Array.Ptr, Array.Len);
		UserOpt.Thread.Arg = 0;
		qsort(Array.Ptr, Array.Len, sizeof(Array.Ptr[0]), ArtemisQSortHelper__), Array.Len -= Removed;
	}

	if (Array.Len == Array.Cap && Array.Inv == 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: No duplicate or invalid (sub)domains were found in '%s'.\n", ARTEMIS, Source);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return ArtemisPostProcess__(Heap, (struct BifrostHeap) { .Ptr = BifrostAlignPtr(&Array.Ptr[Array.Len], 1), .Cap = Heap->Len + 1 }, &Array, UserOpt);
}

//+=============================================================================================================+
//| Main function / entry point for Artemis.                                                                    |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as non-NULL pointer and Heap->Cap must be      |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Argv:                                                                                                     |
//|   The array containing the command line arguments to parse. Argv must be passed in as a non-NULL pointer.   |
//|   Argv must contain modifiable, NUL terminated strings.                                                     |
//|                                                                                                             |
//| * Argc:                                                                                                     |
//|   The total number of objects stored in Argv.                                                               |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
int ArtemisMain(struct BifrostHeap *Heap, int Argc, char *Argv[]) {
	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "--help",
			.ShtOpt = "-h",
			.Ident  = 'h',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--no-clobber",
			.ShtOpt = "-n",
			.Ident  = 'n',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--no-limit",
			.ShtOpt = "-l",
			.Ident  = 'l',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--output",
			.ShtOpt = "-o",
			.Ident  = 'o',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--parent",
			.ShtOpt = "-p",
			.Ident  = 'p',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--threads",
			.ShtOpt = "-t",
			.Ident  = 't',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--verbose",
			.ShtOpt = "-v",
			.Ident  = 'v',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--version",
			.ShtOpt = "-V",
			.Ident  = 'V',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
	};

	struct ApolloOptRes OptRes = { 0 };
	int Error = 0;

	struct ArtemisOpt UserOpt = { 0 };

	while ((Error = ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), 0)) == 0) {
		switch (OptRes.Ident) {
			case 'h':
				UserOpt.Help = 1;
				break;

			case 'l':
				UserOpt.NoLimit = 1;
				break;

			case 'n':
				UserOpt.NoClobber = 1;
				break;

			case 'o':
				if (UserOpt.Output.Arg == NULL) {
					UserOpt.Output = (__typeof__(UserOpt.Output)) { .Opt = OptRes.Option, .Arg = OptRes.OptArg };
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed. '%s:%s' conflicts with previous directive '%s:%s'.\n", ARTEMIS, OptRes.Option, OptRes.OptArg, UserOpt.Output.Opt, UserOpt.Output.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'p':
				UserOpt.Parent = 1;
				break;

			case 't':
				if (UserOpt.Thread.Arg != 0) {
					(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed. '%s:%s' conflicts with previous directive '%s:%zu'.\n", ARTEMIS, OptRes.Option, OptRes.OptArg, UserOpt.Thread.Opt, UserOpt.Thread.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				uintmax_t Parsed = 0; Error = BifrostParseInt(OptRes.OptArg, &Parsed, 1, THREAD_MAX, 10);

				if (Error < 0) {
					(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to parse directive '%s' for '%s': %s.\n", ARTEMIS, OptRes.OptArg, OptRes.Option, strerror(-Error));
					return TRONDHEIM_EXIT_FAILURE;
				}

				UserOpt.Thread = (__typeof__(UserOpt.Thread)) { .Opt = OptRes.Option, .Arg = (size_t)Parsed };
				break;

			case 'V':
				UserOpt.Info = 1;
				break;

			case 'v':
				UserOpt.Verbose = 1;
				break;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unhandled Option '%s'. This is a bug, stop trying to eat it.\n", ARTEMIS, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;
		}
	}

	switch (Error) {
		case APOLLO_EXIT_NOFAILURE:
			break;

		case APOLLO_EXIT_INVLNGOPT:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unrecognized option '%s'.\n", ARTEMIS, OptRes.Option);
			return TRONDHEIM_EXIT_CLERROR;

		case APOLLO_EXIT_INVSHTOPT:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Invalid option -- '%s'.\n", ARTEMIS, &OptRes.Option[1]);
			return TRONDHEIM_EXIT_CLERROR;

		case APOLLO_EXIT_MISOPTARG:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: An argument is required for '%s' but none was supplied.\n", ARTEMIS, OptRes.Option);
			return TRONDHEIM_EXIT_CLERROR;

		case APOLLO_EXIT_INVOPTARG:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: '%s' does not accept any arguments but '%s' was supplied.\n", ARTEMIS, OptRes.Option, OptRes.OptArg);
			return TRONDHEIM_EXIT_CLERROR;

		default:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: API precondition violation. Please, ignore the unmarked van outside.\n", ARTEMIS);
			return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Help == 1) {
		(void)BifrostWrite(ArtemisHelp, sizeof(ArtemisHelp) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Info == 1) {
		(void)BifrostWrite(ArtemisInfo, sizeof(ArtemisInfo) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	switch (OptRes.PosLen) {
		case 0:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed. Missing input file argument.\n", ARTEMIS);
			return TRONDHEIM_EXIT_FAILURE;

		case 1:
			if (UserOpt.Output.Arg != NULL) {
				return Artemis__(Heap, OptRes.PosArg[0], UserOpt);
			}

			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed. The '--output' option was not specified.\n", ARTEMIS);
			return TRONDHEIM_EXIT_FAILURE;

		default:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unexpected argument '%s'.\n", ARTEMIS, OptRes.PosArg[1]);
			return TRONDHEIM_EXIT_FAILURE;
	}
}
