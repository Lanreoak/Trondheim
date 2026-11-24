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
#include <string.h>
#include <sys/stat.h>

#include "Remove.h"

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
static int RemoveCloseFile__(int DirFd, int Error) {
	if (DirFd != AT_FDCWD) {
		(void)close(DirFd);
	}

	return Error;
}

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
static int Remove__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], char *Ptr[], size_t Len, struct RemoveOpt UserOpt) {
	int ExitCode = TRONDHEIM_EXIT_SUCCESS;
	const char *Type = NULL;

	int Error = 0;
	int DirFd = 0;

	struct stat Stat = { 0 };

	for (size_t Index = 0; Index < Len; Index += 1) {
		Error = BifrostDirname(&Heap[1], Ptr[Index]);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to extract dirname from filepath `%s': %s.\n", REMOVE, Ptr[Index], strerror(-Error));
			ExitCode = RemoveCloseFile__(AT_FDCWD, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		DirFd = BifrostOpen(&Heap[0], Heap[1].Ptr, O_RDONLY | O_DIRECTORY | O_NONBLOCK, 0);

		if (DirFd < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to open target directory `%s': %s.\n", REMOVE, Heap[1].Ptr, strerror(-DirFd));
			ExitCode = RemoveCloseFile__(AT_FDCWD, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		Error = BifrostBasename(&Heap[1], Ptr[Index]);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to extract basename from filepath `%s': %s.\n", REMOVE, Ptr[Index], strerror(-Error));
			ExitCode = RemoveCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		if (strcmp(".", Heap[1].Ptr) == 0 || strcmp("." BIFROST_PATHSEP, Heap[1].Ptr) == 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Cannot remove the current directory `%s': %s.\n", REMOVE, Ptr[Index], strerror(EPERM));
			ExitCode = RemoveCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		if (strcmp("..", Heap[1].Ptr) == 0 || strcmp(".." BIFROST_PATHSEP, Heap[1].Ptr) == 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Cannot remove the parent directory `%s': %s.\n", REMOVE, Ptr[Index], strerror(EPERM));
			ExitCode = RemoveCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		if (strcmp(BIFROST_PATHSEP, Heap[1].Ptr) == 0 || strcmp(BIFROST_PATHSEP BIFROST_PATHSEP, Heap[1].Ptr) == 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Cannot remove the root directory `%s': %s.\n", REMOVE, Ptr[Index], strerror(EPERM));
			ExitCode = RemoveCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		if (fstatat(DirFd, Heap[1].Ptr, &Stat, AT_SYMLINK_NOFOLLOW) < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to stat `%s': %s.\n", REMOVE, Ptr[Index], strerror(errno));
			ExitCode = RemoveCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		switch (Stat.st_mode & S_IFMT) {
			case S_IFBLK:
				Type = "block device file";
				break;

			case S_IFCHR:
				Type = "character device file";
				break;

			case S_IFDIR:
				Type = "directory";
				break;

			case S_IFIFO:
				Type = "named pipe";
				break;

			case S_IFLNK:
				Type = "symbolic link";
				break;

			case S_IFREG:
				Type = "regular file";
				break;

			case S_IFSOCK:
				Type = "socket file";
				break;

			default:
				Type = "unknown file";
				break;
		}

		if (UserOpt.Clobber == 0) {
			Error = BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Are you sure you want to delete %s `%s'? [Y/n] ", REMOVE, Type, Ptr[Index]);

			if (Error == 0) {
				Heap[0].Len = 0;
				Error = BifrostRead(&Heap[0], 0, STDIN_FILENO, BIFROST_IO_READLINE);
			}

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to enable interactive prompt: %s.\n", REMOVE, strerror(-Error));
				ExitCode = RemoveCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
				continue;
			}

			if (Heap[0].Len != 2 || BifrostToLower(Heap[0].Ptr[0]) != 'y') {
				if (UserOpt.Verbose == 1) {
					(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Skipped %s `%s'.\n", REMOVE, Type, Ptr[Index]);
				}

				ExitCode = RemoveCloseFile__(DirFd, TRONDHEIM_EXIT_USERERR);
				continue;
			}
		}

		Error = BifrostRemove(&Heap[0], Ptr[Index], ((Stat.st_mode & S_IFMT) == S_IFDIR) ? BIFROST_PATH_REMOVEALL : 0);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to remove %s `%s': %s.\n", REMOVE, Type, Ptr[Index], strerror(-Error));
			ExitCode = RemoveCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		(void)close(DirFd);

		if (UserOpt.Verbose == 1) {
			(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Removed %s `%s'.\n", REMOVE, Type, Ptr[Index]);
		}
	}

	return ExitCode;
}

//+=============================================================================================================+
//| Main function / entry point for Remove.                                                                     |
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
int RemoveMain(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[]) {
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
	struct RemoveOpt UserOpt = { 0 };

	while (1) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), 0)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s'.\n", REMOVE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				if (strcmp(OptRes.Option, Argv[OptRes.OptInd__]) == 0) {
					(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s'.\n", REMOVE, OptRes.Option);
				}
				else {
					(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s' in `%s'.\n", REMOVE, OptRes.Option, Argv[OptRes.OptInd__]);
				}

				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No argument was specified with `%s'.\n", REMOVE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s' was specified with an unexpected argument `%s'.\n", REMOVE, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: API violation detected. Please file a bug report at `%s'.\n", REMOVE, TRONDHEIM_CONTACT);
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
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unhandled option `%s'. Please file a bug report at `%s'.\n", REMOVE, OptRes.Option, TRONDHEIM_CONTACT);
				return TRONDHEIM_EXIT_FAILURE;
		}
	}

ResumeFunction:
	if (UserOpt.Help == 1) {
		(void)BifrostWrite(RemoveHelp, sizeof(RemoveHelp) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Info == 1) {
		(void)BifrostWrite(RemoveInfo, sizeof(RemoveInfo) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (OptRes.PosLen == 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No FILE argument was specified.\n", REMOVE);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return Remove__(Heap, OptRes.PosArg, OptRes.PosLen, UserOpt);
}
