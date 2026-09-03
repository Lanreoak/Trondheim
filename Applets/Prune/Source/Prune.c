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

#include "Prune.h"

//+=============================================================================================================+
//| Runtime limits.                                                                                             |
//+=============================================================================================================+
enum { DOMAIN_MAX = (255), LABEL_MAX = (63), READ_MAX = (128 * 1024 * 1024), THREAD_MAX = (1000) };

//+=============================================================================================================+
//| Remove or backup the OUTPUT file if it already exists.                                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as a non-NULL pointer and Heap->Cap must be    |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Path:                                                                                                     |
//|   The file to remove. Path must be passed in as a non-NULL pointer to a non-empty, NUL terminated string.   |
//|                                                                                                             |
//| * Renamed:                                                                                                  |
//|   The integer to use in tracking backup file creation. Renamed must be passed in as a non-NULL pointer.     |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int PruneClobber__(struct BifrostHeap *Heap, const char *Path, int *Renamed, struct PruneOpt UserOpt) {
	struct stat Stat = { 0 };

#if defined(_WIN32)
	int Error = stat(Path, &Stat);
#else
	int Error = lstat(Path, &Stat);
#endif

	if (Error < 0) {
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Interactive != NULL) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Do you want to overwrite '%s'? ", PRUNE, Path), Error = BifrostRead((Heap->Len = 0, Heap), 0, STDIN_FILENO, BIFROST_IO_READLINE);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Not replacing '%s'. Failed to read from the standard input: %s.\n", PRUNE, Path, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (Heap->Len != 1 && (Heap->Len != 2 || BifrostToLower(Heap->Ptr[0]) != 'y')) {
			if (UserOpt.Verbose == 1) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Not replacing '%s'.\n", PRUNE, Path);
			}

			return TRONDHEIM_EXIT_USERERR;
		}
	}

	if (UserOpt.Backup.Opt != NULL) {
		Error = BifrostHeapAppend((Heap->Len = 0, Heap), "%s%s", Path, UserOpt.Backup.Arg);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to construct '%s' backup filepath: %s.\n", PRUNE, Path, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (rename(Path, Heap->Ptr) < 0) {
			if (errno == ENOENT) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to rename '%s' to '%s%s': Race condition detected.\n", PRUNE, Path, Path, UserOpt.Backup.Arg);
				return TRONDHEIM_EXIT_RACEERR;
			}
			else {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to rename '%s' to '%s%s': %s.\n", PRUNE, Path, Path, UserOpt.Backup.Arg, strerror(errno));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}

		*Renamed = 1;
	}

	if (UserOpt.Backup.Opt == NULL && (UserOpt.Interactive != NULL || UserOpt.Clobber != NULL)) {
		Error = ((((Stat.st_mode & S_IFMT) == S_IFDIR) ? rmdir(Path) : unlink(Path)) < 0) ? -errno : 0;

		if (Error < 0) {
			if (Error == -ENOENT || Error == -EISDIR || Error == -ENOTDIR) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to overwrite '%s': Race condition detected.\n", PRUNE, Path);
				return TRONDHEIM_EXIT_RACEERR;
			}
			else {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to overwrite '%s': %s.\n", PRUNE, Path, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}
	}

	return TRONDHEIM_EXIT_SUCCESS;
}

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
static char *PruneProcessDomain__(char *Ptr, size_t Len) {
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
static int PruneQsortHelper__(const void *S1, const void *S2) {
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
static size_t PruneCountDomains__(struct BifrostHeap *Heap) {
	struct BifrostToken Line = { 0 };
	struct BifrostToken Host = { 0 };

	size_t Valid = 0;

	for (size_t Index = 0; BifrostSplit(&Line, Heap->Ptr, Heap->Len, "\n") == 0; /* ( x _ x) */) {
		if (Line.Len > 0 && Line.Ptr[Line.Len - 1] == '\r') {
			Line.Len -= 1;
		}

		if (Line.Len < 3 || Line.Len > DOMAIN_MAX || Line.Ptr[0] != '*' || Line.Ptr[1] != '.') {
			goto ResumeParsing;
		}

		for (Host.Ind = 2; BifrostSplit(&Host, Line.Ptr, Line.Len, ".") == 0; /* ( x _ x) */) {
			if (Host.Len == 0 || Host.Len > LABEL_MAX || Host.Ptr[0] == '-' || Host.Ptr[Host.Len - 1] == '-') {
				goto ResumeParsing;
			}

			for (Index = 0; Index < Host.Len; Index += 1) {
				if (Host.Ptr[Index] != '-' && BifrostIsAlnum(Host.Ptr[Index]) == -1) {
					goto ResumeParsing;
				}
			}
		}

		Valid += 1;
	ResumeParsing:;
	}

	return Valid;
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
//|   array already allocated using the result of PruneCountDomains__().                                        |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return the number of invalid wildcard domain names in Heap.                              |
//+=============================================================================================================+
static size_t PruneCollectDomains__(struct BifrostHeap *Heap, struct PruneArray *Array) {
	struct BifrostToken Line = { 0 };
	struct BifrostToken Host = { 0 };

	size_t Invalid = 0;

	for (size_t Index = 0; BifrostSplit(&Line, Heap->Ptr, Heap->Len, "\n") == 0; /* ( x _ x) */) {
		if (Line.Len > 0 && Line.Ptr[Line.Len - 1] == '\r') {
			Line.Len -= 1;
		}

		if (Line.Len < 3 || Line.Len > DOMAIN_MAX || Line.Ptr[0] != '*' || Line.Ptr[1] != '.') {
			goto ResumeParsing;
		}

		for (Host.Ind = 2; BifrostSplit(&Host, Line.Ptr, Line.Len, ".") == 0; /* ( x _ x) */) {
			if (Host.Len == 0 || Host.Len > LABEL_MAX || Host.Ptr[0] == '-' || Host.Ptr[Host.Len - 1] == '-') {
				goto ResumeParsing;
			}

			for (Index = 0; Index < Host.Len; Index += 1) {
				if (Host.Ptr[Index] != '-' && BifrostIsAlnum(Host.Ptr[Index]) == -1) {
					goto ResumeParsing;
				}
			}
		}

		Line.Ptr[Line.Len] = (char)Line.Len, Array->Ptr[Array->Len -= 1] = PruneProcessDomain__(Line.Ptr, Line.Len + 1);
		continue;

	ResumeParsing:
		Invalid += 1;
	}

	return qsort(Array->Ptr, Array->Len = Array->Cap, sizeof(Array->Ptr[0]), PruneQsortHelper__), Invalid;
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
static size_t PruneRemoveDuplicates__(char *Ptr[], size_t Len) {
	struct BifrostSlice Outer = { 0 };
	struct BifrostSlice Inner = { 0 };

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

			Inner.Ptr = &Ptr[InnerIndex][1], Min = (Inner.Len < Outer.Len) ? Inner.Len : Outer.Len;

			if (Outer.Ptr[Min - 2] == Inner.Ptr[Min - 2] && Outer.Ptr[Min - 3] == Inner.Ptr[Min - 3] && memcmp(Outer.Ptr, Inner.Ptr, Min - 3) == 0) {
				Ptr[InnerIndex][0] = 0, Removed += 1;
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
//| This function will return a pointer to an PruneThread structure.                                            |
//+=============================================================================================================+
static void *PruneThreadHelper__(void *Arg) {
	for (struct PruneThread *Thread = Arg; Thread->Ptr != NULL; /* ( x _ x) */) {
		Thread->Removed = PruneRemoveDuplicates__(Thread->Ptr, Thread->Len);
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
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int PruneThreadDispatch__(struct BifrostHeap *Heap, struct PruneThread Thread[], struct PruneArray *Array, struct PruneOpt UserOpt) {
	pthread_barrier_t Barrier = { 0 };
	int Error = pthread_barrier_init(&Barrier, NULL, (unsigned int)UserOpt.Thread.Val + 1);

	if (Error != 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to create thread barrier: %s.\n", PRUNE, strerror(Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	size_t Len = Array->Len / UserOpt.Thread.Val;
	size_t Rem = Array->Len % UserOpt.Thread.Val;

	for (size_t Index = 0; Index < UserOpt.Thread.Val; Index += 1) {
		Thread[Index].Ptr = &Array->Ptr[Len * Index];
		Thread[Index].Len = (Index + 1 == UserOpt.Thread.Val) ? Len + Rem : Len;
		Thread[Index].Barrier = &Barrier;

		Error = pthread_create(&Thread[Index].Id, NULL, PruneThreadHelper__, &Thread[Index]);

		if (Error != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to spawn thread '%zu': %s.\n", PRUNE, Index, strerror(Error));
			exit(Error);
		}
	}

	for (size_t Index = 0, Removed = 0; /* ( x _ x ) */; /* ( x _ x) */) {
		(void)pthread_barrier_wait(&Barrier);

		for (Index = 0, Removed = 0; Index < UserOpt.Thread.Val; Index += 1) {
			Removed += Thread[Index].Removed;
		}

		if (Removed == 0) {
			for (Index = 0; Index < UserOpt.Thread.Val; Index += 1) {
				Thread[Index].Ptr = NULL;
			}

			(void)pthread_barrier_wait(&Barrier);

			for (Index = 0; Index < UserOpt.Thread.Val; Index += 1) {
				(void)pthread_join(Thread[Index].Id, NULL);
			}

			return pthread_barrier_destroy(&Barrier), TRONDHEIM_EXIT_SUCCESS;
		}

		qsort(Array->Ptr, Array->Len, sizeof(Array->Ptr[0]), PruneQsortHelper__), Array->Len -= Removed;

		Len = Array->Len / UserOpt.Thread.Val;
		Rem = Array->Len % UserOpt.Thread.Val;

		for (Index = 0; Index < UserOpt.Thread.Val; Index += 1) {
			Thread[Index].Ptr = &Array->Ptr[Len * Index];
			Thread[Index].Len = (Index + 1 == UserOpt.Thread.Val) ? Len + Rem : Len;
		}

		(void)pthread_barrier_wait(&Barrier);
	}
}

//+=============================================================================================================+
//| Decodes and writes all the domains names in Array into the specified output file.                           |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory containing the data read from the input file. Heap must be passed in as a non-NULL pointer.    |
//|                                                                                                             |
//| * Reap:                                                                                                     |
//|   The memory to use in this function. Reap must be passed in as a non-NULL pointer and Reap->Cap must be    |
//|   0 or < PTRDIFF_MAX. Additionally, Reap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Array:                                                                                                    |
//|   The array containing the processed domain names. Array must be passed in as a non-NULL pointer.           |
//|                                                                                                             |
//| * OutPath:                                                                                                  |
//|   The filepath of the output file. OutPath must be passed in as a non-NULL pointer to a NUL terminated      |
//|   string.                                                                                                   |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing user specified options.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int PrunePostProcess__(struct BifrostHeap *Heap, struct BifrostHeap *Reap, struct PruneArray *Array, const char *OutPath, struct PruneOpt UserOpt) {
	int Renamed = 0; int Error = PruneClobber__(Reap, OutPath, &Renamed, UserOpt);

	if (Error != TRONDHEIM_EXIT_SUCCESS) {
		return Error;
	}

	if (UserOpt.Parent == 1) {
		Error = (int)BifrostCreateDirname(Reap, OutPath, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH);

		if (Error < 0 && Error != -EEXIST) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to create target directory: %s.\n", PRUNE, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	int File = open(OutPath, O_WRONLY | O_MSLOP | O_CREAT | O_TRUNC | O_EXCL, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

	if (File < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to open output file '%s': %s.\n", PRUNE, OutPath, strerror(errno));
		return TRONDHEIM_EXIT_FAILURE;
	}

	for (size_t Index = 0, Len = Reap->Len = 0; Index < Array->Len; Index += 1) {
		(void)PruneProcessDomain__(&Array->Ptr[Index][1], Len = (unsigned char)Array->Ptr[Index][0]);
		Reap->Len += (Len + 1);
	}

	if (Reap->Len >= Reap->Cap) {
		Error = BifrostMemAlloc((void **)&Reap->Ptr, &Reap->Cap, 1, Reap->Len + 1, BIFROST_MEM_RALLOC);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to reallocate memory for the output buffer: %s.\n", PRUNE, strerror(-Error));
			(void)close(File);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	qsort(Array->Ptr, Array->Len, sizeof(Array->Ptr[0]), PruneQsortHelper__);

	for (size_t Index = 0, Len = Reap->Len = 0; Index < Array->Len; Index += 1) {
		(void)memcpy(&Reap->Ptr[Reap->Len], &Array->Ptr[Index][1], Len = (unsigned char)Array->Ptr[Index][0]);
		Reap->Ptr[Reap->Len += Len] = '\n', Reap->Len += 1;
	}

	Error = BifrostWrite(Reap->Ptr, Reap->Len, File, 0);
	(void)close(File);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to write into the output file '%s': %s.\n", PRUNE, OutPath, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}
	
	if (UserOpt.Verbose == 1) {
		(void)BifrostHeapWrite(Heap, STDOUT_FILENO, 0,
			"%s: Input: '%zu', Invalid: '%zu', Duplicates: '%zu', Output: '%zu', Threads: '%zu'.\n",
			PRUNE, Array->Cap + Array->Inv, Array->Inv, Array->Cap - Array->Len, Array->Len, UserOpt.Thread.Val + 1
		);
	}
	
	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Removes redundant wildcard (sub)domain names from Source.                                                   |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap, Reap:                                                                                               |
//|   The memory to use in this function. Heap and Reap must be passed in as non-NULL pointers, the Cap field   |
//|   in both structures must be 0 or < PTRDIFF_MAX and the memory referred to by both structures must be       |
//|   freed by the caller.                                                                                      |
//|                                                                                                             |
//| * InpPath:                                                                                                  |
//|   The filepath of the input file. InpPath must be passed in as a non-NULL pointer to a NUL terminated       |
//|   string.                                                                                                   |
//|                                                                                                             |
//| * OutPath:                                                                                                  |
//|   The filepath of the output file. OutPath must be passed in as a non-NULL pointer to a NUL terminated      |
//|   string.                                                                                                   |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Prune__(struct BifrostHeap *Heap, struct BifrostHeap *Reap, const char *InpPath, const char *OutPath, struct PruneOpt UserOpt) {
	int File = open(InpPath, O_RDONLY | O_MSLOP);

	if (File < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to open input file '%s': %s.\n", PRUNE, InpPath, strerror(errno));
		return TRONDHEIM_EXIT_FAILURE;
	}

	int Error = BifrostRead((Heap->Len = 0, Heap), (UserOpt.NoLimit == 1) ? 0 : READ_MAX, File, BIFROST_IO_SIZEHINT);
	(void)close(File);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to read input file '%s': %s.\n", PRUNE, InpPath, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	struct PruneArray Array = { .Len = PruneCountDomains__(Heap), .Cap = Array.Len };

	if (Array.Len == 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: The input file '%s' does not contain any valid wildcard domain name.\n", PRUNE, InpPath);
		return TRONDHEIM_EXIT_FAILURE;
	}

	size_t New = Heap->Len + 1 + BifrostAlignLen(Array.Len, sizeof(char *), __alignof__(char *));

	// Only spawn threads when the user explicitly requests it.
	if (UserOpt.Thread.Val != 0 && Array.Len > UserOpt.Thread.Val) {
		New += BifrostAlignLen(UserOpt.Thread.Val, sizeof(struct PruneThread), __alignof__(struct PruneThread));
	}

	if (New > Heap->Cap) {
		Error = BifrostMemAlloc((void **)&Heap->Ptr, &Heap->Cap, 1, New, BIFROST_MEM_RALLOC);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to reallocate memory for the domain name array: %s.\n", PRUNE, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	Array.Inv = PruneCollectDomains__(Heap, (Array.Ptr = BifrostAlignPtr(&Heap->Ptr[Heap->Len + 1], __alignof__(char *)), &Array));
	
	if (UserOpt.Thread.Val != 0 && Array.Len > UserOpt.Thread.Val) {
		Error = PruneThreadDispatch__(Heap, BifrostAlignPtr(&Array.Ptr[Array.Len], __alignof__(struct PruneThread)), &Array, UserOpt);

		if (Error != TRONDHEIM_EXIT_SUCCESS) {
			return Error;
		}
	}
	else {
		size_t Removed = PruneRemoveDuplicates__(Array.Ptr, Array.Len);
		UserOpt.Thread.Val = 0;
		qsort(Array.Ptr, Array.Len, sizeof(Array.Ptr[0]), PruneQsortHelper__), Array.Len -= Removed;
	}

	if (Array.Len == Array.Cap && Array.Inv == 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: The input file '%s' does not contain any invalid or duplicate wildcard domain name.\n", PRUNE, InpPath);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return PrunePostProcess__(Heap, Reap, &Array, OutPath, UserOpt);
}

//+=============================================================================================================+
//| Main function / entry point for Prune.                                                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as a non-NULL pointer and Heap->Cap must be    |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Argv:                                                                                                     |
//|   The array containing the command line arguments to parse. Argv must be passed in as a non-NULL pointer    |
//|   to a NULL terminated array of modifiable, NUL terminated strings.                                         |
//|                                                                                                             |
//| * Argc:                                                                                                     |
//|   The total number of objects stored in Argv.                                                               |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
int PruneMain(struct BifrostHeap *Heap, int Argc, char *Argv[]) {
	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "--backup",
			.ShtOpt = "-b",
			.Ident  = 'b',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--clobber",
			.ShtOpt = "-c",
			.Ident  = 'c',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--help",
			.ShtOpt = "-h",
			.Ident  = 'h',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--interactive",
			.ShtOpt = "-i",
			.Ident  = 'i',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--no-limit",
			.ShtOpt = "-n",
			.Ident  = 'n',
			.HasArg = APOLLO_ARG_NOOPTARG,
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

	struct PruneOpt UserOpt = { 0 };

	for (uintmax_t Parsed = 0; /* ( x _ x ) */; /* ( x _ x) */) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), 0)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unrecognized option '%s'.\n", PRUNE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Invalid option -- '%s'.\n", PRUNE, &OptRes.Option[1]);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: An argument is required for '%s' but none was supplied.\n", PRUNE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: '%s' does not accept any arguments but '%s' was supplied.\n", PRUNE, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Fatal error: API precondition violation detected.\n", PRUNE);
				return TRONDHEIM_EXIT_FAILURE;
		}

		switch (OptRes.Ident) {
			case 'b':
				if (UserOpt.Backup.Opt == NULL || strcmp(UserOpt.Backup.Arg, OptRes.OptArg) == 0) {
					UserOpt.Backup.Opt = OptRes.Option, UserOpt.Backup.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", PRUNE, OptRes.Option, OptRes.OptArg, UserOpt.Backup.Opt, UserOpt.Backup.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'c':
				if (UserOpt.Interactive == NULL) {
					UserOpt.Clobber = OptRes.Option;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s' and '%s' are mutually exclusive options.\n", PRUNE, UserOpt.Interactive, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;

			case 'h':
				UserOpt.Help = 1;
				break;

			case 'i':
				if (UserOpt.Clobber == NULL) {
					UserOpt.Interactive = OptRes.Option;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s' and '%s' are mutually exclusive options.\n", PRUNE, UserOpt.Clobber, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;

			case 'n':
				UserOpt.NoLimit = 1;
				break;

			case 'p':
				UserOpt.Parent = 1;
				break;

			case 't':
				if (UserOpt.Thread.Opt != NULL && strcmp(UserOpt.Thread.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", PRUNE, OptRes.Option, OptRes.OptArg, UserOpt.Thread.Opt, UserOpt.Thread.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = BifrostParseInt(OptRes.OptArg, &Parsed, 1, THREAD_MAX, 10);

				if (Error == 0) {
					UserOpt.Thread.Opt = OptRes.Option, UserOpt.Thread.Arg = OptRes.OptArg, UserOpt.Thread.Val = (size_t)Parsed;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", PRUNE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'V':
				UserOpt.Info = 1;
				break;

			case 'v':
				UserOpt.Verbose = 1;
				break;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Fatal error: Unhandled registered option '%s'.\n", PRUNE, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;
		}
	}

ResumeFunction:
	if (UserOpt.Help == 1) {
		(void)BifrostWrite(PruneHelp, sizeof(PruneHelp) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Info == 1) {
		(void)BifrostWrite(PruneInfo, sizeof(PruneInfo) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	switch (OptRes.PosLen) {
		case 0:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: No INPUT file argument was specified.\n", PRUNE);
			return TRONDHEIM_EXIT_FAILURE;

		case 1:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: No OUTPUT file argument was specified.\n", PRUNE);
			return TRONDHEIM_EXIT_FAILURE;

		case 2:;
			struct BifrostHeap Reap = { 0 };
			return Error = Prune__(Heap, &Reap, OptRes.PosArg[0], OptRes.PosArg[1], UserOpt), BifrostMemFree(Reap.Ptr, Reap.Cap, 1, BIFROST_MEM_ZEROED), Error;

		default:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unexpected argument '%s'.\n", PRUNE, OptRes.PosArg[2]);
			return TRONDHEIM_EXIT_FAILURE;
	}
}
