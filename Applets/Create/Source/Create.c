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

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <string.h>
#include <sys/stat.h>

#if defined(_WIN32)
	#if !defined(WIN32_LEAN_AND_MEAN)
		#define WIN32_LEAN_AND_MEAN (1)
	#endif
	#include <windows.h>
#else
	#include <sys/sysmacros.h>
#endif

#include "Create.h"

//+=============================================================================================================+
//| --filetype flags.                                                                                           |
//+=============================================================================================================+
enum { FT_BLOCKDEV, FT_CHARDEV, FT_DIRECTORY, FT_FIFO, FT_HARDLINK, FT_REGULAR, FT_SYMLINK };

//+=============================================================================================================+
//| Parse --device-number argument.                                                                             |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * UserOpt:                                                                                                  |
//|   The structure containing the user specified options. UserOpt must be passed in as a non-NULL pointer.     |
//|                                                                                                             |
//| * Parsed:                                                                                                   |
//|   The integer to store the parsed digits into. Parsed must be passed in as a non-NULL pointer.              |
//|                                                                                                             |
//| * Ptr:                                                                                                      |
//|   The argument to parse. Ptr must be passed in as a non-NULL pointer to a modifiable, NULL terminated       |
//|   string.                                                                                                   |
//|                                                                                                             |
//| * Len:                                                                                                      |
//|   The amount of bytes to parse in Ptr.                                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int CreateParseDevice__(struct CreateOpt *UserOpt, uintmax_t *Parsed, char *Ptr, size_t Len) {
	struct BifrostToken Token = { 0 }; int Error = -EINVAL;

	if (BifrostSplit(&Token, Ptr, Len, ",") == 0) {
		char Tmp = Token.Ptr[Token.Len]; Token.Ptr[Token.Len] = '\0', Error = BifrostParseInt(Token.Ptr, Parsed, 0, UINT_MAX, 10), Token.Ptr[Token.Len] = Tmp;

		if (Error == 0) {
			UserOpt->Device.Major = (unsigned int)*Parsed;

			if (BifrostSplit(&Token, Ptr, Len, ",") == 0) {
				Tmp = Token.Ptr[Token.Len], Token.Ptr[Token.Len] = '\0', Error = BifrostParseInt(Token.Ptr, Parsed, 0, UINT_MAX, 10), Token.Ptr[Token.Len] = Tmp;

				if (Error == 0 && BifrostSplit(&Token, Ptr, Len, ",") < 0) {
					UserOpt->Device.Minor = (unsigned int)*Parsed;
					return 0;
				}
			}
		}
	}

	return (Error < 0) ? Error : -EINVAL;
}

//+=============================================================================================================+
//| Parse --owner argument.                                                                                     |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * UserOpt:                                                                                                  |
//|   The structure containing the user specified options. UserOpt must be passed in as a non-NULL pointer.     |
//|                                                                                                             |
//| * Parsed:                                                                                                   |
//|   The integer to store the parsed digits into. Parsed must be passed in as a non-NULL pointer.              |
//|                                                                                                             |
//| * Ptr:                                                                                                      |
//|   The argument to parse. Ptr must be passed in as a non-NULL pointer to a modifiable, NULL terminated       |
//|   string.                                                                                                   |
//|                                                                                                             |
//| * Len:                                                                                                      |
//|   The amount of bytes to parse in Ptr.                                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int CreateParseOwner__(struct CreateOpt *UserOpt, uintmax_t *Parsed, char *Ptr, size_t Len) {
	struct BifrostToken Token = { 0 }; int Error = -EINVAL;

	if (BifrostSplit(&Token, Ptr, Len, ":") == 0) {
		char Tmp = Token.Ptr[Token.Len]; Token.Ptr[Token.Len] = '\0', Error = BifrostParseInt(Token.Ptr, Parsed, 0, UINT_MAX, 10), Token.Ptr[Token.Len] = Tmp;

		if (Error == 0) {
			UserOpt->Owner.Uid = (unsigned int)*Parsed;

			if (BifrostSplit(&Token, Ptr, Len, ":") == 0) {
				Tmp = Token.Ptr[Token.Len], Token.Ptr[Token.Len] = '\0', Error = BifrostParseInt(Token.Ptr, Parsed, 0, UINT_MAX, 10), Token.Ptr[Token.Len] = Tmp;

				if (Error == 0 && BifrostSplit(&Token, Ptr, Len, ":") < 0) {
					UserOpt->Owner.Gid = (unsigned int)*Parsed;
					return 0;
				}
			}
		}
	}

	return (Error < 0) ? Error : -EINVAL;
}

