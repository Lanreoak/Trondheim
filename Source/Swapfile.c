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

#if !defined(_GNU_SOURCE)
	#define _GNU_SOURCE (1)
#endif

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <string.h>
#include <strings.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/swap.h>

#include "Swapfile.h"

//+=============================================================================================================+
//| Parse --size argument.                                                                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Parsed:                                                                                                   |
//|   The integer to store the parsed digits into. Parsed must be passed in as a non-NULL pointer.              |
//|                                                                                                             |
//| - Ptr:                                                                                                      |
//|   The string containing the digits to parse. Ptr must be passed in as a non-NULL pointer to a non-empty,    |
//|   modifiable, NUL terminated string.                                                                        |
//|                                                                                                             |
//| - Len:                                                                                                      |
//|   The amount of bytes to parse in Ptr.                                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int SwapfileParseSize__(unsigned long long int *Parsed, char *Ptr, size_t Len) {
	for (size_t Index = 0; Index < Len; Index += 1) {
		if (BifrostIsDigit(Ptr[Index]) == -1) {
			char Tmp = Ptr[Index];

			switch (BifrostToLower(Tmp)) {
				case 'g':
				case 'm':
					if (Index + 1 != Len && strcasecmp(&Ptr[Index + 1], "ib") != 0 && strcasecmp(&Ptr[Index + 1], "b") != 0) {
						return -EINVAL;
					}

					Ptr[Index] = '\0';
					int Error = BifrostParseInt(Ptr, Parsed, 1, 1024, 10);
					Ptr[Index] = Tmp;

					if (Error < 0) {
						return Error;
					}

					*Parsed *= ((BifrostToLower(Tmp) == 'g') ? 1024 * 1024 * 1024 : 1024 * 1024);
					return 0;

				default:
					return -EINVAL;
			}
		}
	}

	return -EINVAL;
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
//| - Path:                                                                                                     |
//|   The filepath of the file to create. Path must be passed in as a non-NULL pointer to a non-empty NUL       |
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
static int SwapfilePrepTarget__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int DirFd, const char *File, const char *Path, int *Renamed, struct SwapfileOpt UserOpt) {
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
		Error = BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s' already exists. Do you want to overwrite it? [Y/n] ", SWAPFILE, Path);

		if (Error == 0) {
			Heap[0].Len = 0;
			Error = BifrostRead(&Heap[0], 0, STDIN_FILENO, BIFROST_IO_READLINE);
		}

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to enable interactive prompt: %s.\n", SWAPFILE, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (Heap[0].Len != 2 || BifrostToLower(Heap[0].Ptr[0]) != 'y') {
			if (UserOpt.Verbose == 1) {
				(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Not overwriting %s `%s'.\n", SWAPFILE, Type, Path);
			}

			return TRONDHEIM_EXIT_USERERR;
		}
	}

	if (UserOpt.Backup.Opt != NULL) {
		Heap[0].Len = 0;
		Error = BifrostHeapAppend(&Heap[0], "%s%s", File, UserOpt.Backup.Arg);

		if (Error < 0 || renameat(DirFd, File, DirFd, Heap[0].Ptr) < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to rename %s `%s' to `%s%s': %s.\n", SWAPFILE, Type, Path, Path, UserOpt.Backup.Arg, strerror((Error < 0) ? -Error : errno));
			return TRONDHEIM_EXIT_FAILURE;
		}

		*Renamed = 1;
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Interactive != NULL || UserOpt.Clobber != NULL) {
		if (unlinkat(DirFd, File, ((Stat.st_mode & S_IFMT) == S_IFDIR) ? AT_REMOVEDIR : 0) < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to remove %s `%s': %s.\n", SWAPFILE, Type, Path, strerror(errno));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Sets the required size and writes the swap header to the user specified file.                               |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - File:                                                                                                     |
//|   The file descriptor of the opened file. File must refer to a file already opened with the relevant        |
//|   open flags.                                                                                               |
//|                                                                                                             |
//| - Path:                                                                                                     |
//|   The filepath of the swapfile to create. Path must be passed in as a non-NULL pointer to a non-empty       |
//|   NUL terminated string.                                                                                    |
//|                                                                                                             |
//| - PageSize:                                                                                                 |
//|   The memory pagesize of the host machine.                                                                  |
//|                                                                                                             |
//| - UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int SwapfileCreateSwapfile__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int File, const char *Path, long int PageSize, struct SwapfileOpt UserOpt) {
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
		if (Heap[0].Cap < SWAPFILE_MIN_SIZE) {
			Error = BifrostAlloc(&Heap[0].Ptr, &Heap[0].Cap, 1, SWAPFILE_MIN_SIZE, BIFROST_MEM_RALLOC);

			if (Error < 0) {
				return Error;
			}
		}

		(void)memset(Heap[0].Ptr, 0, SWAPFILE_MIN_SIZE);

		for (size_t Size = 0, Rem = UserOpt.Size.Val; Size < UserOpt.Size.Val; Size += SWAPFILE_MIN_SIZE, Rem = UserOpt.Size.Val - Size) {
			Error = BifrostWrite(Heap[0].Ptr, (Rem > SWAPFILE_MIN_SIZE) ? SWAPFILE_MIN_SIZE : Rem, File, 0);

			if (Error < 0) {
				return Error;
			}
		}
	}

	{
		if (lseek(File, 1024, SEEK_SET) < 0) {
			return -errno;
		}

		int Version = 1;
		Error = BifrostWrite((char *)&Version, sizeof(int), File, 0);

		if (Error < 0) {
			return Error;
		}

		long int Pages = ((long int)UserOpt.Size.Val / PageSize) - 1;
		Error = BifrostWrite((char *)&Pages, sizeof(long int), File, 0);

		if (Error < 0) {
			return Error;
		}

		int BadPages = 0;
		Error = BifrostWrite((char *)&BadPages, sizeof(int), File, 0);

		if (Error < 0) {
			return Error;
		}

		char Uuid[16] = { 0 };
		Error = BifrostWrite(Uuid, sizeof(Uuid), File, 0);

		if (Error < 0) {
			return Error;
		}

		char Label[] = "Swapfile";
		Error = BifrostWrite(Label, sizeof(Label) - 1, File, 0);

		if (Error < 0) {
			return Error;
		}

		if (lseek(File, PageSize - 10, SEEK_SET) < 0) {
			return -errno;
		}

		char Signature[] = "SWAPSPACE2";
		Error = BifrostWrite(Signature, sizeof(Signature) - 1, File, BIFROST_IO_SYNCDATA);

		if (Error < 0) {
			return Error;
		}
	}

	int Flag = SWAP_FLAG_DISCARD;

	if (UserOpt.Priority.Opt != NULL) {
		Flag |= (SWAP_FLAG_PREFER | (((int)UserOpt.Priority.Val << SWAP_FLAG_PRIO_SHIFT) & SWAP_FLAG_PRIO_MASK));
	}

	return (swapon(Path, Flag) < 0 || flock(File, LOCK_UN | LOCK_NB) < 0) ? -errno : 0;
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
static int SwapfileCloseFile__(int DirFd, int Error) {
	if (DirFd != AT_FDCWD) {
		(void)close(DirFd);
	}

	return Error;
}

//+=============================================================================================================+
//| Creates a new swapfile of the user specified size.                                                          |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as an array of BifrostHeap structures in       |
//|   which the following are conserved: Heap[0..TRONDHEIM_MAX_HEAP].Cap must be 0 or < PTRDIFF_MAX and         |
//|   Heap[0..TRONDHEIM_MAX_HEAP].Ptr must be freed by the caller.                                              |
//|                                                                                                             |
//| - Ptr:                                                                                                      |
//|   The array containing the swapfiles to create. Ptr must be passed in as a non-NULL pointer, to an array    |
//|   of NUL terminated strings.                                                                                |
//|                                                                                                             |
//| - Len:                                                                                                      |
//|   The total number of objects stored in Ptr.                                                                |
//|                                                                                                             |
//| - PageSize:                                                                                                 |
//|   The memory pagesize of the host machine.                                                                  |
//|                                                                                                             |
//| - UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Swapfile__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], char *Ptr[], size_t Len, long int PageSize, struct SwapfileOpt UserOpt) {
	int Renamed = 0;
	int File = 0;

	int DirFd = 0;
	int Error = 0;

	int ExitCode = TRONDHEIM_EXIT_SUCCESS;

	for (size_t Index = 0; Index < Len; Index += 1) {
		Error = BifrostDirname(&Heap[1], Ptr[Index]);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to extract dirname from filepath `%s': %s.\n", SWAPFILE, Ptr[Index], strerror(-Error));
			ExitCode = SwapfileCloseFile__(AT_FDCWD, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		if (UserOpt.Parent == 1) {
			Error = BifrostCreateDir(&Heap[0], Heap[1].Ptr, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH, BIFROST_PATH_CREATEALL);

			if (Error < 0 && Error != -EEXIST) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to create target directory `%s': %s.\n", SWAPFILE, Heap[1].Ptr, strerror(-Error));
				ExitCode = SwapfileCloseFile__(AT_FDCWD, TRONDHEIM_EXIT_FAILURE);
				continue;
			}
		}

		DirFd = BifrostOpen(&Heap[0], Heap[1].Ptr, O_RDONLY | O_DIRECTORY | O_NONBLOCK, 0);

		if (DirFd < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to open target directory `%s': %s.\n", SWAPFILE, Heap[1].Ptr, strerror(-DirFd));
			ExitCode = SwapfileCloseFile__(AT_FDCWD, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		Error = BifrostBasename(&Heap[1], Ptr[Index]);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to extract basename from filepath `%s': %s.\n", SWAPFILE, Ptr[Index], strerror(-Error));
			ExitCode = SwapfileCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		Renamed = 0;
		Error = SwapfilePrepTarget__(Heap, DirFd, Heap[1].Ptr, Ptr[Index], &Renamed, UserOpt);

		if (Error != TRONDHEIM_EXIT_SUCCESS) {
			ExitCode = SwapfileCloseFile__(DirFd, Error);
			continue;
		}

		File = BifrostOpenat(&Heap[0], DirFd, Heap[1].Ptr, O_WRONLY | O_CREAT | O_EXCL, S_IRUSR | S_IWUSR);

		if (File < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to create regular file `%s': %s.\n", SWAPFILE, Ptr[Index], strerror(-File));
			ExitCode = SwapfileCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		Error = SwapfileCreateSwapfile__(Heap, File, Ptr[Index], PageSize, UserOpt);
		(void)close(File);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to create swapfile `%s': %s.\n", SWAPFILE, Ptr[Index], strerror(-Error));
			ExitCode = SwapfileCloseFile__(DirFd, TRONDHEIM_EXIT_FAILURE);
			continue;
		}

		(void)close(DirFd);

		if (UserOpt.Verbose == 1) {
			if (Renamed == 1) {
				(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Created swapfile `%s' (Backup: `%s%s'), size = %zu MiB.\n", SWAPFILE, Ptr[Index], Ptr[Index], UserOpt.Backup.Arg, UserOpt.Size.Val / 1024 / 1024);
			}
			else {
				(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Created swapfile `%s', size = %zu MiB.\n", SWAPFILE, Ptr[Index], UserOpt.Size.Val / 1024 / 1024);
			}
		}
	}

	return ExitCode;
}

//+=============================================================================================================+
//| Main function / entry point for Swapfile.                                                                   |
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
int SwapfileMain(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[]) {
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
	struct SwapfileOpt UserOpt = { 0 };

	int Error = 0;
	unsigned long long int Parsed = 0;

	long int PageSize = sysconf(_SC_PAGESIZE);

	if (PageSize <= 0) {
		PageSize = 4096;
	}

	while (1) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), 0)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s'.\n", SWAPFILE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				if (strcmp(OptRes.Option, Argv[OptRes.OptInd__]) == 0) {
					(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s'.\n", SWAPFILE, OptRes.Option);
				}
				else {
					(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s' in `%s'.\n", SWAPFILE, OptRes.Option, Argv[OptRes.OptInd__]);
				}

				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No argument was specified with `%s'.\n", SWAPFILE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s' was specified with an unexpected argument `%s'.\n", SWAPFILE, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: API violation detected. Please file a bug report at `%s'.\n", SWAPFILE, TRONDHEIM_CONTACT);
				return TRONDHEIM_EXIT_FAILURE;
		}

		switch (OptRes.Ident) {
			case 'b':
				if (UserOpt.Backup.Opt == NULL || strcmp(UserOpt.Backup.Arg, OptRes.OptArg) == 0) {
					UserOpt.Backup.Opt = OptRes.Option;
					UserOpt.Backup.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s:%s' conflicts with previous directive `%s:%s'.\n", SWAPFILE, OptRes.Option, OptRes.OptArg, UserOpt.Backup.Opt, UserOpt.Backup.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'c':
				if (UserOpt.Interactive == NULL) {
					UserOpt.Clobber = OptRes.Option;
					break;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s' and `%s' are mutually exclusive options.\n", SWAPFILE, UserOpt.Interactive, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;

			case 'h':
				UserOpt.Help = 1;
				break;

			case 'i':
				if (UserOpt.Clobber == NULL) {
					UserOpt.Interactive = OptRes.Option;
					break;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s' and `%s' are mutually exclusive options.\n", SWAPFILE, UserOpt.Clobber, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;

			case 'P':
				if (UserOpt.Priority.Opt != NULL && strcmp(UserOpt.Priority.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s:%s' conflicts with previous directive `%s:%s'.\n", SWAPFILE, OptRes.Option, OptRes.OptArg, UserOpt.Priority.Opt, UserOpt.Priority.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = BifrostParseInt(OptRes.OptArg, &Parsed, 0, 32767, 10);

				if (Error == 0) {
					UserOpt.Priority.Opt = OptRes.Option;
					UserOpt.Priority.Arg = OptRes.OptArg;
					UserOpt.Priority.Val = (size_t)Parsed;
					break;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to parse directive `%s:%s': %s.\n", SWAPFILE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'p':
				UserOpt.Parent = 1;
				break;

			case 'S':
				UserOpt.Sparse = 1;
				break;

			case 's':
				if (UserOpt.Size.Opt != NULL && strcmp(UserOpt.Size.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s:%s' conflicts with previous directive `%s:%s'.\n", SWAPFILE, OptRes.Option, OptRes.OptArg, UserOpt.Size.Opt, UserOpt.Size.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = SwapfileParseSize__(&Parsed, OptRes.OptArg, strlen(OptRes.OptArg));

				if (Error == 0) {
					if (Parsed >= SWAPFILE_MIN_SIZE && ((long int)Parsed / PageSize) >= 10) {
						UserOpt.Size.Opt = OptRes.Option;
						UserOpt.Size.Arg = OptRes.OptArg;
						UserOpt.Size.Val = (size_t)Parsed;
						break;
					}

					Error = -ERANGE;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to parse directive `%s:%s': %s.\n", SWAPFILE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'V':
				UserOpt.Info = 1;
				break;

			case 'v':
				UserOpt.Verbose = 1;
				break;

			default:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unhandled option `%s'. Please file a bug report at `%s'.\n", SWAPFILE, OptRes.Option, TRONDHEIM_CONTACT);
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

	if (OptRes.PosLen == 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No FILE argument was specified.\n", SWAPFILE);
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Size.Arg == NULL) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: The `--size' option was not specified.\n", SWAPFILE);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return Swapfile__(Heap, OptRes.PosArg, OptRes.PosLen, PageSize, UserOpt);
}
