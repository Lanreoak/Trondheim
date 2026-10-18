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
#include <string.h>
#include <sys/stat.h>

#include "Create.h"
#include "Prune.h"
#include "Run.h"
#include "Swapfile.h"
#include "Trondheim.h"

//+=============================================================================================================+
//| Limits.                                                                                                     |
//+=============================================================================================================+
#if 1
	//+=====================================================================================================+
	//| Applets[].                                                                                          |
	//+=====================================================================================================+
	#define TRONDHEIM_APPLET_MAX (sizeof(Applets) / sizeof(Applets[0]))
#endif

//+=============================================================================================================+
//| Built-in programs.                                                                                          |
//+=============================================================================================================+
static struct TrondheimApplet Applets[] = {
	{
		.Name = CREATE,
		.Func = CreateMain,
	},
	{
		.Name = PRUNE,
		.Func = PruneMain,
	},
	{
		.Name = RUN,
		.Func = RunMain,
	},
#if defined(__linux__)
	{
		.Name = SWAPFILE,
		.Func = SwapfileMain,
	},
#endif
};

//+=============================================================================================================+
//| Copies the current executable to the user specified filepath.                                               |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stack:                                                                                                    |
//|   The memory to use in this function. Stack must be passed in as an array of BifrostHeap structures in      |
//|   which the following are conserved: Stack[..] must be non-NULL, Stack[..].Cap must be 0 or < PTRDIFF_MAX   |
//|   and Stack[..].Ptr must be freed by the caller.                                                            |
//|                                                                                                             |
//| - DirFd:                                                                                                    |
//|   The file descriptor of the specified install directory. DirFd must refer to a valid file descriptor       |
//|   opened with the relevant open flags. DirFd must be closed by the caller.                                  |
//|                                                                                                             |
//| - SrcFd:                                                                                                    |
//|   The integer to store the file descriptor for the current executable into. SrcFd must be passed in as      |
//|   a non-NULL pointer. SrcFd must be closed by the caller, and should be passed in with a sentinel value.    |
//|                                                                                                             |
//| - DstFd:                                                                                                    |
//|   The integer to store the file descriptor for the cloned executable into. DstFd must be passed in as       |
//|   a non-NULL pointer. DstFd must be closed by the caller, and should be passed in with a sentinel value.    |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int TrondheimCloneExec__(struct BifrostHeap Stack[], int DirFd, int *SrcFd, int *DstFd) {
	int Error = BifrostExecPath(&Stack[1]);

	if (Error < 0) {
		return Error;
	}

	Error = BifrostOpen(&Stack[0], Stack[1].Ptr, O_RDONLY | O_NOFOLLOW, 0, 0);

	if (Error < 0) {
		return Error;
	}

	*SrcFd = Error, Error = BifrostOpenat(&Stack[0], DirFd, TRONDHEIM, O_RDONLY | O_NOFOLLOW, 0, 0);

	if (Error < 0) {
		if (Error == -ENOENT) {
			Error = BifrostOpenat(&Stack[0], DirFd, TRONDHEIM, O_WRONLY | O_CREAT | O_EXCL, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH, 0);
		}
	}
	else {
		*DstFd = Error; struct stat SrcStat = { 0 }; struct stat DstStat = { 0 };

		if (fstat(*SrcFd, &SrcStat) < 0 || fstat(*DstFd, &DstStat) < 0) {
			return -errno;
		}

		if (SrcStat.st_ino == DstStat.st_ino && SrcStat.st_dev == DstStat.st_dev) {
			return 0;
		}

		(void)close(*DstFd), Error = BifrostOpenat(&Stack[0], DirFd, TRONDHEIM, O_WRONLY | O_NOFOLLOW | O_TRUNC, 0, 0);
	}

	return (Error < 0) ? Error : (*DstFd = Error, ((Error = BifrostRead((Stack[0].Len = 0, &Stack[0]), 0, *SrcFd, BIFROST_IO_SIZEHINT)) < 0) ? Error : BifrostWrite(Stack[0].Ptr, Stack[0].Len, *DstFd, BIFROST_IO_SYNCDATA));
}

