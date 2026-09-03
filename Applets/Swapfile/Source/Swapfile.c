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

#if !defined(_GNU_SOURCE)
	#define _GNU_SOURCE (1)
#endif

#if !defined(_WIN32)
	#include <errno.h>
	#include <fcntl.h>
	#include <limits.h>
	#include <string.h>
	#include <strings.h>
	#include <sys/file.h>
	#include <sys/stat.h>
	#include <sys/swap.h>
#endif

#include "Swapfile.h"

#if defined(_WIN32)

//+=============================================================================================================+
//| Main function / entry point for Swapfile.                                                                   |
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
int SwapfileMain(struct BifrostHeap *Heap, int Argc, char *Argv[]) {
	(void)Argc, (void)Argv, BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: Unsupported device.\n", SWAPFILE);
	return TRONDHEIM_EXIT_HOSTERR;
}

//+=============================================================================================================+
//| #if !defined(_WIN32).                                                                                       |
//+=============================================================================================================+
#else

//+=============================================================================================================+
//| Parse --size argument.                                                                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Parsed:                                                                                                   |
//|   The integer to store the parsed digits into. Parsed must be passed in as a non-NULL pointer.              |
//|                                                                                                             |
//| * Ptr:                                                                                                      |
//|   The string containing the digits to parse. Ptr must be passed in as a non-NULL pointer to a non-empty,    |
//|   modifiable, NUL terminated string.                                                                        |
//|                                                                                                             |
//| * Len:                                                                                                      |
//|   The amount of bytes to parse in Ptr.                                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int SwapfileParseSize__(uintmax_t *Parsed, char *Ptr, size_t Len) {
	char Tmp = 0; int Error = -EINVAL;

	for (size_t Index = 0; Index < Len; Index += 1) {
		if (BifrostIsDigit(Ptr[Index]) == -1) {
			switch (BifrostToLower(Tmp = Ptr[Index])) {
				case 'g':
				case 'm':
					if (Index + 1 == Len || strcasecmp(&Ptr[Index + 1], "ib") == 0 || strcasecmp(&Ptr[Index + 1], "b") == 0) {
						Ptr[Index] = '\0', Error = BifrostParseInt(Ptr, Parsed, 1, INT_MAX, 10), Ptr[Index] = Tmp;

						if (Error == 0) {
							*Parsed *= ((BifrostToLower(Tmp) == 'g') ? 1024 * 1024 * 1024 : 1024 * 1024);
						}
					}
					// Fallthrough.

				default:
					goto ParseError;
			}
		}
	}

ParseError:
	return Error;
}

