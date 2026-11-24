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

#if !defined(_POSIX_C_SOURCE)
	#define _POSIX_C_SOURCE (200809L)
#endif

#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

#include "Prune.h"

//+=============================================================================================================+
//| Reverses the order of characters in Ptr.                                                                    |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Ptr:                                                                                                      |
//|   The string to process. Ptr must be passed in as a non-NULL pointer to a modifiable string.                |
//|                                                                                                             |
//| - Len:                                                                                                      |
//|   The length of Ptr. Len must be the exact length of Ptr, excluding the terminating NUL byte.               |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return the processed string.                                                             |
//+=============================================================================================================+
static char *PruneStrnRev__(char *Ptr, size_t Len) {
	char Tmp = '\0';

	for (size_t Cursor = 0; Cursor < Len / 2; Cursor += 1) {
		Tmp = Ptr[Cursor];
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
//| * P1:                                                                                                       |
//|   The string to compare against P2. P1 must be passed in as a non-NULL pointer to a PruneSlice.             |
//|                                                                                                             |
//| * P2:                                                                                                       |
//|   The string to compare against P1. P2 must be passed in as a non-NULL pointer to a PruneSlice.             |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return an int, following memcmp(3) semantics for ordering.                               |
//+=============================================================================================================+
static int PruneQsortHelper__(const void *P1, const void *P2) {
	struct PruneSlice S1 = *(struct PruneSlice *)P1;
	struct PruneSlice S2 = *(struct PruneSlice *)P2;

	int L1 = (S1.Len < 0) ? 0 : (int)S1.Len;
	int L2 = (S2.Len < 0) ? 0 : (int)S2.Len;

	if (L1 == 0 || L2 == 0) {
		return L2 - L1;
	}

	for (int Len = (L1 > L2) ? L2 : L1, Diff = 0; Len > 0; Len -= 1, S1.Ptr += 1, S2.Ptr += 1) {
		Diff = (unsigned char)S1.Ptr[0] - (unsigned char)S2.Ptr[0];

		if (Diff != 0) {
			return Diff;
		}
	}

	return L1 - L2;
}

//+=============================================================================================================+
//| Counts and collects all the valid and invalid domain names read from the input files.                       |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as an array of BifrostHeap structures in       |
//|   which the following are conserved: Heap[0..TRONDHEIM_MAX_HEAP].Cap must be 0 or < PTRDIFF_MAX and         |
//|   Heap[0..TRONDHEIM_MAX_HEAP].Ptr must be freed by the caller.                                              |
//|                                                                                                             |
//| - Valid:                                                                                                    |
//|   The structure to store the valid domain names into. Valid must be passed in as a non-NULL pointer.        |
//|                                                                                                             |
//| - Inval:                                                                                                    |
//|   The structure to store the invalid domain names into. Inval must be passed in as a non-NULL pointer.      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int PruneCollectDomains__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], struct PruneArray *Valid, struct PruneArray *Inval) {
	{
		struct BifrostToken Line = { 0 };
		struct BifrostToken Host = { 0 };

		Inval->Cap = 0;
		Valid->Cap = 0;

		for (size_t Index = 0; BifrostSplit(&Line, Heap[1].Ptr, Heap[1].Len, "\n") == 0; /* ( * .*) */) {
			if (Line.Len != 0 && Line.Ptr[Line.Len - 1] == '\r') {
				Line.Len -= 1;
			}

			if (Line.Len == 0) {
				continue;
			}

			if (Line.Len > PRUNE_MAX_DOMAIN) {
				goto CountInvalidDomain;
			}

			for (Host.Ind = 0; BifrostSplit(&Host, Line.Ptr, Line.Len, ".") == 0; /* ( * .*) */) {
				if (Host.Len == 0 || Host.Len > PRUNE_MAX_LABEL || Host.Ptr[0] == '-' || Host.Ptr[Host.Len - 1] == '-') {
					goto CountInvalidDomain;
				}

				if (Host.Ptr[0] == '*') {
					if (Host.Ind == 2 && Host.Ind < Line.Len) {
						continue;
					}

					goto CountInvalidDomain;
				}

				for (Index = 0; Index < Host.Len; Index += 1) {
					if (Host.Ptr[Index] != '-' && BifrostIsAlnum(Host.Ptr[Index]) == -1) {
						goto CountInvalidDomain;
					}
				}
			}

			Valid->Cap += 1;
			continue;

		CountInvalidDomain:
			Inval->Cap += 1;
		}
	}

	if (Inval->Cap != 0 || Valid->Cap != 0) {
		size_t New = BifrostAlignLen(Inval->Cap, sizeof(Inval->Ptr[0]), __alignof__(Inval->Ptr[0])) + BifrostAlignLen(Valid->Cap, sizeof(Valid->Ptr[0]), __alignof__(Valid->Ptr[0]));

		if (Heap[2].Cap < New) {
			int Error = BifrostAlloc(&Heap[2].Ptr, &Heap[2].Cap, 1, New, BIFROST_MEM_RALLOC);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to allocate memory for domain buffer: %s.\n", PRUNE, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}

		Inval->Ptr = BifrostAlignPtr(Heap[2].Ptr, __alignof__(Inval->Ptr[0]));
		Valid->Ptr = BifrostAlignPtr(&Inval->Ptr[Inval->Cap], __alignof__(Valid->Ptr[0]));
	}

	{
		struct BifrostToken Line = { 0 };
		struct BifrostToken Host = { 0 };

		Inval->Len = 0;
		Valid->Len = 0;

		for (size_t Index = 0, Cursor = 0; BifrostSplit(&Line, Heap[1].Ptr, Heap[1].Len, "\n") == 0; /* ( * .*) */) {
			if (Line.Len != 0 && Line.Ptr[Line.Len - 1] == '\r') {
				Line.Len -= 1;
			}

			if (Line.Len == 0) {
				continue;
			}

			if (Line.Len > PRUNE_MAX_DOMAIN) {
				goto AddInvalidDomain;
			}

			for (Host.Ind = 0; BifrostSplit(&Host, Line.Ptr, Line.Len, ".") == 0; /* ( * .*) */) {
				if (Host.Len == 0 || Host.Len > PRUNE_MAX_LABEL || Host.Ptr[0] == '-' || Host.Ptr[Host.Len - 1] == '-') {
					goto AddInvalidDomain;
				}

				if (Host.Ptr[0] == '*') {
					if (Host.Ind == 2 && Host.Ind < Line.Len) {
						continue;
					}

					goto AddInvalidDomain;
				}

				for (Index = 0; Index < Host.Len; Index += 1) {
					if (Host.Ptr[Index] != '-' && BifrostIsAlnum(Host.Ptr[Index]) == -1) {
						goto AddInvalidDomain;
					}
				}
			}

			for (Cursor = 0; Cursor < Line.Len; Cursor += 1) {
				Line.Ptr[Cursor] = BifrostToLower(Line.Ptr[Cursor]);
			}

			if (Line.Ptr[0] == '*') {
				Valid->Ptr[Valid->Len].Len = (long long int)Line.Len - 1;
				Valid->Ptr[Valid->Len].Ptr = PruneStrnRev__(&Line.Ptr[1], Line.Len - 1);
			}
			else {
				Valid->Ptr[Valid->Len].Len = (long long int)Line.Len + 1;
				Valid->Ptr[Valid->Len].Ptr = PruneStrnRev__(Line.Ptr, Line.Len);
				Line.Ptr[Line.Len] = '.';
			}

			Valid->Len += 1;
			continue;

		AddInvalidDomain:
			Inval->Ptr[Inval->Len].Len = (long long int)Line.Len;
			Inval->Ptr[Inval->Len].Ptr = Line.Ptr;
			Inval->Len += 1;
		}

		if (Valid->Cap != 0) {
			qsort(Valid->Ptr, Valid->Cap, sizeof(Valid->Ptr[0]), PruneQsortHelper__);
		}
	}

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Efficiently removes redundant wildcard (sub)domain names.                                                   |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Valid:                                                                                                    |
//|   The structure containing the valid domain names. Valid must be passed in as a non-NULL pointer.           |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function has no return value. Valid is modified directly.                                              |
//+=============================================================================================================+
static inline void PruneRemoveDuplicates__(struct PruneArray *Valid) {
	struct PruneSlice Outer = { 0 };
	struct PruneSlice Inner = { 0 };

	for (size_t OuterIndex = 0, InnerIndex = 0, Max = Valid->Len; OuterIndex < Max; /* ( * .*) */) {
		Outer = Valid->Ptr[OuterIndex];

		for (InnerIndex = OuterIndex + 1; InnerIndex < Max; InnerIndex += 1) {
			Inner = Valid->Ptr[InnerIndex];

			if (Outer.Len > Inner.Len || Outer.Ptr[Outer.Len - 1] != Inner.Ptr[Outer.Len - 1] || Outer.Ptr[Outer.Len - 2] != Inner.Ptr[Outer.Len - 2] || memcmp(Outer.Ptr, Inner.Ptr, (size_t)Outer.Len - 2) != 0) {
				break;
			}

			Valid->Ptr[InnerIndex].Len = -Inner.Len;
			Valid->Len -= 1;
		}

		OuterIndex = InnerIndex;
	}

	if (Valid->Cap != Valid->Len) {
		qsort(Valid->Ptr, Valid->Cap, sizeof(Valid->Ptr[0]), PruneQsortHelper__);
	}
}

//+=============================================================================================================+
//| Closes all opened file descriptors and returns the provided error code.                                     |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - DirFd:                                                                                                    |
//|   The file descriptor to close. DirFd must either contain AT_FDCWD or a valid open file descriptor.         |
//|                                                                                                             |
//| - Error:                                                                                                    |
//|   The error code to return from this function.                                                              |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return whatever value was provided for Error.                                            |
//+=============================================================================================================+
static int PruneCloseFile__(int DirFd, int Error) {
	if (DirFd != AT_FDCWD) {
		(void)close(DirFd);
	}

	return Error;
}

//+=============================================================================================================+
//| Removes redundant wildcard (sub)domain names from the specified files.                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as an array of BifrostHeap structures in       |
//|   which the following are conserved: Heap[0..TRONDHEIM_MAX_HEAP].Cap must be 0 or < PTRDIFF_MAX and         |
//|   Heap[0..TRONDHEIM_MAX_HEAP].Ptr must be freed by the caller.                                              |
//|                                                                                                             |
//| - Ptr:                                                                                                      |
//|   The array containing the files to process. Ptr must be passed in as a non-NULL pointer, to an array       |
//|   of NUL terminated strings.                                                                                |
//|                                                                                                             |
//| - Len:                                                                                                      |
//|   The total number of objects stored in Ptr.                                                                |
//|                                                                                                             |
//| - UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Prune__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], char *Ptr[], size_t Len, struct PruneOpt UserOpt) {
	int Error = BifrostCreateDir(&Heap[0], Ptr[Len - 1], S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH, (UserOpt.Parent == 1) ? BIFROST_PATH_CREATEALL : 0);

	if (Error < 0 && Error != -EEXIST) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to create target directory `%s': %s.\n", PRUNE, Ptr[Len - 1], strerror(-Error));
		return PruneCloseFile__(AT_FDCWD, TRONDHEIM_EXIT_FAILURE);
	}

	int DirFd = BifrostOpen(&Heap[0], Ptr[Len - 1], O_RDONLY | O_DIRECTORY | O_NONBLOCK, 0);

	if (DirFd < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to open target directory `%s': %s.\n", PRUNE, Ptr[Len - 1], strerror(-DirFd));
		return PruneCloseFile__(AT_FDCWD, TRONDHEIM_EXIT_FAILURE);
	}

	int InpFd = 0;
	Heap[1].Len = 0;

	for (size_t Index = 0, Max = Len - 1; Index < Max; Index += 1) {
		InpFd = BifrostOpen(&Heap[0], Ptr[Index], O_RDONLY, 0);

		if (InpFd < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to open `%s': %s.\n", PRUNE, Ptr[Index], strerror(-InpFd));
			return PruneCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
		}

		Error = BifrostRead(&Heap[1], (UserOpt.NoLimit == 1) ? 0 : PRUNE_MAX_READ, InpFd, BIFROST_IO_SIZEHINT);
		(void)close(InpFd);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to read from `%s': %s.\n", PRUNE, Ptr[Index], strerror(-Error));
			return PruneCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
		}

		if (UserOpt.Verbose == 1 && UserOpt.NoLimit == 0 && Heap[1].Len == PRUNE_MAX_READ) {
			(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Read limit `%zu' triggered for `%s'. Re-run with `%s --no-limit' to bypass.\n", PRUNE, PRUNE_MAX_READ, Ptr[Index], PRUNE);
		}
	}

	struct PruneArray Valid = { 0 };
	struct PruneArray Inval = { 0 };

	Error = PruneCollectDomains__(Heap, &Valid, &Inval);

	if (Error != TRONDHEIM_EXIT_SUCCESS) {
		return PruneCloseFile__(DirFd, Error);
	}

	if (Valid.Cap != 0) {
		PruneRemoveDuplicates__(&Valid);
	}

	{
		size_t New = 1;

		for (size_t Index = 0; Index < Valid.Len; Index += 1) {
			(void)PruneStrnRev__(Valid.Ptr[Index].Ptr, (size_t)Valid.Ptr[Index].Len);
			New += (size_t)(Valid.Ptr[Index].Len + 2);
		}

		for (size_t Index = Valid.Len; Index < Valid.Cap; Index += 1) {
			Valid.Ptr[Index].Len = -Valid.Ptr[Index].Len;
			(void)PruneStrnRev__(Valid.Ptr[Index].Ptr, (size_t)Valid.Ptr[Index].Len);
			New += (size_t)(Valid.Ptr[Index].Len + 2);
		}

		for (size_t Index = 0; Index < Inval.Len; Index += 1) {
			New += (size_t)(Inval.Ptr[Index].Len + 1);
		}

		if (Heap[0].Cap < New) {
			Error = BifrostAlloc(&Heap[0].Ptr, &Heap[0].Cap, 1, New, BIFROST_MEM_RALLOC);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to allocate memory for write buffer: %s.\n", PRUNE, strerror(-Error));
				return PruneCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
			}
		}
	}

	{
		int OutFd = BifrostOpenat(&Heap[0], DirFd, PRUNE_FILE_OUTPUT, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

		if (OutFd < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to open `%s' in `%s': %s.\n", PRUNE, PRUNE_FILE_OUTPUT, Ptr[Len - 1], strerror(-OutFd));
			return PruneCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
		}

		qsort(Valid.Ptr, Valid.Len, sizeof(Valid.Ptr[0]), PruneQsortHelper__);
		Heap[0].Len = 0;

		for (size_t Index = 0, OLen = 0; Index < Valid.Len; Index += 1) {
			Heap[0].Ptr[Heap[0].Len] = '*';
			Heap[0].Len += 1;

			OLen = (size_t)Valid.Ptr[Index].Len;
			(void)memcpy(&Heap[0].Ptr[Heap[0].Len], Valid.Ptr[Index].Ptr, OLen);

			Heap[0].Len += OLen;
			Heap[0].Ptr[Heap[0].Len] = '\n';

			Heap[0].Len += 1;
		}

		Error = BifrostWrite(Heap[0].Ptr, Heap[0].Len, OutFd, 0);
		(void)close(OutFd);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to write into `%s' in `%s': %s.\n", PRUNE, PRUNE_FILE_OUTPUT, Ptr[Len - 1], strerror(-Error));
			return PruneCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
		}
	}

	{
		int RemFd = BifrostOpenat(&Heap[0], DirFd, PRUNE_FILE_REMOVED, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

		if (RemFd < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to open `%s' in `%s': %s.\n", PRUNE, PRUNE_FILE_REMOVED, Ptr[Len - 1], strerror(-RemFd));
			return PruneCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
		}

		qsort(&Valid.Ptr[Valid.Len], Valid.Cap - Valid.Len, sizeof(Valid.Ptr[0]), PruneQsortHelper__);
		Heap[0].Len = 0;

		for (size_t Index = Valid.Len, RLen = 0; Index < Valid.Cap; Index += 1) {
			Heap[0].Ptr[Heap[0].Len] = '*';
			Heap[0].Len += 1;

			RLen = (size_t)Valid.Ptr[Index].Len;
			(void)memcpy(&Heap[0].Ptr[Heap[0].Len], Valid.Ptr[Index].Ptr, RLen);

			Heap[0].Len += RLen;
			Heap[0].Ptr[Heap[0].Len] = '\n';

			Heap[0].Len += 1;
		}

		Error = BifrostWrite(Heap[0].Ptr, Heap[0].Len, RemFd, 0);
		(void)close(RemFd);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to write into `%s' in `%s': %s.\n", PRUNE, PRUNE_FILE_REMOVED, Ptr[Len - 1], strerror(-Error));
			return PruneCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
		}
	}

	{
		int InvFd = BifrostOpenat(&Heap[0], DirFd, PRUNE_FILE_INVALID, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

		if (InvFd < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to open `%s' in `%s': %s.\n", PRUNE, PRUNE_FILE_INVALID, Ptr[Len - 1], strerror(-InvFd));
			return PruneCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
		}

		Heap[0].Len = 0;

		for (size_t Index = 0, ILen = 0; Index < Inval.Len; Index += 1) {
			ILen = (size_t)Inval.Ptr[Index].Len;
			(void)memcpy(&Heap[0].Ptr[Heap[0].Len], Inval.Ptr[Index].Ptr, ILen);

			Heap[0].Len += ILen;
			Heap[0].Ptr[Heap[0].Len] = '\n';

			Heap[0].Len += 1;
		}

		Error = BifrostWrite(Heap[0].Ptr, Heap[0].Len, InvFd, 0);
		(void)close(InvFd);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to write into `%s' in `%s': %s.\n", PRUNE, PRUNE_FILE_INVALID, Ptr[Len - 1], strerror(-Error));
			return PruneCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
		}
	}

	if (UserOpt.Verbose == 1) {
		(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Input: `%zu', Invalid: `%zu', Removed: `%zu', Output: `%zu'.\n", PRUNE, Valid.Cap + Inval.Cap, Inval.Len, Valid.Cap - Valid.Len, Valid.Len);
	}

	return PruneCloseFile__(DirFd, TRONDHEIM_EXIT_SUCCESS);
}

//+=============================================================================================================+
//| Main function / entry point for Prune.                                                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as an array of BifrostHeap structures in       |
//|   which the following are conserved: Heap[0..TRONDHEIM_MAX_HEAP].Cap must be 0 or < PTRDIFF_MAX and         |
//|   Heap[0..TRONDHEIM_MAX_HEAP].Ptr must be freed by the caller.                                              |
//|                                                                                                             |
//| - Argv:                                                                                                     |
//|   The array containing the command line arguments to parse. Argv must be passed in as a non-NULL pointer    |
//|   to a NULL terminated array of modifiable, NUL terminated strings.                                         |
//|                                                                                                             |
//| - Argc:                                                                                                     |
//|   The total number of objects stored in Argv.                                                               |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
int PruneMain(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[]) {
	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "--help",
			.ShtOpt = "-h",
			.Ident  = 'h',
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
	struct PruneOpt UserOpt = { 0 };

	while (1) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), 0)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s'.\n", PRUNE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				if (strcmp(OptRes.Option, Argv[OptRes.OptInd__]) == 0) {
					(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s'.\n", PRUNE, OptRes.Option);
				}
				else {
					(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s' in `%s'.\n", PRUNE, OptRes.Option, Argv[OptRes.OptInd__]);
				}

				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No argument was specified with `%s'.\n", PRUNE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s' was specified with an unexpected argument `%s'.\n", PRUNE, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: API violation detected. Please file a bug report at `%s'.\n", PRUNE, TRONDHEIM_CONTACT);
				return TRONDHEIM_EXIT_FAILURE;
		}

		switch (OptRes.Ident) {
			case 'h':
				UserOpt.Help = 1;
				break;

			case 'n':
				UserOpt.NoLimit = 1;
				break;

			case 'p':
				UserOpt.Parent = 1;
				break;

			case 'V':
				UserOpt.Info = 1;
				break;

			case 'v':
				UserOpt.Verbose = 1;
				break;

			default:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unhandled option `%s'. Please file a bug report at `%s'.\n", PRUNE, OptRes.Option, TRONDHEIM_CONTACT);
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

	if (OptRes.PosLen == 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No INPUT argument was specified.\n", PRUNE);
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (OptRes.PosLen == 1) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No OUTPUT argument was specified.\n", PRUNE);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return Prune__(Heap, OptRes.PosArg, OptRes.PosLen, UserOpt);
}
