//+=============================================================================================================+
//| Copyright (C) 2024-2026 Kolade Ayomide                                                                      |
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

#if !defined (_POSIX_C_SOURCE)
	#define _POSIX_C_SOURCE (200809L)
#endif

#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>

#include "Delete.h"

//+=============================================================================================================+
//| Interactively deletes the specified files.                                                                  |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as an array of BifrostHeap structures in       |
//|   which the following are conserved: Heap[0..TRONDHEIM_MAX_HEAP].Cap must be 0 or < PTRDIFF_MAX and         |
//|   Heap[0..TRONDHEIM_MAX_HEAP].Ptr must be freed by the caller.                                              |
//|                                                                                                             |
//| - Ptr:                                                                                                      |
//|   The array containing the files to delete. Ptr must be passed in as a non-NULL pointer, to an array        |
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
//| This function will return whatever value was provided for Error.                                            |
//+=============================================================================================================+
static int Delete__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], char *Ptr[], size_t Len, struct DeleteOpt UserOpt) {
	int ExitCode = TRONDHEIM_EXIT_SUCCESS;
	const char *Type = NULL;

	int Error = 0;
	int DirFd = 0;

	struct stat Stat = { 0 };

	for (size_t Index = 0; Index < Len; Index += 1) {
		Error = BifrostDirname(&Heap[1], Ptr[Index]);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to extract dirname from filepath `%s': %s.\n", DELETE, Ptr[Index], strerror(-Error));
			ExitCode = TRONDHEIM_EXIT_FAILURE;
			continue;
		}

		DirFd = BifrostOpen(&Heap[0], Heap[1].Ptr, O_RDONLY | O_DIRECTORY | O_NONBLOCK, 0);

		if (DirFd < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to open target directory `%s': %s.\n", DELETE, Heap[1].Ptr, strerror(-DirFd));
			ExitCode = TRONDHEIM_EXIT_FAILURE;
			continue;
		}

		Error = BifrostBasename(&Heap[1], Ptr[Index]);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to extract basename from filepath `%s': %s.\n", DELETE, Ptr[Index], strerror(-Error));
			ExitCode = BifrostClose(TRONDHEIM_EXIT_FAILURE, 1, DirFd);
			continue;
		}

		if (strcmp(".", Heap[1].Ptr) == 0 || strcmp("." BIFROST_PATHSEP, Heap[1].Ptr) == 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Cannot delete the current directory `%s': %s.\n", DELETE, Ptr[Index], strerror(EPERM));
			ExitCode = BifrostClose(TRONDHEIM_EXIT_FAILURE, 1, DirFd);
			continue;
		}

		if (strcmp("..", Heap[1].Ptr) == 0 || strcmp(".." BIFROST_PATHSEP, Heap[1].Ptr) == 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Cannot delete the parent directory `%s': %s.\n", DELETE, Ptr[Index], strerror(EPERM));
			ExitCode = BifrostClose(TRONDHEIM_EXIT_FAILURE, 1, DirFd);
			continue;
		}

		if (strcmp(BIFROST_PATHSEP, Heap[1].Ptr) == 0 || strcmp(BIFROST_PATHSEP BIFROST_PATHSEP, Heap[1].Ptr) == 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Cannot delete the root directory `%s': %s.\n", DELETE, Ptr[Index], strerror(EPERM));
			ExitCode = BifrostClose(TRONDHEIM_EXIT_FAILURE, 1, DirFd);
			continue;
		}

		if (fstatat(DirFd, Heap[1].Ptr, &Stat, AT_SYMLINK_NOFOLLOW) < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to stat `%s': %s.\n", DELETE, Ptr[Index], strerror(errno));
			ExitCode = BifrostClose(TRONDHEIM_EXIT_FAILURE, 1, DirFd);
			continue;
		}

		Type = BifrostFtype((int)Stat.st_mode);

		if (UserOpt.Clobber == 0) {
			Error = BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Are you sure you want to delete %s `%s'? [Y/n] ", DELETE, Type, Ptr[Index]);

			if (Error == 0) {
				Heap[0].Len = 0;
				Error = BifrostRead(&Heap[0], 0, STDIN_FILENO, BIFROST_IO_READLINE);
			}

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to enable interactive prompt: %s.\n", DELETE, strerror(-Error));
				ExitCode = BifrostClose(TRONDHEIM_EXIT_FAILURE, 1, DirFd);
				continue;
			}

			if (Heap[0].Len != 2 || BifrostToLower(Heap[0].Ptr[0]) != 'y') {
				if (UserOpt.Verbose == 1) {
					(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Skipped %s `%s'.\n", DELETE, Type, Ptr[Index]);
				}

				ExitCode = BifrostClose(TRONDHEIM_EXIT_USERERR, 1, DirFd);
				continue;
			}
		}

		Error = BifrostClose(
			BifrostDelete(&Heap[0], Ptr[Index], ((Stat.st_mode & S_IFMT) == S_IFDIR) ? BIFROST_PATH_DELETEALL : 0),
			1,
			DirFd
		);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to delete %s `%s': %s.\n", DELETE, Type, Ptr[Index], strerror(-Error));
			ExitCode = TRONDHEIM_EXIT_FAILURE;
			continue;
		}

		if (UserOpt.Verbose == 1) {
			(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Deleted %s `%s'.\n", DELETE, Type, Ptr[Index]);
		}
	}

	return ExitCode;
}

//+=============================================================================================================+
//| Main function / entry point for Delete.                                                                     |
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
int DeleteMain(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[]) {
	struct ApolloOpt OptList[] = {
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
	struct DeleteOpt UserOpt = { 0 };

	while (1) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), 0)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s'.\n", DELETE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Invalid option -- `%s'.\n", DELETE, &OptRes.Option[1]);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No argument was specified with `%s'.\n", DELETE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unexpected argument `%s' specified with `%s'.\n", DELETE, OptRes.OptArg, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: API violation detected. Please file a bug report at `%s'.\n", DELETE, TRONDHEIM_CONTACT);
				return TRONDHEIM_EXIT_FAILURE;
		}

		switch (OptRes.Ident) {
			case 'c':
				UserOpt.Clobber = 1;
				break;

			case 'h':
				UserOpt.Help = 1;
				break;

			case 'V':
				UserOpt.Info = 1;
				break;

			case 'v':
				UserOpt.Verbose = 1;
				break;

			default:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unhandled option `%s'. Please file a bug report at `%s'.\n", DELETE, OptRes.Option, TRONDHEIM_CONTACT);
				return TRONDHEIM_EXIT_FAILURE;
		}
	}

ResumeFunction:
	if (UserOpt.Help == 1) {
		(void)BifrostWrite(DeleteHelp, sizeof(DeleteHelp) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Info == 1) {
		(void)BifrostWrite(DeleteInfo, sizeof(DeleteInfo) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (OptRes.PosLen == 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No FILE argument was specified.\n", DELETE);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return Delete__(Heap, OptRes.PosArg, OptRes.PosLen, UserOpt);
}
