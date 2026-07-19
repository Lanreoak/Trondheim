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

#if !defined(_WIN32)
	#include <dirent.h>
	#include <errno.h>
	#include <fcntl.h>
	#include <string.h>
	#include <sys/stat.h>
#endif

#include "Heimdall.h"

#if defined(_WIN32)

//+=============================================================================================================+
//| Main function / entry point for Heimdall.                                                                   |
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
int HeimdallMain(struct BifrostHeap *Heap, int Argc, char *Argv[]) {
	(void)Argc, (void)Argv, BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed. Unsupported device.\n", HEIMDALL);
	return TRONDHEIM_EXIT_HOSTERR;
}

//+=============================================================================================================+
//| #if !defined(_WIN32).                                                                                       |
//+=============================================================================================================+
#else

//+=============================================================================================================+
//| Verifies that the host device has been unlocked after initial boot. i.e., that the filesystem has been      |
//| mounted and is no longer readonly / encrypted.                                                              |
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
static int HeimdallWait__(struct BifrostHeap *Heap, struct HeimdallOpt UserOpt) {
#if !defined(__ANDROID__)
	(void)UserOpt, BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Device unlock detection is only supported on Android.\n", HEIMDALL);
	return TRONDHEIM_EXIT_HOSTERR;
#else
	const char *Path = "/sdcard/.HEIMDALL_DEVICE_UNLOCKED";

	for (long int Retries = 0, File = 0; Retries < 43200; Retries += 1) {
		File = open(Path, O_WRONLY | O_CREAT | O_EXCL | O_MSLOP, S_IRUSR | S_IWUSR);

		if (File < 0) {
			if (errno == ENOENT || errno == EROFS || errno == ENOKEY) {
				(void)sleep(2);
				continue;
			}

			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to check for device unlock: %s.\n", HEIMDALL, strerror(errno));
			return TRONDHEIM_EXIT_FAILURE;
		}

		(void)close((int)File);

		if (unlink(Path) < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to remove unlock file: %s.\n", HEIMDALL, strerror(errno));
			return TRONDHEIM_EXIT_FAILURE;
		}

		(void)BifrostHeapAppend((Heap->Len = 0, Heap), "%s: Device unlock detected (%ld %s).\n", HEIMDALL, Retries, (Retries == 1) ? "Retry" : "Retries");
		(void)sleep(2);

		if (UserOpt.Verbose == 1) {
			(void)BifrostWrite(Heap->Ptr, Heap->Len, STDOUT_FILENO, 0);
		}

		return TRONDHEIM_EXIT_SUCCESS;
	}

	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Maximum number of retries reached while waiting for device unlock.\n", HEIMDALL);
	return TRONDHEIM_EXIT_TIMEOUT;
#endif
}

//+=============================================================================================================+
//| Helper function for HeimdallCpu__().                                                                        |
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
//|                                                                                                             |
//| * ArgLen:                                                                                                   |
//|   The length of UserOpt.Cpu.Arg. ArgLen must be the exact length of the string excluding the terminating    |
//|   NUL byte.                                                                                                 |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int HeimdallSetCpu__(struct BifrostHeap *Heap, struct HeimdallOpt UserOpt, size_t ArgLen) {
	const char *Path = "/sys/devices/system/cpu/cpufreq";
	DIR *Dir = opendir(Path);

	if (Dir == NULL) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to open directory '%s': %s.\n", HEIMDALL, Path, strerror(errno));
		return TRONDHEIM_EXIT_FAILURE;
	}

	struct dirent *Dirent = NULL; int Error = 0, Modded = 0;

	for (int File = -1; (Dirent = readdir(Dir)) != NULL; /* ( x _ x) */) {
		if (Dirent->d_name[0] != 'p' || Dirent->d_name[1] != 'o') {
			continue;
		}

		Error = BifrostHeapAppend((Heap->Len = 0, Heap), "%s/%s/scaling_governor", Path, Dirent->d_name);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to construct CPU filepath: %s.\n", HEIMDALL, strerror(-Error));
			goto CloseDir;
		}

		File = open(Heap->Ptr, O_WRONLY | O_MSLOP, 0);

		if (File < 0) {
			Error = -errno, BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to open '%s/%s/scaling_governor': %s.\n", HEIMDALL, Path, Dirent->d_name, strerror(-Error));
			goto CloseDir;
		}

		Error = BifrostWrite(UserOpt.Cpu.Arg, ArgLen, File, 0);
		(void)close(File);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to modify '%s/%s/scaling_governor': %s.\n", HEIMDALL, Path, Dirent->d_name, strerror(-Error));
			goto CloseDir;
		}

		Modded += 1;

		if (UserOpt.Verbose == 1) {
			(void)BifrostHeapWrite(Heap, STDOUT_FILENO, 0, "%s: Set '%s/%s/scaling_governor' -> '%s'.\n", HEIMDALL, Path, Dirent->d_name, UserOpt.Cpu.Arg);
		}
	}

	if (Modded == 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: CPU governor modification is unsupported on this device.\n", HEIMDALL);
	}

CloseDir:
	return closedir(Dir), (Error == 0 && Modded != 0) ? TRONDHEIM_EXIT_SUCCESS : TRONDHEIM_EXIT_FAILURE;
}