//+=============================================================================================================+
//| Parse --filetype argument.                                                                                  |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Parsed:                                                                                                   |
//|   The integer to store the parsed digits into. Parsed must be passed in as a non-NULL pointer.              |
//|                                                                                                             |
//| * Ptr:                                                                                                      |
//|   The argument to parse. Ptr must be passed in as a non-NULL pointer to a modifiable, NULL terminated       |
//|   string.                                                                                                   |
//|                                                                                                             |
//| * Len:                                                                                                      |
//|   The amount of bytes to parse in Ptr.                                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int CreateParseType__(uintmax_t *Parsed, char *Ptr, size_t Len) {
	struct { const char *Arg; size_t Val; } Map[] = {
		{
			.Arg = "block",
			.Val = FT_BLOCKDEV,
		},
		{
			.Arg = "char",
			.Val = FT_CHARDEV,
		},
		{
			.Arg = "directory",
			.Val = FT_DIRECTORY,
		},
		{
			.Arg = "fifo",
			.Val = FT_FIFO,
		},
		{
			.Arg = "hardlink",
			.Val = FT_HARDLINK,
		},
		{
			.Arg = "regular",
			.Val = FT_REGULAR,
		},
		{
			.Arg = "symlink",
			.Val = FT_SYMLINK,
		},
	};

	for (size_t Index = 0; Index < sizeof(Map) / sizeof(Map[0]); Index += 1) {
		if (Len == strlen(Map[Index].Arg) && memcmp(Ptr, Map[Index].Arg, Len) == 0) {
			*Parsed = Map[Index].Val;
			return 0;
		}
	}

	return -EINVAL;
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
//|   The filepath of the file to process. Path must be passed in as a non-NULL pointer to a non-empty, NUL     |
//|   terminated string.                                                                                        |
//|                                                                                                             |
//| * Stat:                                                                                                     |
//|   The stat structure to store information about the specified file information into. Stat must be passed    |
//|   in as a non-NULL pointer.                                                                                 |
//|                                                                                                             |
//| * Renamed:                                                                                                  |
//|   The integer to use in tracking the creation of backup files. Renamed must be passed in as a non-NULL      |
//|   pointer.                                                                                                  |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing the user specified options. UserOpt must be passed in as a non-NULL pointer.     |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int CreateClobber__(struct BifrostHeap *Heap, const char *Path, struct stat *Stat, int *Renamed, struct CreateOpt *UserOpt) {
#if defined(_WIN32)
	int Error = stat(Path, Stat);
#else
	int Error = lstat(Path, Stat);
