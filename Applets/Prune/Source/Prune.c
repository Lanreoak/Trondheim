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

#include "Prune.h"

//+=============================================================================================================+
//| Limits.                                                                                                     |
//+=============================================================================================================+
#if 1
	//+=====================================================================================================+
	//| Hostname limit. See RFC 2181, section 11.                                                           |
	//+=====================================================================================================+
	#define PRUNE_MAX_DOMAIN (255)

	//+=====================================================================================================+
	//| Label limit. See RFC 2181, section 11.                                                              |
	//+=====================================================================================================+
	#define PRUNE_MAX_LABEL (63)

	//+=====================================================================================================+
	//| Read limit.                                                                                         |
	//+=====================================================================================================+
	#define PRUNE_MAX_READ (128 * 1024 * 1024UL)
#endif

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
		Tmp = Ptr[Cursor], Ptr[Cursor] = Ptr[Len - 1 - Cursor], Ptr[Len - 1 - Cursor] = Tmp;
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

	if (S1.Len < 0 || S2.Len < 0) {
		return (int)(((S2.Len < 0) ? 0 : S2.Len) - ((S1.Len < 0) ? 0 : S1.Len));
	}

	for (long long int Len = (S1.Len > S2.Len) ? S2.Len : S1.Len, Diff = 0; Len > 0; Len -= 1, S1.Ptr += 1, S2.Ptr += 1) {
		Diff = (unsigned char)S1.Ptr[0] - (unsigned char)S2.Ptr[0];

		if (Diff != 0) {
			return (int)Diff;
		}
	}

	return (int)(S1.Len - S2.Len);
}

//+=============================================================================================================+
//| Counts the number of domain names in Stack[1].Ptr.                                                          |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stack:                                                                                                    |
//|   The memory containing the data read from the input file. Stack must be passed in as a non-NULL array      |
//|   of BifrostHeap structures and Stack[1].Ptr must contain the data read from the input file.                |
//|                                                                                                             |
//| - Valid:                                                                                                    |
//|   The structure to store the number of valid domain names into. Valid must be passed in as a non-NULL       |
//|   pointer.                                                                                                  |
//|                                                                                                             |
//| - Inval:                                                                                                    |
//|   The structure to store the number of invalid domain names into. Inval must be passed in as a non-NULL     |
//|   pointer.                                                                                                  |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function has no return value. Valid and Inval are modified directly.                                   |
//+=============================================================================================================+
static void PruneCountDomains__(struct BifrostHeap Stack[], struct PruneArray *Valid, struct PruneArray *Inval) {
	struct BifrostToken Line = { 0 };
	struct BifrostToken Host = { 0 };

	for (size_t Index = Valid->Cap = Inval->Cap = 0; BifrostSplit(&Line, Stack[1].Ptr, Stack[1].Len, "\n") == 0; /* ( * .*) */) {
		if (Line.Len != 0 && Line.Ptr[Line.Len - 1] == '\r') {
			Line.Len -= 1;
		}

		if (Line.Len == 0) {
			continue;
		}

		if (Line.Len > PRUNE_MAX_DOMAIN) {
			goto ResumeParsing;
		}

		for (Host.Ind = 0; BifrostSplit(&Host, Line.Ptr, Line.Len, ".") == 0; /* ( * .*) */) {
			if (Host.Len == 0 || Host.Len > PRUNE_MAX_LABEL || Host.Ptr[0] == '-' || Host.Ptr[Host.Len - 1] == '-') {
				goto ResumeParsing;
			}

			if (Host.Ptr[0] == '*') {
				if (Host.Ind == 2 && Host.Ind < Line.Len) {
					continue;
				}

				goto ResumeParsing;
			}

			for (Index = 0; Index < Host.Len; Index += 1) {
				if (Host.Ptr[Index] != '-' && BifrostIsAlnum(Host.Ptr[Index]) == -1) {
					goto ResumeParsing;
				}
			}
		}

		Valid->Cap += 1; continue;

	ResumeParsing:
		Inval->Cap += 1;
	}
}