//+=============================================================================================================+
//| Remove or backup an existing target file.                                                                   |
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
static int SwapfileClobber__(struct BifrostHeap *Heap, const char *Path, int *Renamed, struct SwapfileOpt UserOpt) {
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
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Do you want to overwrite '%s'? ", SWAPFILE, Path), Error = BifrostRead((Heap->Len = 0, Heap), 0, STDIN_FILENO, BIFROST_IO_READLINE);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Not replacing '%s'. Failed to read from the standard input: %s.\n", SWAPFILE, Path, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (Heap->Len != 1 && (Heap->Len != 2 || BifrostToLower(Heap->Ptr[0]) != 'y')) {
			if (UserOpt.Verbose == 1) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Not replacing '%s'.\n", SWAPFILE, Path);
			}

			return TRONDHEIM_EXIT_USERERR;
		}
	}

	if (UserOpt.Backup.Opt != NULL) {
		Error = BifrostHeapAppend((Heap->Len = 0, Heap), "%s%s", Path, UserOpt.Backup.Arg);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to construct '%s' backup filepath: %s.\n", SWAPFILE, Path, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (rename(Path, Heap->Ptr) < 0) {
			if (errno == ENOENT) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to rename '%s' to '%s%s': Race condition detected.\n", SWAPFILE, Path, Path, UserOpt.Backup.Arg);
				return TRONDHEIM_EXIT_RACEERR;
			}
			else {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to rename '%s' to '%s%s': %s.\n", SWAPFILE, Path, Path, UserOpt.Backup.Arg, strerror(errno));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}

		*Renamed = 1;
	}

	if (UserOpt.Backup.Opt == NULL && (UserOpt.Interactive != NULL || UserOpt.Clobber != NULL)) {
		Error = ((((Stat.st_mode & S_IFMT) == S_IFDIR) ? rmdir(Path) : unlink(Path)) < 0) ? -errno : 0;

		if (Error < 0) {
			if (Error == -ENOENT || Error == -EISDIR || Error == -ENOTDIR) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to overwrite '%s': Race condition detected.\n", SWAPFILE, Path);
				return TRONDHEIM_EXIT_RACEERR;
			}
			else {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to overwrite '%s': %s.\n", SWAPFILE, Path, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}
	}

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Set the user specified size and writes the swap header to the File.                                         |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Path:                                                                                                     |
//|   The file path of the opened file. Path must be passed in as a non-NULL pointer to a non-empty, NUL        |
//|   terminated string.                                                                                        |
//|                                                                                                             |
//| * File:                                                                                                     |
//|   The file descriptor of the opened file. File must refer to a file already opened for writing.             |
//|                                                                                                             |
//| * PageSize:                                                                                                 |
//|   The pagesize of the host device.                                                                          |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int SwapfileCreateSwapfile__(const char *Path, int File, long int PageSize, struct SwapfileOpt UserOpt) {
	if (flock(File, LOCK_EX | LOCK_NB) < 0 || fchown(File, 0, 0) < 0) {
		return -errno;
	}

	int Error = 0;

	if (UserOpt.Sparse == 1) {
		if (fallocate(File, 0, 0, (off_t)UserOpt.Size.Val) < 0) {
			return -errno;
		}
	}
	else {
		char Zeroes[BIFROST_BUFSIZE] = { 0 };

		for (size_t Size = 0; /* ( x _ x ) */; Size += BIFROST_BUFSIZE) {
			Error = BifrostWrite(Zeroes, BIFROST_BUFSIZE, File, 0);

			if (Error < 0) {
				return Error;
			}

			if (Size > UserOpt.Size.Val) {
				break;
			}
		}
	}

	// Write swap Header.
	{
		if (lseek(File, 1024, SEEK_SET) < 0) {
			return -errno;
		}

		int Version = 1; Error = BifrostWrite((char *)&Version, sizeof(int), File, 0);

		if (Error < 0) {
			return Error;
		}

		long int Pages = ((long int)UserOpt.Size.Val / PageSize) - 1; Error = BifrostWrite((char *)&Pages, sizeof(long int), File, 0);

		if (Error < 0) {
			return Error;
		}

		int BadPages = 0; Error = BifrostWrite((char *)&BadPages, sizeof(int), File, 0);

		if (Error < 0) {
			return Error;
		}

		char Uuid[16] = { 0 }; Error = BifrostWrite(Uuid, sizeof(Uuid), File, 0);

		if (Error < 0) {
			return Error;
		}

		char Label[] = "Swapfile"; Error = BifrostWrite(Label, sizeof(Label) - 1, File, 0);

		if (Error < 0) {
			return Error;
		}

		if (lseek(File, PageSize - 10, SEEK_SET) < 0) {
			return -errno;
		}

		char Signature[] = "SWAPSPACE2"; Error = BifrostWrite(Signature, sizeof(Signature) - 1, File, BIFROST_IO_SYNCDATA);

		if (Error < 0) {
			return Error;
		}
	}

	return (swapon(Path, SWAP_FLAG_DISCARD | ((UserOpt.Priority.Opt != NULL) ? (SWAP_FLAG_PREFER | ((UserOpt.Priority.Val << SWAP_FLAG_PRIO_SHIFT) & SWAP_FLAG_PRIO_MASK)) : 0)) < 0 || flock(File, LOCK_UN | LOCK_NB) < 0) ? -errno : 0;
}

