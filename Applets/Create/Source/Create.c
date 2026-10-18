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
#include <sys/sysmacros.h>

#include "Create.h"

//+=============================================================================================================+
//| --filetype flags.                                                                                           |
//+=============================================================================================================+
#if 1
	//+=====================================================================================================+
	//| Block device file.                                                                                  |
	//+=====================================================================================================+
	#define CREATE_FT_BLOCKDEV (1)

	//+=====================================================================================================+
	//| Character device file.                                                                              |
	//+=====================================================================================================+
	#define CREATE_FT_CHARDEV (2)

	//+=====================================================================================================+
	//| Directory.                                                                                          |
	//+=====================================================================================================+
	#define CREATE_FT_DIRECTORY (3)

	//+=====================================================================================================+
	//| Named pipe.                                                                                         |
	//+=====================================================================================================+
	#define CREATE_FT_FIFO (4)

	//+=====================================================================================================+
	//| Hardlink.                                                                                           |
	//+=====================================================================================================+
	#define CREATE_FT_HARDLINK (5)

	//+=====================================================================================================+
	//| Symbolic link.                                                                                      |
	//+=====================================================================================================+
	#define CREATE_FT_REGULAR (6)

	//+=====================================================================================================+
	//| Regular file.                                                                                       |
	//+=====================================================================================================+
	#define CREATE_FT_SYMLINK (7)
#endif

//+=============================================================================================================+
//| Parse --device-number argument.                                                                             |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - UserOpt:                                                                                                  |
//|   The structure containing the user specified options. UserOpt must be passed in as a non-NULL pointer.     |
//|                                                                                                             |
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
//| Parse --filetype argument.                                                                                  |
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
static int CreateParseType__(uintmax_t *Parsed, char *Ptr, size_t Len) {
	struct { const char *Arg; size_t Val; } Map[] = {
		{
			.Arg = "block",
			.Val = CREATE_FT_BLOCKDEV,
		},
		{
			.Arg = "char",
			.Val = CREATE_FT_CHARDEV,
		},
		{
			.Arg = "directory",
			.Val = CREATE_FT_DIRECTORY,
		},
		{
			.Arg = "fifo",
			.Val = CREATE_FT_FIFO,
		},
		{
			.Arg = "hardlink",
			.Val = CREATE_FT_HARDLINK,
		},
		{
			.Arg = "regular",
			.Val = CREATE_FT_REGULAR,
		},
		{
			.Arg = "symlink",
			.Val = CREATE_FT_SYMLINK,
		},
	};

	for (size_t Index = 0; Index < sizeof(Map) / sizeof(Map[0]); Index += 1) {
		if (Len == strlen(Map[Index].Arg) && memcmp(Ptr, Map[Index].Arg, Len) == 0) {
			return *Parsed = Map[Index].Val, 0;
		}
	}

	return -EINVAL;
}