//+=============================================================================================================+
//| Collects all the valid and invalid domain names in Stack[1].Ptr.                                            |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stack:                                                                                                    |
//|   The memory containing the data read from the input file. Stack must be passed in as a non-NULL array      |
//|   of BifrostHeap structures and Stack[1].Ptr must contain the data read from the input file.                |
//|                                                                                                             |
//| - Valid:                                                                                                    |
//|   The structure to store the valid domain names into. Valid must be passed in as a non-NULL pointer to      |
//|   memory allocated using the result of PruneCountDomains__().                                               |
//|                                                                                                             |
//| - Inval:                                                                                                    |
//|   The structure to store the invalid domain names into. Inval must be passed in as a non-NULL pointer       |
//|   to memory allocated using the result of PruneCountDomains__().                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function has no return value. Valid and Inval are modified directly.                                   |
//+=============================================================================================================+
static void PruneCollectDomains__(struct BifrostHeap Stack[], struct PruneArray *Valid, struct PruneArray *Inval) {
	struct BifrostToken Line = { 0 };
	struct BifrostToken Host = { 0 };

	for (size_t Index = Valid->Len = Inval->Len = 0, Cursor = 0; BifrostSplit(&Line, Stack[1].Ptr, Stack[1].Len, "\n") == 0; /* ( * .*) */) {
		if (Line.Len != 0 && Line.Ptr[Line.Len - 1] == '\r') {
			Line.Len -= 1;
		}

		if (Line.Len == 0) {
			continue;
		}

		if (Line.Len > PRUNE_MAX_DOMAIN) {
			goto ResumeParsing;
		}

		for (Host.Ind = 0; BifrostSplit(&Host, Line.Ptr, Line.Len, ".") == 0; /* ( * .*) */) {
			if (Host.Len == 0 || Host.Len > PRUNE_MAX_LABEL || Host.Ptr[0] == '-' || Host.Ptr[Host.Len - 1] == '-') {
				goto ResumeParsing;
			}

			if (Host.Ptr[0] == '*') {
				if (Host.Ind == 2 && Host.Ind < Line.Len) {
					continue;
				}

				goto ResumeParsing;
			}

			for (Index = 0; Index < Host.Len; Index += 1) {
				if (Host.Ptr[Index] != '-' && BifrostIsAlnum(Host.Ptr[Index]) == -1) {
					goto ResumeParsing;
				}
			}
		}

		for (Cursor = 0; Cursor < Line.Len; Cursor += 1) {
			Line.Ptr[Cursor] = BifrostToLower(Line.Ptr[Cursor]);
		}

		if (Line.Ptr[0] == '*') {
			Valid->Ptr[Valid->Len].Len = (long long int)Line.Len - 1, Valid->Ptr[Valid->Len].Ptr = PruneStrnRev__(Line.Ptr + 1, Line.Len - 1);
		}
		else {
			Valid->Ptr[Valid->Len].Len = (long long int)Line.Len + 1, Valid->Ptr[Valid->Len].Ptr = PruneStrnRev__(Line.Ptr, Line.Len), Line.Ptr[Line.Len] = '.';
		}

		Valid->Len += 1; continue;

	ResumeParsing:
		Inval->Ptr[Inval->Len].Len = (long long int)Line.Len, Inval->Ptr[Inval->Len].Ptr = Line.Ptr, Inval->Len += 1;
	}

	qsort(Valid->Ptr, Valid->Len, sizeof(Valid->Ptr[0]), PruneQsortHelper__);
}

//+=============================================================================================================+
//| Efficiently removes redundant wildcard (sub)domain names from Valid.                                        |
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
		for (Outer = Valid->Ptr[OuterIndex], InnerIndex = OuterIndex + 1; InnerIndex < Max; InnerIndex += 1) {
			Inner = Valid->Ptr[InnerIndex];

			if (Outer.Len > Inner.Len || Outer.Ptr[Outer.Len - 1] != Inner.Ptr[Outer.Len - 1] || Outer.Ptr[Outer.Len - 2] != Inner.Ptr[Outer.Len - 2] || memcmp(Outer.Ptr, Inner.Ptr, (size_t)Outer.Len - 2) != 0) {
				break;
			}

			Valid->Ptr[InnerIndex].Len = -Inner.Len, Valid->Len -= 1;
		}

		OuterIndex = InnerIndex;
	}

	(Valid->Cap > Valid->Len) ? qsort(Valid->Ptr, Valid->Cap, sizeof(Valid->Ptr[0]), PruneQsortHelper__): (void)0;
}

