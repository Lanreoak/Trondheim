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

#include "Create.h"
#include "Prune.h"
#include "Remove.h"
#include "Run.h"
#include "Swapfile.h"
#include "Trondheim.h"

//+=============================================================================================================+
//| Built-in programs.                                                                                          |
//+=============================================================================================================+
static const char *TrondheimApp[] = {
	CREATE,
	PRUNE,
	REMOVE,
	RUN,
#if defined(__linux__)
	SWAPFILE,
#endif
};

//+=============================================================================================================+
//| Dispatches built-in programs.                                                                               |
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
//|                                                                                                             |
//| - Program:                                                                                                  |
//|   The name of the built-in program to dispatch.                                                             |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int TrondheimDispatch__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[], const char *Program) {
	if (strcmp(Program, CREATE) == 0) {
		return CreateMain(Heap, Argc, Argv);
	}

	if (strcmp(Program, PRUNE) == 0) {
		return PruneMain(Heap, Argc, Argv);
	}

	if (strcmp(Program, REMOVE) == 0) {
		return RemoveMain(Heap, Argc, Argv);
	}

	if (strcmp(Program, RUN) == 0) {
		return RunMain(Heap, Argc, Argv);
	}

#if defined(__linux__)
	if (strcmp(Program, SWAPFILE) == 0) {
		return SwapfileMain(Heap, Argc, Argv);
	}
#endif

	(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s' is not a built-in program. Check `%s --list' for available built-in programs.\n", TRONDHEIM, Program, TRONDHEIM);
	return TRONDHEIM_EXIT_FAILURE;
}

