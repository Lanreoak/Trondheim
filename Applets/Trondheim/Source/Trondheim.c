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

#if defined(_WIN32)
	#if !defined(WIN32_LEAN_AND_MEAN)
		#define WIN32_LEAN_AND_MEAN (1)
	#endif
	#include <windows.h>
#endif

#include "Artemis.h"
#include "Athena.h"
#include "Heimdall.h"
#include "Hermes.h"
#include "Trondheim.h"

//+=============================================================================================================+
//| Built-in programs.                                                                                          |
//+=============================================================================================================+
static struct TrondheimApplet Applets[] = {
	{
		.Name = ARTEMIS,
		.Alt  = (BIFROST_OS_WINDOWS == 1) ? ARTEMIS ".exe" : ARTEMIS,
		.Func = ArtemisMain,
	},
#if defined(__linux__)
	{
		.Name = ATHENA,
		.Alt  = (BIFROST_OS_WINDOWS == 1) ? ATHENA ".exe" : ATHENA,
		.Func = AthenaMain,
	},
	{
		.Name = HEIMDALL,
		.Alt  = (BIFROST_OS_WINDOWS == 1) ? HEIMDALL ".exe" : HEIMDALL,
		.Func = HeimdallMain,
	},
#endif
	{
		.Name = HERMES,
		.Alt  = (BIFROST_OS_WINDOWS == 1) ? HERMES ".exe" : HERMES,
		.Func = HermesMain,
	},
};

//+=============================================================================================================+
//| The amount of available built-in programs.                                                                  |
//+=============================================================================================================+
enum { APPLET_MAX = sizeof(Applets) / sizeof(Applets[0]) };

//+=============================================================================================================+
//| Creates LinkPath as a filesystem link to Target.                                                            |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Target:                                                                                                   |
//|   The filepath the link will refer to. Target must be passed in as a non-NULL pointer to a non-empty,       |
//|   NUL terminated string.                                                                                    |
//|                                                                                                             |
//| * LinkPath:                                                                                                 |
//|   The filepath of the link to create. LinkPath must be passed in as a non-NULL pointer to a non-empty,      |
//|   NUL terminated string.                                                                                    |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int TrondheimLink__(const char *Target, const char *LinkPath) {
#if defined(_WIN32)
	return (CreateHardLink(LinkPath, Target, 0) == 0) ? -BifrostMapError(GetLastError()) : 0;
#else
	return (symlink(Target, LinkPath) < 0) ? -errno : 0;
#endif
}

//+=============================================================================================================+
//| Copies the current executable to the user specified filepath.                                               |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as non-NULL pointer and Heap->Cap must be      |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * SrcFile:                                                                                                  |
//|   The integer to store the file descriptor of current executable into. SrcFile must be passed in as a       |
//|   non-NULL pointer. Additionally SrcFile must be closed by the caller.                                      |
//|                                                                                                             |
//| * DstFile:                                                                                                  |
//|   The integer to store the file descriptor of cloned executable into. DstFile must be passed in as a        |
//|   non-NULL pointer. Additionally DstFile must be closed by the caller.                                      |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing user specified options.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int TrondheimCloneExec__(struct BifrostHeap *Heap, int *SrcFile, int *DstFile, struct TrondheimOpt UserOpt) {
	long long int Prefix = BifrostExecPath(Heap);

	if (Prefix < 0) {
		return (int)Prefix;
	}

	if ((*SrcFile = open(Heap->Ptr, O_RDONLY | O_MSLOP)) < 0) {
		return -errno;
	}

	Prefix = BifrostCreateDir(Heap, UserOpt.Install.Arg, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH, BIFROST_PATH_CREATEALL);

	if (Prefix < 0 && Prefix != -EEXIST) {
		return (int)Prefix;
	}

	if (Heap->Len > (size_t)Prefix && Heap->Ptr[Heap->Len - 1] == BIFROST_PATHSEP[0]) {
		Heap->Len -= 1;
	}

	Prefix = BifrostHeapAppend(Heap, "%s%s", BIFROST_PATHSEP, (BIFROST_OS_WINDOWS == 1) ? TRONDHEIM ".exe" : TRONDHEIM);

	if (Prefix < 0) {
		return (int)Prefix;
	}

	if ((*DstFile = open(Heap->Ptr, O_RDONLY | O_MSLOP)) < 0) {
		if (errno == ENOENT) {
			goto CloneFile;
		}

		return -errno;
	}

	struct stat SrcStat = { 0 };
	struct stat DstStat = { 0 };

	if (fstat(*SrcFile, &SrcStat) < 0 || fstat(*DstFile, &DstStat) < 0) {
		return -errno;
	}