//+=============================================================================================================+
//| Writes all the domains names into the specified output directory.                                           |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stack:                                                                                                    |
//|   The memory to use in this function. Stack must be passed in as an array of BifrostHeap structures in      |
//|   which the following are conserved: Stack[..] must be non-NULL, Stack[..].Cap must be 0 or < PTRDIFF_MAX   |
//|   and Stack[..].Ptr must be freed by the caller.                                                            |
//|                                                                                                             |
//| - DirFd:                                                                                                    |
//|   The file descriptor of the output directory. DirFd must refer to a valid file descriptor opened with      |
//|   the relevant open flags. DirFd must be closed by the caller.                                              |
//|                                                                                                             |
//| - OutPath:                                                                                                  |
//|   The output directory. OutPath must be passed in as a non-NULL pointer to a NUL terminated string.         |
//|                                                                                                             |
//| - Valid:                                                                                                    |
//|   The structure containing the valid domain names. Valid must be passed in as a non-NULL pointer to an      |
//|   allocated PruneArray structure.                                                                           |
//|                                                                                                             |
//| - Inval:                                                                                                    |
//|   The structure containing the invalid domain names. Inval must be passed in as a non-NULL pointer to       |
//|   an allocated PruneArray structure.                                                                        |
//|                                                                                                             |
//| - UserOpt:                                                                                                  |
//|   The structure containing user specified options.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int PrunePostProcess__(struct BifrostHeap Stack[], int DirFd, const char *OutPath, struct PruneArray Valid, struct PruneArray Inval, struct PruneOpt UserOpt) {
	int Error = 0;

	{
		size_t New = 1; size_t Index = 0; size_t Len = 0;

		for (Stack[0].Len = 0; Index < Valid.Len; Index += 1) {
			(void)PruneStrnRev__(Valid.Ptr[Index].Ptr, Len = (size_t)Valid.Ptr[Index].Len), New += (Len + 2);
		}

		if (New > Stack[0].Cap) {
			Error = BifrostMemAlloc((void **)&Stack[0].Ptr, &Stack[0].Cap, 1, New, BIFROST_MEM_RALLOC);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to reallocate memory: %s.\n", PRUNE, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}

		int OutFd = BifrostOpenat(&Stack[0], DirFd, PRUNE_FILE_OUTPUT, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH, 0);

		if (OutFd < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to open '%s' in '%s': %s.\n", PRUNE, PRUNE_FILE_OUTPUT, OutPath, strerror(-OutFd));
			return TRONDHEIM_EXIT_FAILURE;
		}

		qsort(Valid.Ptr, Valid.Len, sizeof(Valid.Ptr[0]), PruneQsortHelper__);

		for (Index = Stack[0].Len = 0; Index < Valid.Len; Index += 1) {
			Stack[0].Ptr[Stack[0].Len] = '*', memcpy(&Stack[0].Ptr[Stack[0].Len += 1], Valid.Ptr[Index].Ptr, Len = (size_t)Valid.Ptr[Index].Len), Stack[0].Ptr[Stack[0].Len += Len] = '\n', Stack[0].Len += 1;
		}

		Error = BifrostWrite(Stack[0].Ptr, Stack[0].Len, OutFd, 0), close(OutFd);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to write into '%s' in '%s': %s.\n", PRUNE, PRUNE_FILE_OUTPUT, OutPath, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	{
		size_t New = 1; size_t Index = Valid.Len; size_t Len = 0;

		for (Stack[0].Len = 0; Index < Valid.Cap; Index += 1) {
			(void)PruneStrnRev__(Valid.Ptr[Index].Ptr, Len = (size_t)(Valid.Ptr[Index].Len = -Valid.Ptr[Index].Len)), New += (Len + 2);
		}

		if (New > Stack[0].Cap) {
			Error = BifrostMemAlloc((void **)&Stack[0].Ptr, &Stack[0].Cap, 1, New, BIFROST_MEM_RALLOC);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to reallocate memory: %s.\n", PRUNE, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}

		int RemFd = BifrostOpenat(&Stack[0], DirFd, PRUNE_FILE_REMOVED, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH, 0);

		if (RemFd < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to open '%s' in '%s': %s.\n", PRUNE, PRUNE_FILE_REMOVED, OutPath, strerror(-RemFd));
			return TRONDHEIM_EXIT_FAILURE;
		}

		qsort(&Valid.Ptr[Valid.Len], Valid.Cap - Valid.Len, sizeof(Valid.Ptr[0]), PruneQsortHelper__);

		for (Index = Valid.Len, Stack[0].Len = 0; Index < Valid.Cap; Index += 1) {
			Stack[0].Ptr[Stack[0].Len] = '*', memcpy(&Stack[0].Ptr[Stack[0].Len += 1], Valid.Ptr[Index].Ptr, Len = (size_t)Valid.Ptr[Index].Len), Stack[0].Ptr[Stack[0].Len += Len] = '\n', Stack[0].Len += 1;
		}

		Error = BifrostWrite(Stack[0].Ptr, Stack[0].Len, RemFd, 0), close(RemFd);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to write into '%s' in '%s': %s.\n", PRUNE, PRUNE_FILE_REMOVED, OutPath, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	{
		size_t Len = 1; size_t Index = 0;

		for (Stack[0].Len = 0; Index < Inval.Len; Index += 1) {
			Len += (size_t)(Inval.Ptr[Index].Len + 1);
		}

		if (Len > Stack[0].Cap) {
			Error = BifrostMemAlloc((void **)&Stack[0].Ptr, &Stack[0].Cap, 1, Len, BIFROST_MEM_RALLOC);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to reallocate memory: %s.\n", PRUNE, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}

		int InvFd = BifrostOpenat(&Stack[0], DirFd, PRUNE_FILE_INVALID, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH, 0);

		if (InvFd < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to open '%s' in '%s': %s.\n", PRUNE, PRUNE_FILE_INVALID, OutPath, strerror(-InvFd));
			return TRONDHEIM_EXIT_FAILURE;
		}

		for (Index = Stack[0].Len = 0; Index < Inval.Len; Index += 1) {
			memcpy(&Stack[0].Ptr[Stack[0].Len], Inval.Ptr[Index].Ptr, Len = (size_t)Inval.Ptr[Index].Len), Stack[0].Ptr[Stack[0].Len += Len] = '\n', Stack[0].Len += 1;
		}

		Error = BifrostWrite(Stack[0].Ptr, Stack[0].Len, InvFd, 0), close(InvFd);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to write into '%s' in '%s': %s.\n", PRUNE, PRUNE_FILE_INVALID, OutPath, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	if (UserOpt.Verbose == 1) {
		(void)BifrostHeapWrite(&Stack[0], STDOUT_FILENO, 0, "%s: Input: '%zu', Invalid: '%zu', Removed: '%zu', Output: '%zu'.\n", PRUNE, Valid.Cap + Inval.Cap, Inval.Len, Valid.Cap - Valid.Len, Valid.Len);
	}

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Removes redundant wildcard (sub)domain names from Source.                                                   |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stack:                                                                                                    |
//|   The memory to use in this function. Stack must be passed in as an array of BifrostHeap structures in      |
//|   which the following are conserved: Stack[..] must be non-NULL, Stack[..].Cap must be 0 or < PTRDIFF_MAX   |
//|   and Stack[..].Ptr must be freed by the caller.                                                            |
//|                                                                                                             |
//| - DirFd:                                                                                                    |
//|   The file descriptor of the output directory. DirFd must refer to a valid file descriptor opened with      |
//|   the relevant open flags. DirFd must be closed by the caller.                                              |
//|                                                                                                             |
//| - InpPath:                                                                                                  |
//|   The filepath of the input file. InpPath must be passed in as a non-NULL pointer to a NUL terminated       |
//|   string.                                                                                                   |
//|                                                                                                             |
//| - OutPath:                                                                                                  |
//|   The output directory. OutPath must be passed in as a non-NULL pointer to a NUL terminated string.         |
//|                                                                                                             |
//| - UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Prune__(struct BifrostHeap Stack[], int DirFd, const char *InpPath, const char *OutPath, struct PruneOpt UserOpt) {
	int InpFd = BifrostOpen(&Stack[0], InpPath, O_RDONLY, 0, 0);

	if (InpFd < 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to open '%s': %s.\n", PRUNE, InpPath, strerror(-InpFd));
		return TRONDHEIM_EXIT_FAILURE;
	}

	int Error = BifrostRead((Stack[1].Len = 0, &Stack[1]), (UserOpt.NoLimit == 1) ? 0 : PRUNE_MAX_READ, InpFd, BIFROST_IO_SIZEHINT);
	(void)close(InpFd);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to read from '%s': %s.\n", PRUNE, InpPath, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Verbose == 1 && UserOpt.NoLimit == 0 && Stack[1].Len == PRUNE_MAX_READ) {
		(void)BifrostHeapWrite(&Stack[0], STDOUT_FILENO, 0, "%s: Limited read bytes to '%zu'. Re-run with '--no-limit' to bypass.\n", PRUNE, PRUNE_MAX_READ);
	}

	struct PruneArray Valid = { 0 };
	struct PruneArray Inval = { 0 };

	PruneCountDomains__(Stack, &Valid, &Inval);

	size_t New = Stack[1].Len + 1 + BifrostAlignLen(Valid.Cap, sizeof(Valid.Ptr[0]), __alignof__(Valid.Ptr[0])) + BifrostAlignLen(Inval.Cap, sizeof(Inval.Ptr[0]), __alignof__(Inval.Ptr[0]));

	if (New > Stack[1].Cap) {
		Error = BifrostMemAlloc((void **)&Stack[1].Ptr, &Stack[1].Cap, 1, New, BIFROST_MEM_RALLOC);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to reallocate memory: %s.\n", PRUNE, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	Valid.Ptr = BifrostAlignPtr(&Stack[1].Ptr[Stack[1].Len + 1], __alignof__(Valid.Ptr[0])), Inval.Ptr = BifrostAlignPtr(&Valid.Ptr[Valid.Cap], __alignof__(Inval.Ptr[0])), PruneCollectDomains__(Stack, &Valid, &Inval);

	if (Valid.Len != 0) {
		PruneRemoveDuplicates__(&Valid);
	}

	return PrunePostProcess__(Stack, DirFd, OutPath, Valid, Inval, UserOpt);
}

//+=============================================================================================================+
//| Main function / entry point for Prune.                                                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stack:                                                                                                    |
//|   The memory to use in this function. Stack must be passed in as an array of BifrostHeap structures in      |
//|   which the following are conserved: Stack[..] must be non-NULL, Stack[..].Cap must be 0 or < PTRDIFF_MAX   |
//|   and Stack[..].Ptr must be freed by the caller.                                                            |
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
int PruneMain(struct BifrostHeap Stack[], int Argc, char *Argv[]) {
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

	struct ApolloOptRes OptRes = { 0 }; struct PruneOpt UserOpt = { 0 };

	while (1) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), 0)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Unrecognized option '%s'.\n", PRUNE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Invalid option -- '%s'.\n", PRUNE, &OptRes.Option[1]);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: An argument is required for '%s' but none was supplied.\n", PRUNE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: '%s' does not accept any arguments but '%s' was supplied.\n", PRUNE, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Fatal error: API precondition violation detected.\n", PRUNE);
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
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Fatal error: Unhandled registered option '%s'.\n", PRUNE, OptRes.Option);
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
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: No INPUT argument was specified.\n", PRUNE);
			return TRONDHEIM_EXIT_FAILURE;

		case 1:
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: No OUTPUT argument was specified.\n", PRUNE);
			return TRONDHEIM_EXIT_FAILURE;

		case 2:;
			int Error = BifrostCreateDir(&Stack[0], OptRes.PosArg[1], S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH, (UserOpt.Parent == 1) ? BIFROST_PATH_CREATEALL : 0);

			if (Error < 0 && Error != -EEXIST) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to create target directory '%s': %s.\n", PRUNE, OptRes.PosArg[1], strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;
			}

			int DirFd = BifrostOpen(&Stack[0], OptRes.PosArg[1], O_RDONLY | O_DIRECTORY | O_NONBLOCK, 0, 0);

			if (DirFd < 0) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to open target directory '%s': %s.\n", PRUNE, OptRes.PosArg[1], strerror(-DirFd));
				return TRONDHEIM_EXIT_FAILURE;
			}

			return Error = Prune__(Stack, DirFd, OptRes.PosArg[0], OptRes.PosArg[1], UserOpt), close(DirFd), Error;

		default:
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Unexpected argument '%s'.\n", PRUNE, OptRes.PosArg[2]);
			return TRONDHEIM_EXIT_FAILURE;
	}
}