//+=============================================================================================================+
//| Updates the host device CPU governor to the user specified value.                                           |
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
static int HeimdallCpu__(struct BifrostHeap *Heap, struct HeimdallOpt UserOpt) {
	const char *Path = "/sys/devices/system/cpu/cpufreq/policy0/scaling_available_governors";

	int File = open(Path, O_RDONLY | O_MSLOP);

	if (File < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to open '%s': %s.\n", HEIMDALL, Path, strerror(errno));
		return TRONDHEIM_EXIT_FAILURE;
	}

	int Error = BifrostRead((Heap->Len = 0, Heap), 0, File, 0);
	(void)close(File);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to read from '%s': %s.\n", HEIMDALL, Path, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (Heap->Len == 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: CPU governor modification is unsupported on this device.\n", HEIMDALL);
		return TRONDHEIM_EXIT_FAILURE;
	}

	struct BifrostToken Token = { 0 };
	size_t Count = 0;

	for (size_t ArgLen = strlen(UserOpt.Cpu.Arg); BifrostSplit(&Token, Heap->Ptr, Heap->Len, NULL) == 0; Count += 1) {
		if (Token.Len == ArgLen && memcmp(Token.Ptr, UserOpt.Cpu.Arg, Token.Len) == 0) {
			return HeimdallSetCpu__(Heap, UserOpt, ArgLen);
		}
	}

	(void)fprintf(stderr, "%s: The specified CPU governor '%s' is unavailable on this device. Available CPU governor%s (%zu):\n", HEIMDALL, UserOpt.Cpu.Arg, (Count == 1) ? "" : "s", Count);

	for (Token.Ind = 0; BifrostSplit(&Token, Heap->Ptr, Heap->Len, NULL) == 0; /* ( x _ x) */) {
		(void)fprintf(stderr, "%.*s\n", (int)Token.Len, Token.Ptr);
	}

	return TRONDHEIM_EXIT_FAILURE;
}

//+=============================================================================================================+
//| Main function / entry point for Heimdall.                                                                   |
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
int HeimdallMain(struct BifrostHeap *Heap, int Argc, char *Argv[]) {
	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "--cpu-governor",
			.ShtOpt = "-c",
			.Ident  = 'c',
			.HasArg = APOLLO_ARG_REQUIRED,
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
		{
			.LngOpt = "--wait-for-device",
			.ShtOpt = "-w",
			.Ident  = 'w',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
	};

	struct ApolloOptRes OptRes = { 0 };
	int Error = 0;

	struct HeimdallOpt UserOpt = { 0 };

	while ((Error = ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), 0)) == 0) {
		switch (OptRes.Ident) {
			case 'c':
				if (UserOpt.Cpu.Arg == NULL) {
					UserOpt.Cpu = (__typeof__(UserOpt.Cpu)) { .Opt = OptRes.Option, .Arg = OptRes.OptArg };
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed. '%s:%s' conflicts with previous directive '%s:%s'.\n", HEIMDALL, OptRes.Option, OptRes.OptArg, UserOpt.Cpu.Opt, UserOpt.Cpu.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'h':
				UserOpt.Help = 1;
				break;

			case 'V':
				UserOpt.Info = 1;
				break;

			case 'v':
				UserOpt.Verbose = 1;
				break;

			case 'w':
				UserOpt.Wait = 1;
				break;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unhandled Option '%s'. This is a bug, stop trying to eat it.\n", HEIMDALL, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;
		}
	}

	switch (Error) {
		case APOLLO_EXIT_NOFAILURE:
			break;

		case APOLLO_EXIT_INVLNGOPT:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unrecognized option '%s'.\n", HEIMDALL, OptRes.Option);
			return TRONDHEIM_EXIT_CLERROR;

		case APOLLO_EXIT_INVSHTOPT:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Invalid option -- '%s'.\n", HEIMDALL, &OptRes.Option[1]);
			return TRONDHEIM_EXIT_CLERROR;

		case APOLLO_EXIT_MISOPTARG:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: An argument is required for '%s' but none was supplied.\n", HEIMDALL, OptRes.Option);
			return TRONDHEIM_EXIT_CLERROR;

		case APOLLO_EXIT_INVOPTARG:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: '%s' does not accept any arguments but '%s' was supplied.\n", HEIMDALL, OptRes.Option, OptRes.OptArg);
			return TRONDHEIM_EXIT_CLERROR;

		default:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: API precondition violation. Please, ignore the unmarked van outside.\n", HEIMDALL);
			return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Help == 1) {
		(void)BifrostWrite(HeimdallHelp, sizeof(HeimdallHelp) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Info == 1) {
		(void)BifrostWrite(HeimdallInfo, sizeof(HeimdallInfo) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (OptRes.PosLen != 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unexpected argument '%s'.\n", HEIMDALL, OptRes.PosArg[0]);
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (OptRes.OptLen == 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed. No command line option was specified.\n", HEIMDALL);
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (memcmp(&(struct HeimdallOpt) { .Verbose = 1 }, &UserOpt, sizeof(struct HeimdallOpt)) == 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed. No actionable option was specified with '--verbose'.\n", HEIMDALL);
		return TRONDHEIM_EXIT_FAILURE;
	}

	Error = TRONDHEIM_EXIT_SUCCESS;

	if (UserOpt.Wait == 1) {
		Error = HeimdallWait__(Heap, UserOpt);
	}

	return (Error == TRONDHEIM_EXIT_SUCCESS && UserOpt.Cpu.Arg != NULL) ? HeimdallCpu__(Heap, UserOpt) : Error;
}

//+=============================================================================================================+
//| _WIN32.                                                                                                     |
//+=============================================================================================================+
#endif