//+=============================================================================================================+
//| Creates symbolic links of all available built-in programs in the specified directory.                       |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stack:                                                                                                    |
//|   The memory to use in this function. Stack must be passed in as an array of BifrostHeap structures in      |
//|   which the following are conserved: Stack[..] must be non-NULL, Stack[..].Cap must be 0 or < PTRDIFF_MAX   |
//|   and Stack[..].Ptr must be freed by the caller.                                                            |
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
static int TrondheimInstall__(struct BifrostHeap Stack[], int DirFd, struct TrondheimOpt UserOpt) {
	int SrcFd = -1; int DstFd = -1; int Error = TrondheimCloneExec__(Stack, DirFd, &SrcFd, &DstFd);

	if (SrcFd != -1) {
		(void)close(SrcFd);
	}

	if (DstFd != -1) {
		(void)close(DstFd);
	}

	if (Error < 0) {
		if (Error == -ENOENT) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to clone the current executable: Race condition detected.\n", TRONDHEIM);
			return TRONDHEIM_EXIT_RACEERR;
		}
		else {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to clone the current executable: %s.\n", TRONDHEIM, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	for (size_t Index = 0; Index < TRONDHEIM_APPLET_MAX; Index += 1) {
		if (unlinkat(DirFd, Applets[Index].Name, 0) < 0 && errno != ENOENT) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to remove '%s' in '%s': %s.\n", TRONDHEIM, Applets[Index].Name, UserOpt.Install.Arg, strerror(errno));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (symlinkat(TRONDHEIM, DirFd, Applets[Index].Name) < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to create link '%s' to '%s' in '%s': %s.\n", TRONDHEIM, Applets[Index].Name, TRONDHEIM, UserOpt.Install.Arg, strerror(errno));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (UserOpt.Verbose == 1) {
			(void)BifrostHeapWrite(&Stack[0], STDOUT_FILENO, 0, "%s: Created link '%s' to '%s' in '%s'.\n", TRONDHEIM, Applets[Index].Name, TRONDHEIM, UserOpt.Install.Arg);
		}
	}

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Main function / entry point for Trondheim.                                                                  |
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
int TrondheimMain(struct BifrostHeap Stack[], int Argc, char *Argv[]) {
	int Error = 0;

	if (Argv != NULL && Argv[0] != NULL && Argv[0][0] != '\0') {
		Error = BifrostBasename(&Stack[1], Argv[0]);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to extract '%s' basename: %s.\n", TRONDHEIM, Argv[0], strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		for (size_t Index = 0; Index < TRONDHEIM_APPLET_MAX; Index += 1) {
			if (strcmp(Stack[1].Ptr, Applets[Index].Name) == 0) {
				return Applets[Index].Func(Stack, Argc, Argv);
			}
		}

		if (strcmp(Stack[1].Ptr, TRONDHEIM) != 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: '%s' is not a built-in program. Check '%s --list' for available built-in programs.\n", TRONDHEIM, Stack[1].Ptr, TRONDHEIM);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	struct ApolloOpt OptList[] = {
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

	struct ApolloOptRes OptRes = { 0 }; struct TrondheimOpt UserOpt = { 0 };

	while (1) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), APOLLO_PARSE_SUBCOMMAND)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Unrecognized option '%s'.\n", TRONDHEIM, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Invalid option -- '%s'.\n", TRONDHEIM, &OptRes.Option[1]);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: An argument is required for '%s' but none was supplied.\n", TRONDHEIM, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: '%s' does not accept any arguments but '%s' was supplied.\n", TRONDHEIM, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Fatal error: API precondition violation detected.\n", TRONDHEIM);
				return TRONDHEIM_EXIT_FAILURE;
		}

		switch (OptRes.Ident) {
			case 'h':
				UserOpt.Help = 1;
				break;

			case 'I':
				if (UserOpt.Install.Opt == NULL || strcmp(UserOpt.Install.Arg, OptRes.OptArg) == 0) {
					UserOpt.Install.Opt = OptRes.Option, UserOpt.Install.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", TRONDHEIM, OptRes.Option, OptRes.OptArg, UserOpt.Install.Opt, UserOpt.Install.Arg);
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
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Fatal error: Unhandled registered option '%s'.\n", TRONDHEIM, OptRes.Option);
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
		(void)BifrostHeapAppend((Stack[0].Len = 0, &Stack[0]), "%s: Built-in programs (%zu):\n", TRONDHEIM, TRONDHEIM_APPLET_MAX);

		for (size_t Index = 0; Index < TRONDHEIM_APPLET_MAX; Index += 1) {
			(void)BifrostHeapAppend(&Stack[0], "%s%s", Applets[Index].Name, (Index + 1 == TRONDHEIM_APPLET_MAX) ? ".\n" : ", ");
		}

		(void)BifrostWrite(Stack[0].Ptr, Stack[0].Len, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Install.Opt != NULL) {
		if (OptRes.PosLen != 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Unexpected argument '%s'. Built-in programs cannot be invoked when '%s' is specified.\n", TRONDHEIM, OptRes.PosArg[0], UserOpt.Install.Opt);
			return TRONDHEIM_EXIT_FAILURE;
		}

		Error = BifrostCreateDir(&Stack[0], UserOpt.Install.Arg, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH, (UserOpt.Parent == 1) ? BIFROST_PATH_CREATEALL : 0);

		if (Error < 0 && Error != -EEXIST) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to create target directory '%s': %s.\n", TRONDHEIM, UserOpt.Install.Arg, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		int DirFd = BifrostOpen(&Stack[0], UserOpt.Install.Arg, O_RDONLY | O_DIRECTORY | O_NONBLOCK, 0, 0);

		if (DirFd < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to open target directory '%s': %s.\n", TRONDHEIM, UserOpt.Install.Arg, strerror(-DirFd));
			return TRONDHEIM_EXIT_FAILURE;
		}

		return Error = TrondheimInstall__(Stack, DirFd, UserOpt), close(DirFd), Error;
	}

	if (OptRes.PosLen == 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: No built-in program was specified.\n", TRONDHEIM);
		return TRONDHEIM_EXIT_FAILURE;
	}

	for (size_t Index = 0; Index < TRONDHEIM_APPLET_MAX; Index += 1) {
		if (strcmp(OptRes.PosArg[0], Applets[Index].Name) == 0) {
			return Applets[Index].Func(Stack, (int)OptRes.PosLen, OptRes.PosArg);
		}
	}

	return BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: '%s' is not a built-in program. Check '%s --list' for available built-in programs.\n", TRONDHEIM, OptRes.PosArg[0], TRONDHEIM), TRONDHEIM_EXIT_FAILURE;
}