#if defined(_WIN32)
	if (SrcStat.st_size != DstStat.st_size && SrcStat.st_atime != DstStat.st_atime && SrcStat.st_mtime != DstStat.st_mtime) {
#else
	if (SrcStat.st_ino != DstStat.st_ino && SrcStat.st_dev != DstStat.st_dev) {
#endif
		(void)close(*DstFile);
	CloneFile:
		if ((*DstFile = open(Heap->Ptr, O_WRONLY | O_CREAT | O_MSLOP, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH)) < 0 || lseek(*DstFile, 0, SEEK_SET) < 0) {
			return -errno;
		}

		if ((Prefix = BifrostRead((Heap->Len = 0, Heap), 0, *SrcFile, BIFROST_IO_SIZEHINT)) == 0) {
			Prefix = BifrostWrite(Heap->Ptr, Heap->Len, *DstFile, 0);
		}
	}

	return (int)Prefix;
}

//+=============================================================================================================+
//| Creates links of all available built-in programs in the specified directory.                                |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as non-NULL pointer and Heap->Cap must be      |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing user specified options.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int TrondheimInstall__(struct BifrostHeap *Heap, struct TrondheimOpt UserOpt) {
	int SrcFile = -1, DstFile = -1, Error = TrondheimCloneExec__(Heap, &SrcFile, &DstFile, UserOpt);

	if (SrcFile != -1) {
		(void)close(SrcFile);
	}

	if (DstFile != -1) {
		(void)close(DstFile);
	}

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to clone the current executable: %s.\n", TRONDHEIM, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (chdir(UserOpt.Install.Arg) < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to change the current directory: %s.\n", TRONDHEIM, strerror(errno));
		return TRONDHEIM_EXIT_FAILURE;
	}

	const char *Target = (BIFROST_OS_WINDOWS == 1) ? TRONDHEIM ".exe" : TRONDHEIM;

	for (size_t Index = 0; Index < APPLET_MAX; Index += 1) {
		if (unlink(Applets[Index].Alt) < 0 && errno != ENOENT) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove '%s' in '%s': %s.\n", TRONDHEIM, Applets[Index].Alt, UserOpt.Install.Arg, strerror(errno));
			return TRONDHEIM_EXIT_FAILURE;
		}

		Error = TrondheimLink__(Target, Applets[Index].Alt);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to create link '%s' to '%s' in '%s': %s.\n", TRONDHEIM, Applets[Index].Alt, Target, UserOpt.Install.Arg, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (UserOpt.Verbose == 1) {
			(void)BifrostHeapWrite(Heap, STDOUT_FILENO, 0, "%s: Created link '%s' to '%s' in '%s'.\n", TRONDHEIM, Applets[Index].Alt, Target, UserOpt.Install.Arg);
		}
	}

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Main function / entry point for Trondheim.                                                                  |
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
int TrondheimMain(struct BifrostHeap *Heap, int Argc, char *Argv[]) {
	long long int Error = 0;

	if (Argv != NULL && Argv[0] != NULL && Argv[0][0] != '\0') {
		Error = BifrostNormalize(Heap, Argv[0]);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to resolve '%s': %s.\n", TRONDHEIM, Argv[0], strerror((int)-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		struct BifrostToken Token = { 0 };

		if (BifrostSplitReversed(&Token, Heap->Ptr, Heap->Len, BIFROST_PATHSEP) != 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: '%s' is not a built-in program. Use '%s --list' to list available built-in programs.\n", TRONDHEIM, Argv[0], TRONDHEIM);
			return TRONDHEIM_EXIT_FAILURE;
		}

		for (size_t Index = 0; Index < APPLET_MAX; Index += 1) {
			if ((BIFROST_OS_WINDOWS == 1 && strcmp(Token.Ptr, Applets[Index].Alt) == 0) || strcmp(Token.Ptr, Applets[Index].Name) == 0) {
				return Applets[Index].Func(Heap, Argc, Argv);
			}
		}

		if ((BIFROST_OS_WINDOWS == 0 || strcmp(Token.Ptr, TRONDHEIM ".exe") != 0) && strcmp(Token.Ptr, TRONDHEIM) != 0) {
			(void)fprintf(stderr, "%s: '%s' is not a built-in program. Use '%s --list' to list available built-in programs.\n", TRONDHEIM, Token.Ptr, TRONDHEIM);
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
			.ShtOpt = "-i",
			.Ident  = 'i',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--list",
			.ShtOpt = "-l",
			.Ident  = 'l',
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
	Error = 0;
	
	struct TrondheimOpt UserOpt = { 0 };

	while ((Error = ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), APOLLO_PARSE_SUBCOMMAND)) == 0) {
		switch (OptRes.Ident) {
			case 'h':
				UserOpt.Help = 1;
				break;

			case 'i':
				if (UserOpt.Install.Arg == NULL) {
					UserOpt.Install = (__typeof__(UserOpt.Install)) { .Opt = OptRes.Option, .Arg = OptRes.OptArg };
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed. '%s:%s' conflicts with previous directive '%s:%s'.\n", TRONDHEIM, OptRes.Option, OptRes.OptArg, UserOpt.Install.Opt, UserOpt.Install.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'l':
				UserOpt.List = 1;
				break;

			case 'V':
				UserOpt.Info = 1;
				break;

			case 'v':
				UserOpt.Verbose = 1;
				break;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unhandled Option '%s'. This is a bug, stop trying to eat it.\n", TRONDHEIM, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;
		}
	}

	switch (Error) {
		case APOLLO_EXIT_NOFAILURE:
			break;

		case APOLLO_EXIT_INVLNGOPT:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unrecognized option '%s'.\n", TRONDHEIM, OptRes.Option);
			return TRONDHEIM_EXIT_CLERROR;

		case APOLLO_EXIT_INVSHTOPT:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Invalid option -- '%s'.\n", TRONDHEIM, &OptRes.Option[1]);
			return TRONDHEIM_EXIT_CLERROR;

		case APOLLO_EXIT_MISOPTARG:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: An argument is required for '%s' but none was supplied.\n", TRONDHEIM, OptRes.Option);
			return TRONDHEIM_EXIT_CLERROR;

		case APOLLO_EXIT_INVOPTARG:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: '%s' does not accept any arguments but '%s' was supplied.\n", TRONDHEIM, OptRes.Option, OptRes.OptArg);
			return TRONDHEIM_EXIT_CLERROR;

		default:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: API precondition violation. Please, ignore the unmarked van outside.\n", TRONDHEIM);
			return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Help == 1) {
		(void)BifrostWrite(TrondheimHelp, sizeof(TrondheimHelp) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Info == 1) {
		(void)BifrostWrite(TrondheimInfo, sizeof(TrondheimInfo) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.List == 1) {
		(void)BifrostHeapAppend((Heap->Len = 0, Heap), "%s: Built-in program%s (%d):\n", TRONDHEIM, (APPLET_MAX == 1) ? "": "s", APPLET_MAX);

		for (size_t Index = 0; Index < APPLET_MAX; Index += 1) {
			(void)BifrostHeapAppend(Heap, "%s%s", Applets[Index].Name, (Index + 1 == APPLET_MAX) ? ".\n" : ", ");
		}

		return BifrostWrite(Heap->Ptr, Heap->Len, STDOUT_FILENO, 0), TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Install.Arg != NULL) {
		if (OptRes.PosLen == 0) {
			return TrondheimInstall__(Heap, UserOpt);
		}

		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unexpected argument '%s'. Built-in programs cannot be invoked when '%s' is specified.\n", TRONDHEIM, OptRes.PosArg[0], UserOpt.Install.Opt);
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (OptRes.PosLen == 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed. No built-in program was specified.\n", TRONDHEIM);
		return TRONDHEIM_EXIT_FAILURE;
	}

	for (size_t Index = 0; Index < APPLET_MAX; Index += 1) {
		if (strcmp(OptRes.PosArg[0], Applets[Index].Name) == 0) {
			return Applets[Index].Func(Heap, (int)OptRes.PosLen, OptRes.PosArg);
		}
	}

	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: '%s' is not a built-in program. Use '%s --list' to list available built-in programs.\n", TRONDHEIM, OptRes.PosArg[0], TRONDHEIM);
	return TRONDHEIM_EXIT_FAILURE;
}