//+=============================================================================================================+
//| Parse --owner argument.                                                                                     |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - UserOpt:                                                                                                  |
//|   The structure containing the user specified options. UserOpt must be passed in as a non-NULL pointer.     |
//|                                                                                                             |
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
//| Remove or backup an existing target file.                                                                   |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stack:                                                                                                    |
//|   The memory to use in this function. Stack must be passed in as an array of BifrostHeap structures in      |
//|   which the following are conserved: Stack[..] must be non-NULL, Stack[..].Cap must be 0 or < PTRDIFF_MAX   |
//|   and Stack[..].Ptr must be freed by the caller.                                                            |
//|                                                                                                             |
//| - DirFd:                                                                                                    |
//|   The file descriptor of the target directory. DirFd must refer to a valid file descriptor opened with      |
//|   the relevant open flags. DirFd must be closed by the caller.                                              |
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
static int CreateClobber__(struct BifrostHeap Stack[], int DirFd, const char *Path, int *Renamed, struct CreateOpt UserOpt) {
	int Error = BifrostBasename(&Stack[1], Path);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to extract '%s' basename: %s.\n", CREATE, Path, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Interactive == NULL && UserOpt.Backup.Opt == NULL && UserOpt.Clobber == NULL) {
		return TRONDHEIM_EXIT_SUCCESS;
	}

	struct stat Stat = { 0 };

	if (fstatat(DirFd, Stack[1].Ptr, &Stat, AT_SYMLINK_NOFOLLOW) < 0) {
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Interactive != NULL) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Do you want to overwrite '%s'? ", CREATE, Path), Error = BifrostRead((Stack[0].Len = 0, &Stack[0]), 0, STDIN_FILENO, BIFROST_IO_READLINE);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Not replacing '%s'. Failed to read from the standard input: %s.\n", CREATE, Path, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (Stack[0].Len != 1 && (Stack[0].Len != 2 || BifrostToLower(Stack[0].Ptr[0]) != 'y')) {
			if (UserOpt.Verbose == 1) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Not replacing '%s'.\n", CREATE, Path);
			}

			return TRONDHEIM_EXIT_USERERR;
		}
	}

	if (UserOpt.Backup.Opt != NULL) {
		Error = BifrostHeapAppend((Stack[0].Len = 0, &Stack[0]), "%s%s", Stack[1].Ptr, UserOpt.Backup.Arg);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to construct '%s' backup filepath: %s.\n", CREATE, Path, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (renameat(DirFd, Stack[1].Ptr, DirFd, Stack[0].Ptr) < 0) {
			if (errno == ENOENT) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to rename '%s' to '%s%s': Race condition detected.\n", CREATE, Path, Path, UserOpt.Backup.Arg);
				return TRONDHEIM_EXIT_RACEERR;
			}
			else {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to rename '%s' to '%s%s': %s.\n", CREATE, Path, Path, UserOpt.Backup.Arg, strerror(errno));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}

		return *Renamed = 1, TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Interactive != NULL || UserOpt.Clobber != NULL) {
		if (unlinkat(DirFd, Stack[1].Ptr, ((Stat.st_mode & S_IFMT) == S_IFDIR) ? AT_REMOVEDIR : 0) < 0) {
			if (errno == ENOENT || errno == EISDIR || errno == ENOTDIR) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to overwrite '%s': Race condition detected.\n", CREATE, Path);
				return TRONDHEIM_EXIT_FAILURE;
			}
			else {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to overwrite '%s': %s.\n", CREATE, Path, strerror(errno));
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
//| - Stack:                                                                                                    |
//|   The memory to use in this function. Stack must be passed in as an array of BifrostHeap structures in      |
//|   which the following are conserved: Stack[..] must be non-NULL, Stack[..].Cap must be 0 or < PTRDIFF_MAX   |
//|   and Stack[..].Ptr must be freed by the caller.                                                            |
//|                                                                                                             |
//| - DirFd:                                                                                                    |
//|   The file descriptor of the target directory. DirFd must refer to a valid file descriptor opened with      |
//|   the relevant open flags. DirFd must be closed by the caller.                                              |
//|                                                                                                             |
//| - Path:                                                                                                     |
//|   The filepath of the file to create. Path must be passed in as a non-NULL pointer to a non-empty NUL       |
//|   terminated string.                                                                                        |
//|                                                                                                             |
//| - Renamed:                                                                                                  |
//|   The integer to use in tracking backup file creation. Renamed must be passed in as a non-NULL pointer.     |
//|                                                                                                             |
//| - Type:                                                                                                     |
//|   The string in which to store the filetype of the newly created file. Type must be passed in as a          |
//|   non-NULL pointer.                                                                                         |
//|                                                                                                             |
//| - UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int CreateFile__(struct BifrostHeap Stack[], int DirFd, const char *Path, int *Renamed, const char **Type, struct CreateOpt UserOpt) {
	int Error = CreateClobber__(Stack, DirFd, Path, Renamed, UserOpt);

	if (Error != TRONDHEIM_EXIT_SUCCESS) {
		return Error;
	}

	switch (UserOpt.Type.Val) {
		case CREATE_FT_BLOCKDEV:
			Error = (mknodat(DirFd, Stack[1].Ptr, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH | S_IFBLK, makedev(UserOpt.Device.Major, UserOpt.Device.Minor)) < 0) ? -errno : 0;
			*Type = "block device file";
			break;

		case CREATE_FT_CHARDEV:
			Error = (mknodat(DirFd, Stack[1].Ptr, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH | S_IFCHR, makedev(UserOpt.Device.Major, UserOpt.Device.Minor)) < 0) ? -errno : 0;
			*Type = "character device file";
			break;

		case CREATE_FT_DIRECTORY:
			Error = (mkdirat(DirFd, Stack[1].Ptr, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH) < 0) ? -errno : 0;
			*Type = "directory";
			break;

		case CREATE_FT_FIFO:
			Error = (mknodat(DirFd, Stack[1].Ptr, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH | S_IFIFO, 0) < 0) ? -errno : 0;
			*Type = "named pipe";
			break;

		case CREATE_FT_SYMLINK:
			Error = (symlinkat(UserOpt.Target.Arg, DirFd, Stack[1].Ptr) < 0) ? -errno : 0;
			*Type = "symbolic link";
			break;

		case CREATE_FT_HARDLINK:
			Error = (linkat(AT_FDCWD, UserOpt.Target.Arg, DirFd, Stack[1].Ptr, 0) < 0) ? -errno : 0;
			*Type = "hard link";
			break;

		case CREATE_FT_REGULAR:
			Error = openat(DirFd, Stack[1].Ptr, O_WRONLY | O_CREAT | O_EXCL, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH), Error = (Error < 0) ? -errno : ((void)close(Error), 0);
			*Type = "regular file";
			break;
	}

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to create %s '%s': %s.\n", CREATE, *Type, Path, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Owner.Opt != NULL) {
		if (fchownat(DirFd, Stack[1].Ptr, (uid_t)UserOpt.Owner.Uid, (gid_t)UserOpt.Owner.Gid, AT_SYMLINK_NOFOLLOW) < 0) {
			if (errno == ENOENT) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to set file owner '%s' for %s '%s': Race condition detected.\n", CREATE, UserOpt.Owner.Arg, *Type, Path);
				return TRONDHEIM_EXIT_RACEERR;
			}
			else {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to set file owner '%s' for %s '%s': %s.\n", CREATE, UserOpt.Owner.Arg, *Type, Path, strerror(errno));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}
	}

	if (UserOpt.Mode.Opt != NULL) {
		if (fchmodat(DirFd, Stack[1].Ptr, (mode_t)UserOpt.Mode.Val, AT_SYMLINK_NOFOLLOW) < 0) {
			if (errno == ENOENT) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to set mode '%s' for %s '%s': Race condition detected.\n", CREATE, UserOpt.Mode.Arg, *Type, Path);
				return TRONDHEIM_EXIT_RACEERR;
			}
			else {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to set mode '%s' for %s '%s': %s.\n", CREATE, UserOpt.Mode.Arg, *Type, Path, strerror(errno));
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
//| - Stack:                                                                                                    |
//|   The memory to use in this function. Stack must be passed in as an array of BifrostHeap structures in      |
//|   which the following are conserved: Stack[..] must be non-NULL, Stack[..].Cap must be 0 or < PTRDIFF_MAX   |
//|   and Stack[..].Ptr must be freed by the caller.                                                            |
//|                                                                                                             |
//| - Ptr:                                                                                                      |
//|   The array containing the files to create. Ptr must be passed in as a non-NULL pointer, to an array        |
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
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Create__(struct BifrostHeap Stack[], char *Ptr[], size_t Len, struct CreateOpt UserOpt) {
	if (UserOpt.Type.Opt == NULL) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: The '--filetype' option was not specified.\n", CREATE);
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Type.Val == CREATE_FT_BLOCKDEV || UserOpt.Type.Val == CREATE_FT_CHARDEV) {
		if (UserOpt.Device.Opt == NULL) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: The '%s:%s' directive requires the '--device-number' option to be specified.\n", CREATE, UserOpt.Type.Opt, UserOpt.Type.Arg);
			return TRONDHEIM_EXIT_FAILURE;
		}

		if (Len > 1) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Unexpected argument '%s'. The '%s:%s' directive can only be specified with a single FILE.\n", CREATE, Ptr[1], UserOpt.Type.Opt, UserOpt.Type.Arg);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}
	else {
		if (UserOpt.Device.Opt != NULL) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: The '%s' option cannot be specified with the '%s:%s' directive.\n", CREATE, UserOpt.Device.Opt, UserOpt.Type.Opt, UserOpt.Type.Arg);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	if (UserOpt.Type.Val == CREATE_FT_HARDLINK || UserOpt.Type.Val == CREATE_FT_SYMLINK) {
		if (UserOpt.Target.Opt == NULL) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: The '%s:%s' directive requires the '--target' option to be specified.\n", CREATE, UserOpt.Type.Opt, UserOpt.Type.Arg);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}
	else {
		if (UserOpt.Target.Opt != NULL) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: The '%s' option cannot be specified with the '%s:%s' directive.\n", CREATE, UserOpt.Target.Opt, UserOpt.Type.Opt, UserOpt.Type.Arg);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	const char *Path = NULL; const char *Type = NULL; int DirFd = 0; int Error = 0; int Renamed = 0; int ExitCode = TRONDHEIM_EXIT_SUCCESS;

	for (size_t Index = 0; Index < Len; Index += 1) {
		Error = BifrostDirname(&Stack[1], Path = Ptr[Index]);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to extract '%s' dirname: %s.\n", CREATE, Path, strerror(-Error));
			ExitCode = TRONDHEIM_EXIT_FAILURE; continue;
		}

		if (Stack[1].Ptr[Stack[1].Len - 1] == BIFROST_PATHSEP[0]) {
			Stack[1].Ptr[Stack[1].Len -= 1] = '\0';
		}

		if (UserOpt.Parent == 1) {
			Error = BifrostCreateDir(&Stack[0], Stack[1].Ptr, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH, BIFROST_PATH_CREATEALL);

			if (Error < 0 && Error != -EEXIST) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to create target directory '%s': %s.\n", CREATE, Stack[1].Ptr, strerror(-Error));
				ExitCode = TRONDHEIM_EXIT_FAILURE; continue;
			}
		}

		DirFd = BifrostOpen(&Stack[0], Stack[1].Ptr, O_RDONLY | O_DIRECTORY | O_NONBLOCK, 0, 0);

		if (DirFd < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to open target directory '%s': '%s'.\n", CREATE, Stack[1].Ptr, strerror(-DirFd));
			ExitCode = TRONDHEIM_EXIT_FAILURE; continue;
		}

		Error = CreateFile__(Stack, DirFd, Path, (Renamed = 0, &Renamed), &Type, UserOpt), close(DirFd);

		if (Error != TRONDHEIM_EXIT_SUCCESS) {
			ExitCode = Error; continue;
		}

		if (UserOpt.Verbose == 1) {
			if (Renamed == 1) {
				(void)BifrostHeapWrite(&Stack[0], STDOUT_FILENO, 0, "%s: Created %s '%s' (Backup: '%s%s').\n", CREATE, Type, Path, Path, UserOpt.Backup.Arg);
			}
			else {
				(void)BifrostHeapWrite(&Stack[0], STDOUT_FILENO, 0, "%s: Created %s '%s'.\n", CREATE, Type, Path);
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
int CreateMain(struct BifrostHeap Stack[], int Argc, char *Argv[]) {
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

	for (uintmax_t Parsed = 0; /* (* ~ *) */; /* ( * .*) */) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), 0)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Unrecognized option '%s'.\n", CREATE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Invalid option -- '%s'.\n", CREATE, &OptRes.Option[1]);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: An argument is required for '%s' but none was supplied.\n", CREATE, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: '%s' does not accept any arguments but '%s' was supplied.\n", CREATE, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Fatal error: API precondition violation detected.\n", CREATE);
				return TRONDHEIM_EXIT_FAILURE;
		}

		switch (OptRes.Ident) {
			case 'b':
				if (UserOpt.Backup.Opt == NULL || strcmp(UserOpt.Backup.Arg, OptRes.OptArg) == 0) {
					UserOpt.Backup.Opt = OptRes.Option, UserOpt.Backup.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", CREATE, OptRes.Option, OptRes.OptArg, UserOpt.Backup.Opt, UserOpt.Backup.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'c':
				if (UserOpt.Interactive == NULL) {
					UserOpt.Clobber = OptRes.Option;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s' and '%s' are mutually exclusive options.\n", CREATE, UserOpt.Interactive, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;

			case 'd':
				if (UserOpt.Device.Opt != NULL && strcmp(UserOpt.Device.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", CREATE, OptRes.Option, OptRes.OptArg, UserOpt.Device.Opt, UserOpt.Device.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = CreateParseDevice__(&UserOpt, &Parsed, OptRes.OptArg, strlen(OptRes.OptArg));

				if (Error == 0) {
					UserOpt.Device.Opt = OptRes.Option, UserOpt.Device.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", CREATE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'f':
				if (UserOpt.Type.Opt != NULL && strcmp(UserOpt.Type.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", CREATE, OptRes.Option, OptRes.OptArg, UserOpt.Type.Opt, UserOpt.Type.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = CreateParseType__(&Parsed, OptRes.OptArg, strlen(OptRes.OptArg));

				if (Error == 0) {
					UserOpt.Type.Opt = OptRes.Option, UserOpt.Type.Arg = OptRes.OptArg, UserOpt.Type.Val = (size_t)Parsed;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", CREATE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'h':
				UserOpt.Help = 1;
				break;

			case 'i':
				if (UserOpt.Clobber == NULL) {
					UserOpt.Interactive = OptRes.Option;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s' and '%s' are mutually exclusive options.\n", CREATE, UserOpt.Clobber, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;

			case 'm':
				if (UserOpt.Mode.Opt != NULL && strcmp(UserOpt.Mode.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", CREATE, OptRes.Option, OptRes.OptArg, UserOpt.Mode.Opt, UserOpt.Mode.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = BifrostParseInt(OptRes.OptArg, &Parsed, 0, 07777, 8);

				if (Error == 0) {
					UserOpt.Mode.Opt = OptRes.Option, UserOpt.Mode.Arg = OptRes.OptArg, UserOpt.Mode.Val = (size_t)Parsed;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", CREATE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'o':
				if (UserOpt.Owner.Opt != NULL && strcmp(UserOpt.Owner.Arg, OptRes.OptArg) != 0) {
					(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", CREATE, OptRes.Option, OptRes.OptArg, UserOpt.Owner.Opt, UserOpt.Owner.Arg);
					return TRONDHEIM_EXIT_FAILURE;
				}

				Error = CreateParseOwner__(&UserOpt, &Parsed, OptRes.OptArg, strlen(OptRes.OptArg));

				if (Error == 0) {
					UserOpt.Owner.Opt = OptRes.Option, UserOpt.Owner.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", CREATE, OptRes.Option, OptRes.OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;

			case 'p':
				UserOpt.Parent = 1;
				break;

			case 't':
				if (UserOpt.Target.Opt == NULL || strcmp(UserOpt.Target.Arg, OptRes.OptArg) == 0) {
					UserOpt.Target.Opt = OptRes.Option, UserOpt.Target.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", CREATE, OptRes.Option, OptRes.OptArg, UserOpt.Target.Opt, UserOpt.Target.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'V':
				UserOpt.Info = 1;
				break;

			case 'v':
				UserOpt.Verbose = 1;
				break;

			default:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Fatal error: Unhandled registered option '%s'.\n", CREATE, OptRes.Option);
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
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: No FILE argument was specified.\n", CREATE);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return Create__(Stack, OptRes.PosArg, OptRes.PosLen, UserOpt);
}