//+=============================================================================================================+
//| Remove or backup an existing file.                                                                          |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as an array of BifrostHeap structures in       |
//|   which the following are conserved: Heap[0..TRONDHEIM_MAX_HEAP].Cap must be 0 or < PTRDIFF_MAX and         |
//|   Heap[0..TRONDHEIM_MAX_HEAP].Ptr must be freed by the caller.                                              |
//|                                                                                                             |
//| - DirFd:                                                                                                    |
//|   The file descriptor of the target directory. DirFd must refer to a valid file descriptor opened with      |
//|   the relevant open flags. DirFd must be closed by the caller.                                              |
//|                                                                                                             |
//| - File:                                                                                                     |
//|   The basename of the file to create. File must be passed in as a non-NULL pointer to a non-empty NUL       |
//|   terminated string.                                                                                        |
//|                                                                                                             |
//| - Renamed:                                                                                                  |
//|   The integer to use in tracking backup file creation. Renamed must be passed in as a non-NULL pointer.     |
//|                                                                                                             |
//| - UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int TrondheimPrepTarget__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int DirFd, const char *File, int *Renamed, struct TrondheimOpt UserOpt) {
	if (UserOpt.Interactive == NULL && UserOpt.Backup.Opt == NULL && UserOpt.Clobber == NULL) {
		return TRONDHEIM_EXIT_SUCCESS;
	}

	struct stat Stat = { 0 };

	if (fstatat(DirFd, File, &Stat, AT_SYMLINK_NOFOLLOW) < 0) {
		return TRONDHEIM_EXIT_SUCCESS;
	}

	const char *Type = NULL;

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

	int Error = 0;

	if (UserOpt.Interactive != NULL) {
		Error = BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s' already exists in `%s'. Do you want to overwrite it? [Y/n] ", TRONDHEIM, File, UserOpt.Install.Arg);

		if (Error == 0) {
			Heap[0].Len = 0;
			Error = BifrostRead(&Heap[0], 0, STDIN_FILENO, BIFROST_IO_READLINE);
		}

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to enable interactive prompt: %s.\n", TRONDHEIM, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (Heap[0].Len != 2 || BifrostToLower(Heap[0].Ptr[0]) != 'y') {
			if (UserOpt.Verbose == 1) {
				(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Not overwriting %s `%s'.\n", TRONDHEIM, Type, File);
			}

			return TRONDHEIM_EXIT_USERERR;
		}
	}

	if (UserOpt.Backup.Opt != NULL) {
		Heap[0].Len = 0;
		Error = BifrostHeapAppend(&Heap[0], "%s%s", File, UserOpt.Backup.Arg);

		if (Error < 0 || renameat(DirFd, File, DirFd, Heap[0].Ptr) < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to rename %s `%s' to `%s%s' in `%s': %s.\n", TRONDHEIM, Type, File, File, UserOpt.Backup.Arg, UserOpt.Install.Arg, strerror((Error < 0) ? -Error : errno));
			return TRONDHEIM_EXIT_FAILURE;
		}

		*Renamed = 1;
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Interactive != NULL || UserOpt.Clobber != NULL) {
		if (unlinkat(DirFd, File, ((Stat.st_mode & S_IFMT) == S_IFDIR) ? AT_REMOVEDIR : 0) < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to remove %s `%s' in `%s': %s.\n", TRONDHEIM, Type, File, UserOpt.Install.Arg, strerror(errno));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Creates symbolic links of all available built-in programs in the specified directory.                       |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as an array of BifrostHeap structures in       |
//|   which the following are conserved: Heap[0..TRONDHEIM_MAX_HEAP].Cap must be 0 or < PTRDIFF_MAX and         |
//|   Heap[0..TRONDHEIM_MAX_HEAP].Ptr must be freed by the caller.                                              |
//|                                                                                                             |
//| - DirFd:                                                                                                    |
//|   The file descriptor of the specified install directory. DirFd must refer to a valid file descriptor       |
//|   opened with the relevant open flags. DirFd must be closed by the caller.                                  |
//|                                                                                                             |
//| - UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int TrondheimInstall__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int DirFd, struct TrondheimOpt UserOpt) {
	int Error = BifrostExecPath(&Heap[1]);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to resolve executable filepath: %s.\n", TRONDHEIM, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	int SrcFd = BifrostOpen(&Heap[0], Heap[1].Ptr, O_RDONLY | O_NOFOLLOW, 0);

	if (SrcFd < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to open `%s': %s.\n", TRONDHEIM, Heap[1].Ptr, strerror(-SrcFd));
		return TRONDHEIM_EXIT_FAILURE;
	}

	size_t OldLen = Heap[1].Len;

	Error = BifrostRead(&Heap[1], 0, SrcFd, BIFROST_IO_SIZEHINT);
	(void)close(SrcFd);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to read from `%.*s': %s.\n", TRONDHEIM, (int)OldLen, Heap[1].Ptr, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	int Renamed = 0;
	Error = TrondheimPrepTarget__(Heap, DirFd, TRONDHEIM, &Renamed, UserOpt);

	if (Error != TRONDHEIM_EXIT_SUCCESS) {
		return Error;
	}

	int DstFd = BifrostOpenat(&Heap[0], DirFd, TRONDHEIM, O_WRONLY | O_CREAT | O_EXCL, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH);

	if (DstFd < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to create regular file `%s' in `%s': %s.\n", TRONDHEIM, TRONDHEIM, UserOpt.Install.Arg, strerror(-DstFd));
		return TRONDHEIM_EXIT_FAILURE;
	}

	Error = BifrostWrite(&Heap[1].Ptr[OldLen], Heap[1].Len - OldLen, DstFd, BIFROST_IO_SYNCDATA);
	(void)close(DstFd);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to write into `%s' in `%s': %s.\n", TRONDHEIM, TRONDHEIM, UserOpt.Install.Arg, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Verbose == 1) {
		if (Renamed == 1) {
			(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Created regular file `%s' in `%s' (Backup: `%s%s').\n", TRONDHEIM, TRONDHEIM, UserOpt.Install.Arg, TRONDHEIM, UserOpt.Backup.Arg);
		}
		else {
			(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Created regular file `%s' in `%s'.\n", TRONDHEIM, TRONDHEIM, UserOpt.Install.Arg);
		}
	}

	int ExitCode = TRONDHEIM_EXIT_SUCCESS;

	for (size_t Index = 0; Index < TRONDHEIM_MAX_APP; Index += 1) {
		Renamed = 0;
		Error = TrondheimPrepTarget__(Heap, DirFd, TrondheimApp[Index], &Renamed, UserOpt);

		if (Error != TRONDHEIM_EXIT_SUCCESS) {
			ExitCode = Error;
			continue;
		}

		if (symlinkat(TRONDHEIM, DirFd, TrondheimApp[Index]) < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to create symbolic link `%s' to `%s' in `%s': %s.\n", TRONDHEIM, TrondheimApp[Index], TRONDHEIM, UserOpt.Install.Arg, strerror(errno));
			ExitCode = TRONDHEIM_EXIT_FAILURE;
			continue;
		}

		if (UserOpt.Verbose == 1) {
			if (Renamed == 1) {
				(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Created symbolic link `%s' to `%s' in `%s' (Backup: `%s%s').\n", TRONDHEIM, TrondheimApp[Index], TRONDHEIM, UserOpt.Install.Arg, TrondheimApp[Index], UserOpt.Backup.Arg);
			}
			else {
				(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Created symbolic link `%s' to `%s' in `%s'.\n", TRONDHEIM, TrondheimApp[Index], TRONDHEIM, UserOpt.Install.Arg);
			}
		}
	}

	return ExitCode;
}

//+=============================================================================================================+
//| Main function / entry point for Trondheim.                                                                  |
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
int TrondheimMain(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[]) {
	if (Argv != NULL && Argv[0] != NULL && Argv[0][0] != '\0') {
		int Error = BifrostBasename(&Heap[1], Argv[0]);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to extract basename from filepath `%s': %s.\n", TRONDHEIM, Argv[0], strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (strcmp(Heap[1].Ptr, TRONDHEIM) != 0) {
			return TrondheimDispatch__(Heap, Argc, Argv, Heap[1].Ptr);
		}
	}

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
			.LngOpt = "--install",
			.ShtOpt = "-I",
			.Ident  = 'I',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--interactive",
			.ShtOpt = "-i",
			.Ident  = 'i',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--list",
			.ShtOpt = "-l",
			.Ident  = 'l',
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
	struct TrondheimOpt UserOpt = { 0 };

	while (1) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), APOLLO_PARSE_SUBCOMMAND)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s'.\n", TRONDHEIM, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				if (strcmp(OptRes.Option, Argv[OptRes.OptInd__]) == 0) {
					(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s'.\n", TRONDHEIM, OptRes.Option);
				}
				else {
					(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s' in `%s'.\n", TRONDHEIM, OptRes.Option, Argv[OptRes.OptInd__]);
				}

				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No argument was specified with `%s'.\n", TRONDHEIM, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s' was specified with an unexpected argument `%s'.\n", TRONDHEIM, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: API violation detected. Please file a bug report at `%s'.\n", TRONDHEIM, TRONDHEIM_CONTACT);
				return TRONDHEIM_EXIT_FAILURE;
		}

		switch (OptRes.Ident) {
			case 'b':
				if (UserOpt.Backup.Opt == NULL || strcmp(UserOpt.Backup.Arg, OptRes.OptArg) == 0) {
					UserOpt.Backup.Opt = OptRes.Option;
					UserOpt.Backup.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s:%s' conflicts with previous directive `%s:%s'.\n", TRONDHEIM, OptRes.Option, OptRes.OptArg, UserOpt.Backup.Opt, UserOpt.Backup.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'c':
				if (UserOpt.Interactive == NULL) {
					UserOpt.Clobber = OptRes.Option;
					break;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s' and `%s' are mutually exclusive options.\n", TRONDHEIM, UserOpt.Interactive, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;

			case 'h':
				UserOpt.Help = 1;
				break;

			case 'I':
				if (UserOpt.Install.Opt == NULL || strcmp(UserOpt.Install.Arg, OptRes.OptArg) == 0) {
					UserOpt.Install.Opt = OptRes.Option;
					UserOpt.Install.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s:%s' conflicts with previous directive `%s:%s'.\n", TRONDHEIM, OptRes.Option, OptRes.OptArg, UserOpt.Install.Opt, UserOpt.Install.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'i':
				if (UserOpt.Clobber == NULL) {
					UserOpt.Interactive = OptRes.Option;
					break;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s' and `%s' are mutually exclusive options.\n", TRONDHEIM, UserOpt.Clobber, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;

			case 'l':
				UserOpt.List = 1;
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
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unhandled option `%s'. Please file a bug report at `%s'.\n", TRONDHEIM, OptRes.Option, TRONDHEIM_CONTACT);
				return TRONDHEIM_EXIT_FAILURE;
		}
	}

ResumeFunction:
	if (UserOpt.Help == 1) {
		(void)BifrostWrite(TrondheimHelp, sizeof(TrondheimHelp) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Info == 1) {
		(void)BifrostWrite(TrondheimInfo, sizeof(TrondheimInfo) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.List == 1) {
		Heap[1].Len = 0;
		(void)BifrostHeapAppend(&Heap[1], "%s: Built-in programs (%zu):\n", TRONDHEIM, TRONDHEIM_MAX_APP);

		for (size_t Index = 0; Index < TRONDHEIM_MAX_APP; Index += 1) {
			(void)BifrostHeapAppend(&Heap[1], "`%s'\n", TrondheimApp[Index]);
		}

		(void)BifrostWrite(Heap[1].Ptr, Heap[1].Len, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Install.Opt != NULL) {
		if (OptRes.PosLen != 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unexpected argument `%s'. Built-in programs cannot be invoked when `%s' is specified.\n", TRONDHEIM, OptRes.PosArg[0], UserOpt.Install.Opt);
			return TRONDHEIM_EXIT_FAILURE;
		}

		int Error = BifrostCreateDir(&Heap[0], UserOpt.Install.Arg, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH, (UserOpt.Parent == 1) ? BIFROST_PATH_CREATEALL : 0);

		if (Error < 0 && Error != -EEXIST) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to create target directory `%s': %s.\n", TRONDHEIM, UserOpt.Install.Arg, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		int DirFd = BifrostOpen(&Heap[0], UserOpt.Install.Arg, O_RDONLY | O_DIRECTORY | O_NONBLOCK, 0);

		if (DirFd < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to open target directory `%s': %s.\n", TRONDHEIM, UserOpt.Install.Arg, strerror(-DirFd));
			return TRONDHEIM_EXIT_FAILURE;
		}

		Error = TrondheimInstall__(Heap, DirFd, UserOpt);
		(void)close(DirFd);

		return Error;
	}

	if (OptRes.PosLen == 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No built-in program was specified. Check `%s --list' for available built-in programs.\n", TRONDHEIM, TRONDHEIM);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return TrondheimDispatch__(Heap, (int)OptRes.PosLen, OptRes.PosArg, OptRes.PosArg[0]);
}