//+=============================================================================================================+
//| Create a new swapfile of the user specified file size.                                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as a non-NULL pointer and Heap->Cap must be    |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Path:                                                                                                     |
//|   The filepath of the swapfile to create. Path must be passed in as a non-NULL pointer to a non-empty       |
//|   NUL terminated string.                                                                                    |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Swapfile__(struct BifrostHeap *Heap, const char *Path, struct SwapfileOpt UserOpt) {
	long int PageSize = sysconf(_SC_PAGESIZE); PageSize = (PageSize <= 0) ? 4096 : PageSize;

	if (UserOpt.Size.Val < 100 * 1024 * 1024 || ((long int)UserOpt.Size.Val / PageSize) < 10) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", SWAPFILE, UserOpt.Size.Opt, UserOpt.Size.Arg, strerror(ERANGE));
		return TRONDHEIM_EXIT_FAILURE;
	}

	int Renamed = 0; int Error = SwapfileClobber__(Heap, Path, &Renamed, UserOpt);

	if (Error != TRONDHEIM_EXIT_SUCCESS) {
		return Error;
	}

	if (UserOpt.Parent == 1) {
		Error = (int)BifrostCreateDirname(Heap, Path, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH);

		if (Error < 0 && Error != -EEXIST) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to create target directory: %s.\n", SWAPFILE, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	int File = open(Path, O_WRONLY | O_MSLOP | O_CREAT | O_TRUNC | O_EXCL, S_IRUSR | S_IWUSR);

	if (File < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to create empty file '%s': %s.\n", SWAPFILE, Path, strerror(errno));
		return TRONDHEIM_EXIT_FAILURE;
	}

	Error = SwapfileCreateSwapfile__(Path, File, PageSize, UserOpt), (void)close(File);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to create swapfile '%s': %s.\n", SWAPFILE, Path, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Verbose == 1) {
		if (Renamed == 1) {
			(void)BifrostHeapWrite(Heap, STDOUT_FILENO, 0, "%s: Created swapfile '%s' (Backup: '%s%s'), size = %zu MiB.\n", SWAPFILE, Path, Path, UserOpt.Backup.Arg, UserOpt.Size.Val / 1024 / 1024);
		}
		else {
			(void)BifrostHeapWrite(Heap, STDOUT_FILENO, 0, "%s: Created swapfile '%s', size = %zu MiB.\n", SWAPFILE, Path, UserOpt.Size.Val / 1024 / 1024);
		}
	}

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Main function / entry point for Swapfile.                                                                   |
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
int SwapfileMain(struct BifrostHeap *Heap, int Argc, char *Argv[]) {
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
			.LngOpt = "--parent",
			.ShtOpt = "-p",
			.Ident  = 'p',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--priority",
			.ShtOpt = "-P",
			.Ident  = 'P',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--size",
			.ShtOpt = "-s",
			.Ident  = 's',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--sparse-file",
			.ShtOpt = "-S",
			.Ident  = 'S',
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
	int Error = 0;

	struct SwapfileOpt UserOpt = { 0 };

	for (uintmax_t Parsed = 0; /* ( x _ x ) */; /* ( x _ x) */) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), 0)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unrecognized option '%s'.\n", SWAPFILE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Invalid option -- '%s'.\n", SWAPFILE, &OptRes.Option[1]);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: An argument is required for '%s' but none was supplied.\n", SWAPFILE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: '%s' does not accept any arguments but '%s' was supplied.\n", SWAPFILE, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Fatal error: API precondition violation detected.\n", SWAPFILE);
				return TRONDHEIM_EXIT_FAILURE;
		}

		switch (OptRes.Ident) {
			case 'b':
				if (UserOpt.Backup.Opt == NULL || strcmp(UserOpt.Backup.Arg, OptRes.OptArg) == 0) {
					UserOpt.Backup.Opt = OptRes.Option, UserOpt.Backup.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", SWAPFILE, OptRes.Option, OptRes.OptArg, UserOpt.Backup.Opt, UserOpt.Backup.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'c':
				if (UserOpt.Interactive == NULL) {
					UserOpt.Clobber = OptRes.Option;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s' and '%s' are mutually exclusive options.\n", SWAPFILE, UserOpt.Interactive, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;

			case 'h':
				UserOpt.Help = 1;
				break;

			case 'i':
				if (UserOpt.Clobber == NULL) {
					UserOpt.Interactive = OptRes.Option;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s' and '%s' are mutually exclusive options.\n", SWAPFILE, UserOpt.Clobber, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;

			case 'p':
				UserOpt.Parent = 1;
				break;

			case 'P':
				if (UserOpt.Priority.Opt != NULL && strcmp(UserOpt.Priority.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", SWAPFILE, OptRes.Option, OptRes.OptArg, UserOpt.Priority.Opt, UserOpt.Priority.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = BifrostParseInt(OptRes.OptArg, &Parsed, 0, 32767, 10);

				if (Error == 0) {
					UserOpt.Priority.Opt = OptRes.Option, UserOpt.Priority.Arg = OptRes.OptArg, UserOpt.Priority.Val = (size_t)Parsed;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", SWAPFILE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'S':
				UserOpt.Sparse = 1;
				break;

			case 's':
				if (UserOpt.Size.Opt != NULL && strcmp(UserOpt.Size.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", SWAPFILE, OptRes.Option, OptRes.OptArg, UserOpt.Size.Opt, UserOpt.Size.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = SwapfileParseSize__(&Parsed, OptRes.OptArg, strlen(OptRes.OptArg));

				if (Error == 0) {
					UserOpt.Size.Opt = OptRes.Option, UserOpt.Size.Arg = OptRes.OptArg, UserOpt.Size.Val = (size_t)Parsed;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", SWAPFILE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'V':
				UserOpt.Info = 1;
				break;

			case 'v':
				UserOpt.Verbose = 1;
				break;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Fatal error: Unhandled registered option '%s'.\n", SWAPFILE, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;
		}
	}

ResumeFunction:
	if (UserOpt.Help == 1) {
		(void)BifrostWrite(SwapfileHelp, sizeof(SwapfileHelp) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Info == 1) {
		(void)BifrostWrite(SwapfileInfo, sizeof(SwapfileInfo) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	switch (OptRes.PosLen) {
		case 0:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: Missing FILE argument.\n", SWAPFILE);
			return TRONDHEIM_EXIT_FAILURE;

		case 1:
			if (UserOpt.Size.Arg != 0) {
				return Swapfile__(Heap, OptRes.PosArg[0], UserOpt);
			}

			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: The '--size' option was not specified.\n", SWAPFILE);
			return TRONDHEIM_EXIT_FAILURE;

		default:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unexpected argument '%s'.\n", SWAPFILE, OptRes.PosArg[1]);
			return TRONDHEIM_EXIT_FAILURE;
	}
}

//+=============================================================================================================+
//| _WIN32.                                                                                                     |
//+=============================================================================================================+
#endif