#endif

	if (Error < 0) {
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt->Interactive != NULL) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Do you want to overwrite '%s'? ", CREATE, Path), Error = BifrostRead((Heap->Len = 0, Heap), 0, STDIN_FILENO, BIFROST_IO_READLINE);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Not replacing '%s'. Failed to read from the standard input: %s.\n", CREATE, Path, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (Heap->Len != 1 && (Heap->Len != 2 || BifrostToLower(Heap->Ptr[0]) != 'y')) {
			if (UserOpt->Verbose == 1) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Not replacing '%s'.\n", CREATE, Path);
			}

			return TRONDHEIM_EXIT_USERERR;
		}
	}

	if (UserOpt->Backup.Opt != NULL) {
		Error = BifrostHeapAppend((Heap->Len = 0, Heap), "%s%s", Path, UserOpt->Backup.Arg);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to construct '%s' backup filepath: %s.\n", CREATE, Path, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (rename(Path, Heap->Ptr) < 0) {
			if (errno == ENOENT) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to rename '%s' to '%s%s': Race condition detected.\n", CREATE, Path, Path, UserOpt->Backup.Arg);
				return TRONDHEIM_EXIT_RACEERR;
			}
			else {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to rename '%s' to '%s%s': %s.\n", CREATE, Path, Path, UserOpt->Backup.Arg, strerror(errno));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}

		*Renamed = 1;
	}

	if (UserOpt->Backup.Opt == NULL && (UserOpt->Interactive != NULL || UserOpt->Clobber != NULL)) {
		Error = ((((Stat->st_mode & S_IFMT) == S_IFDIR) ? rmdir(Path) : unlink(Path)) < 0) ? -errno : 0;

		if (Error < 0) {
			if (Error == -ENOENT || Error == -EISDIR || Error == -ENOTDIR) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to overwrite '%s': Race condition detected.\n", CREATE, Path);
				return TRONDHEIM_EXIT_RACEERR;
			}
			else {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to overwrite '%s': %s.\n", CREATE, Path, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}
	}

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Creates a new filesystem node of the specified type.                                                        |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as a non-NULL pointer and Heap->Cap must be    |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Path:                                                                                                     |
//|   The filepath of the file to create. Path must be passed in as a non-NULL pointer to a non-empty, NUL      |
//|   terminated string.                                                                                        |
//|                                                                                                             |
//| * Stat:                                                                                                     |
//|   The stat structure to store information about the specified file information into. Stat must be passed    |
//|   in as a non-NULL pointer.                                                                                 |
//|                                                                                                             |
//| * Renamed:                                                                                                  |
//|   The integer to use in tracking the creation of backup files. Renamed must be passed in as a non-NULL      |
//|   pointer.                                                                                                  |
//|                                                                                                             |
//| * Type:                                                                                                     |
//|   The string in which to store the filetype of the newly created file. Type must be passed in as a          |
//|   non-NULL pointer.                                                                                         |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing the user specified options. UserOpt must be passed in as a non-NULL pointer.     |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int CreateFile__(struct BifrostHeap *Heap, const char *Path, struct stat *Stat, int *Renamed, const char **Type, struct CreateOpt *UserOpt) {
	int Error = CreateClobber__(Heap, Path, Stat, Renamed, UserOpt);

	if (Error != TRONDHEIM_EXIT_SUCCESS) {
		return Error;
	}

	if (UserOpt->Parent == 1) {
		Error = (int)BifrostCreateDirname(Heap, Path, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH);

		if (Error < 0 && Error != -EEXIST) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to create target directory for '%s': %s.\n", CREATE, Path, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	switch (UserOpt->Type.Val) {
		case FT_BLOCKDEV:
		#if defined(_WIN32)
			Error = -ENOSYS;
		#else
			Error = (mknod(Path, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH | S_IFBLK, makedev(UserOpt->Device.Major, UserOpt->Device.Minor)) < 0) ? -errno : 0;
		#endif
			*Type = "block device file";
			break;

		case FT_CHARDEV:
		#if defined(_WIN32)
			Error = -ENOSYS;
		#else
			Error = (mknod(Path, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH | S_IFCHR, makedev(UserOpt->Device.Major, UserOpt->Device.Minor)) < 0) ? -errno : 0;
		#endif
			*Type = "character device file";
			break;

		case FT_DIRECTORY:
		#if defined(_WIN32)
			Error = (mkdir(Path) < 0) ? -errno : 0;
		#else
			Error = (mkdir(Path, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH) < 0) ? -errno : 0;
		#endif
			*Type = "directory";
			break;

		case FT_FIFO:
		#if defined(_WIN32)
			Error = -ENOSYS;
		#else
			Error = (mknod(Path, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH | S_IFIFO, 0) < 0) ? -errno : 0;
		#endif
			*Type = "named pipe";
			break;

		case FT_SYMLINK:
		#if defined(_WIN32)
			Error = -ENOSYS;
		#else
			Error = (symlink(UserOpt->Target.Arg, Path) < 0) ? -errno : 0;
		#endif
			*Type = "symbolic link";
			break;

		case FT_HARDLINK:
		#if defined(_WIN32)
			Error = (CreateHardLinkA(Path, UserOpt->Target.Arg, NULL) == 0) ? -BifrostMapError(GetLastError()) : 0;
		#else
			Error = (link(UserOpt->Target.Arg, Path) < 0) ? -errno : 0;
		#endif
			*Type = "hard link";
			break;

		case FT_REGULAR:
			Error = open(Path, O_WRONLY | O_MSLOP | O_CREAT | O_TRUNC | O_EXCL, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH), Error = (Error < 0) ? -errno : ((void)close(Error), 0);
			*Type = "regular file";
			break;
	}

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to create %s '%s': %s.\n", CREATE, *Type, Path, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt->Owner.Opt != NULL) {
	#if defined(_WIN32)
		// Unreachable.
	#else
		if (lchown(Path, (uid_t)UserOpt->Owner.Uid, (gid_t)UserOpt->Owner.Gid) < 0) {
			if (errno == ENOENT) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to set file owner '%s' for %s '%s': Race condition detected.\n", CREATE, UserOpt->Owner.Arg, *Type, Path);
				return TRONDHEIM_EXIT_RACEERR;
			}
			else {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to set file owner '%s' for %s '%s': %s.\n", CREATE, UserOpt->Owner.Arg, *Type, Path, strerror(errno));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}
	#endif
	}

	if (UserOpt->Mode.Opt != NULL) {
	#if defined(_WIN32)
		// Unreachable.
	#else
		if (fchmodat(AT_FDCWD, Path, (mode_t)UserOpt->Mode.Val, AT_SYMLINK_NOFOLLOW) < 0) {
			if (errno == ENOENT) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to set mode '%s' for %s '%s': Race condition detected.\n", CREATE, UserOpt->Mode.Arg, *Type, Path);
				return TRONDHEIM_EXIT_RACEERR;
			}
			else {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to set mode '%s' for %s '%s': %s.\n", CREATE, UserOpt->Mode.Arg, *Type, Path, strerror(errno));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}
	#endif
	}

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Creates a new filesystem node of the specified type.                                                        |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as a non-NULL pointer and Heap->Cap must be    |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Ptr:                                                                                                      |
//|   The array containing the files to create. Ptr must be passed in as a non-NULL pointer, to an array        |
//|   of NUL terminated strings.                                                                                |
//|                                                                                                             |
//| * Len:                                                                                                      |
//|   The total number of objects stored in Ptr.                                                                |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Create__(struct BifrostHeap *Heap, char *Ptr[], size_t Len, struct CreateOpt UserOpt) {
	if (UserOpt.Type.Opt == NULL) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: The '--filetype' option was not specified.\n", CREATE);
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (BIFROST_OS_WINDOWS == 1) {
		if (UserOpt.Type.Val == FT_BLOCKDEV || UserOpt.Type.Val == FT_CHARDEV || UserOpt.Type.Val == FT_FIFO || UserOpt.Type.Val == FT_SYMLINK) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: The '%s:%s' directive is not supported on Windows.\n", CREATE, UserOpt.Type.Opt, UserOpt.Type.Arg);
			return TRONDHEIM_EXIT_HOSTERR;
		}

		if (UserOpt.Mode.Opt != NULL) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: The '%s' option is not supported on Windows.\n", CREATE, UserOpt.Mode.Opt);
			return TRONDHEIM_EXIT_HOSTERR;
		}

		if (UserOpt.Owner.Opt != NULL) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: The '%s' option is not supported on Windows.\n", CREATE, UserOpt.Owner.Opt);
			return TRONDHEIM_EXIT_HOSTERR;
		}
	}

	if (UserOpt.Type.Val == FT_BLOCKDEV || UserOpt.Type.Val == FT_CHARDEV) {
		if (UserOpt.Device.Opt == NULL) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: The '%s:%s' directive requires the '--device-number' option to be specified.\n", CREATE, UserOpt.Type.Opt, UserOpt.Type.Arg);
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (Len > 1) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unexpected argument '%s'. The '%s:%s' directive can only be specified with a single FILE.\n", CREATE, Ptr[1], UserOpt.Type.Opt, UserOpt.Type.Arg);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}
	else {
		if (UserOpt.Device.Opt != NULL) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: The '%s' option cannot be specified with the '%s:%s' directive.\n", CREATE, UserOpt.Device.Opt, UserOpt.Type.Opt, UserOpt.Type.Arg);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	if (UserOpt.Type.Val == FT_HARDLINK || UserOpt.Type.Val == FT_SYMLINK) {
		if (UserOpt.Target.Opt == NULL) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: The '%s:%s' directive requires the '--target' option to be specified.\n", CREATE, UserOpt.Type.Opt, UserOpt.Type.Arg);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}
	else {
		if (UserOpt.Target.Opt != NULL) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: The '%s' option cannot be specified with the '%s:%s' directive.\n", CREATE, UserOpt.Target.Opt, UserOpt.Type.Opt, UserOpt.Type.Arg);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	struct stat Stat = { 0 }; const char *Path = NULL; const char *Type = NULL; int Error = 0; int Renamed = 0; int ExitCode = TRONDHEIM_EXIT_SUCCESS;

	for (size_t Index = 0; Index < Len; Index += 1) {
		Path = Ptr[Index], Error = CreateFile__(Heap, Path, &Stat, (Renamed = 0, &Renamed), &Type, &UserOpt);

		if (Error != TRONDHEIM_EXIT_SUCCESS) {
			ExitCode = Error;
			continue;
		}

		if (UserOpt.Verbose == 1) {
			if (Renamed == 1) {
				(void)BifrostHeapWrite(Heap, STDOUT_FILENO, 0, "%s: Created %s '%s' (Backup: '%s%s').\n", CREATE, Type, Path, Path, UserOpt.Backup.Arg);
			}
			else {
				(void)BifrostHeapWrite(Heap, STDOUT_FILENO, 0, "%s: Created %s '%s'.\n", CREATE, Type, Path);
			}
		}
	}

	return ExitCode;
}

//+=============================================================================================================+
//| Main function / entry point for Create.                                                                     |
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
int CreateMain(struct BifrostHeap *Heap, int Argc, char *Argv[]) {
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
			.LngOpt = "--device-number",
			.ShtOpt = "-d",
			.Ident  = 'd',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--filetype",
			.ShtOpt = "-f",
			.Ident  = 'f',
			.HasArg = APOLLO_ARG_REQUIRED,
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
			.LngOpt = "--mode",
			.ShtOpt = "-m",
			.Ident  = 'm',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--owner",
			.ShtOpt = "-o",
			.Ident  = 'o',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--parent",
			.ShtOpt = "-p",
			.Ident  = 'p',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--target",
			.ShtOpt = "-t",
			.Ident  = 't',
			.HasArg = APOLLO_ARG_REQUIRED,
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

	struct CreateOpt UserOpt = { 0 };

	for (uintmax_t Parsed = 0; /* ( x _ x ) */; /* ( x _ x) */) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), 0)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unrecognized option '%s'.\n", CREATE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Invalid option -- '%s'.\n", CREATE, &OptRes.Option[1]);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: An argument is required for '%s' but none was supplied.\n", CREATE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: '%s' does not accept any arguments but '%s' was supplied.\n", CREATE, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Fatal error: API precondition violation detected.\n", CREATE);
				return TRONDHEIM_EXIT_FAILURE;
		}

		switch (OptRes.Ident) {
			case 'b':
				if (UserOpt.Backup.Opt == NULL || strcmp(UserOpt.Backup.Arg, OptRes.OptArg) == 0) {
					UserOpt.Backup.Opt = OptRes.Option, UserOpt.Backup.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", CREATE, OptRes.Option, OptRes.OptArg, UserOpt.Backup.Opt, UserOpt.Backup.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'c':
				if (UserOpt.Interactive == NULL) {
					UserOpt.Clobber = OptRes.Option;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s' and '%s' are mutually exclusive options.\n", CREATE, UserOpt.Interactive, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;

			case 'd':
				if (UserOpt.Device.Opt != NULL && strcmp(UserOpt.Device.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", CREATE, OptRes.Option, OptRes.OptArg, UserOpt.Device.Opt, UserOpt.Device.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = CreateParseDevice__(&UserOpt, &Parsed, OptRes.OptArg, strlen(OptRes.OptArg));

				if (Error == 0) {
					UserOpt.Device.Opt = OptRes.Option, UserOpt.Device.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", CREATE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'f':
				if (UserOpt.Type.Opt != NULL && strcmp(UserOpt.Type.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", CREATE, OptRes.Option, OptRes.OptArg, UserOpt.Type.Opt, UserOpt.Type.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = CreateParseType__(&Parsed, OptRes.OptArg, strlen(OptRes.OptArg));

				if (Error == 0) {
					UserOpt.Type.Opt = OptRes.Option, UserOpt.Type.Arg = OptRes.OptArg, UserOpt.Type.Val = (size_t)Parsed;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", CREATE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'h':
				UserOpt.Help = 1;
				break;

			case 'i':
				if (UserOpt.Clobber == NULL) {
					UserOpt.Interactive = OptRes.Option;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s' and '%s' are mutually exclusive options.\n", CREATE, UserOpt.Clobber, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;

			case 'm':
				if (UserOpt.Mode.Opt != NULL && strcmp(UserOpt.Mode.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", CREATE, OptRes.Option, OptRes.OptArg, UserOpt.Mode.Opt, UserOpt.Mode.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = BifrostParseInt(OptRes.OptArg, &Parsed, 0, 07777, 8);

				if (Error == 0) {
					UserOpt.Mode.Opt = OptRes.Option, UserOpt.Mode.Arg = OptRes.OptArg, UserOpt.Mode.Val = (size_t)Parsed;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", CREATE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'o':
				if (UserOpt.Owner.Opt != NULL && strcmp(UserOpt.Owner.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", CREATE, OptRes.Option, OptRes.OptArg, UserOpt.Owner.Opt, UserOpt.Owner.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = CreateParseOwner__(&UserOpt, &Parsed, OptRes.OptArg, strlen(OptRes.OptArg));

				if (Error == 0) {
					UserOpt.Owner.Opt = OptRes.Option, UserOpt.Owner.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", CREATE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'p':
				UserOpt.Parent = 1;
				break;

			case 't':
				if (UserOpt.Target.Opt == NULL || strcmp(UserOpt.Target.Arg, OptRes.OptArg) == 0) {
					UserOpt.Target.Opt = OptRes.Option, UserOpt.Target.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", CREATE, OptRes.Option, OptRes.OptArg, UserOpt.Target.Opt, UserOpt.Target.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'V':
				UserOpt.Info = 1;
				break;

			case 'v':
				UserOpt.Verbose = 1;
				break;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Fatal error: Unhandled registered option '%s'.\n", CREATE, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;
		}
	}

ResumeFunction:
	if (UserOpt.Help == 1) {
		(void)BifrostWrite(CreateHelp, sizeof(CreateHelp) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Info == 1) {
		(void)BifrostWrite(CreateInfo, sizeof(CreateInfo) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (OptRes.PosLen == 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: No FILE argument was specified.\n", CREATE);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return Create__(Heap, OptRes.PosArg, OptRes.PosLen, UserOpt);
}
