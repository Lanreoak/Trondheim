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
#include <string.h>
#include <sys/stat.h>

#include "Run.h"

//+=============================================================================================================+
//| Parse --env arguments.                                                                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as an array of BifrostHeap structures in       |
//|   which the following are conserved: Heap[0..TRONDHEIM_MAX_HEAP].Cap must be 0 or < PTRDIFF_MAX and         |
//|   Heap[0..TRONDHEIM_MAX_HEAP].Ptr must be freed by the caller.                                              |
//|                                                                                                             |
//| - Len:                                                                                                      |
//|   The amount of unparsed arguments in the Argv array.                                                       |
//|                                                                                                             |
//| - Opt:                                                                                                      |
//|   The structure containing the option specified with the environment variables. Opt must be passed in as    |
//|   a non-NULL pointer.                                                                                       |
//|                                                                                                             |
//| - Arg:                                                                                                      |
//|   The structure containing the environment variables. Arg must be passed in as a non-NULL pointer.          |
//|                                                                                                             |
//| - OptRes:                                                                                                   |
//|   The structure containing the results of the command line argument parser. OptRes must be passed in as     |
//|   a non-NULL pointer.                                                                                       |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int RunParseEnv__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], size_t Len, struct RunEnv *Opt, struct RunEnv *Arg, struct ApolloOptRes *OptRes) {
	if (Opt->Ptr == NULL || Arg->Ptr == NULL) {
		size_t New = BifrostAlignLen(Len + 1, sizeof(Opt->Ptr[0]), __alignof__(Opt->Ptr[0])) + BifrostAlignLen(Len + 1, sizeof(Arg->Ptr[0]), __alignof__(Arg->Ptr[0]));

		if (Heap[2].Cap < New) {
			int Error = BifrostAlloc(&Heap[2].Ptr, &Heap[2].Cap, 1, New, BIFROST_MEM_RALLOC);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to allocate memory for directive `%s:%s': %s.\n", RUN, OptRes->Option, OptRes->OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}

		Opt->Ptr = BifrostAlignPtr(Heap[2].Ptr, __alignof__(Opt->Ptr[0]));
		Arg->Ptr = BifrostAlignPtr(&Opt->Ptr[Len + 1], __alignof__(Arg->Ptr[0]));
	}

	struct BifrostToken Token = { 0 };

	if (BifrostSplit(&Token, OptRes->OptArg, strlen(OptRes->OptArg), "=") == -1) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to parse directive `%s:%s': %s.\n", RUN, OptRes->Option, OptRes->OptArg, strerror(EINVAL));
		return TRONDHEIM_EXIT_FAILURE;
	}

	for (size_t Index = 0; Index < Arg->Len; Index += 1) {
		if (strncmp(Token.Ptr, Arg->Ptr[Index], Token.Len) == 0) {
			if (strcmp(OptRes->OptArg, Arg->Ptr[Index]) == 0) {
				return TRONDHEIM_EXIT_SUCCESS;
			}

			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s:%s' conflicts with previous directive `%s:%s'.\n", RUN, OptRes->Option, OptRes->OptArg, Opt->Ptr[Index], Arg->Ptr[Index]);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	Opt->Ptr[Opt->Len] = (char *)OptRes->Option;
	Opt->Len += 1;
	Opt->Ptr[Opt->Len] = NULL;

	Arg->Ptr[Arg->Len] = (char *)OptRes->OptArg;
	Arg->Len += 1;
	Arg->Ptr[Arg->Len] = NULL;

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Closes all opened file descriptors and returns the provided error code.                                     |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stdinp, Stderr, Stdout:                                                                                   |
//|   The structures containing the file descriptors to close.                                                  |
//|                                                                                                             |
//| - Error:                                                                                                    |
//|   The error code to return from this function.                                                              |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return whatever value was provided for Error.                                            |
//+=============================================================================================================+
static int RunCloseFile__(struct BifrostStdio Stdinp, struct BifrostStdio Stderr, struct BifrostStdio Stdout, int Error) {
	if (Stdinp.Flag == BIFROST_STDIO_USERFD && Stdinp.File != -1) {
		(void)close(Stdinp.File);
	}

	if (Stderr.Flag == BIFROST_STDIO_USERFD && Stderr.File != -1) {
		(void)close(Stderr.File);
	}

	if (Stdout.Flag == BIFROST_STDIO_USERFD && Stdout.File != -1) {
		(void)close(Stdout.File);
	}

	return Error;
}

//+=============================================================================================================+
//| Opens the file descriptors of the standard IO streams of the child process.                                 |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as an array of BifrostHeap structures in       |
//|   which the following are conserved: Heap[0..TRONDHEIM_MAX_HEAP].Cap must be 0 or < PTRDIFF_MAX and         |
//|   Heap[0..TRONDHEIM_MAX_HEAP].Ptr must be freed by the caller.                                              |
//|                                                                                                             |
//| - Stdio:                                                                                                    |
//|   The structure containing the standard stream of the child process. Stdio must be passed in as a           |
//|   non-NULL pointer.                                                                                         |
//|                                                                                                             |
//| - Info:                                                                                                     |
//|   The name of the standard stream. Info must be passed in as a non-NULL pointer to a non-empty, NUL         |
//|   terminated string.                                                                                        |
//|                                                                                                             |
//| - Path:                                                                                                     |
//|   The filepath of the file to use for the standard stream. Path must be passed in as a non-NULL pointer     |
//|   to a NUL terminated string.                                                                               |
//|                                                                                                             |
//| - UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int RunOpenFile__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], struct BifrostStdio *Stdio, const char *Info, const char *Path, struct RunOpt UserOpt) {
	if (Stdio->Flag != BIFROST_STDIO_USERFD) {
		return TRONDHEIM_EXIT_SUCCESS;
	}

	int Error = BifrostDirname(&Heap[1], Path);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to extract dirname from filepath `%s': %s.\n", RUN, Path, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Parent == 1) {
		Error = BifrostCreateDir(&Heap[0], Heap[1].Ptr, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH, BIFROST_PATH_CREATEALL);

		if (Error < 0 && Error != -EEXIST) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to create target directory `%s': %s.\n", RUN, Heap[1].Ptr, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	Error = BifrostOpen(&Heap[0], Path, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to open %s `%s': %s.\n", RUN, Info, Path, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	Stdio->File = Error;
	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Searches for the specified program using the PATH environment variable.                                     |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as an array of BifrostHeap structures in       |
//|   which the following are conserved: Heap[0..TRONDHEIM_MAX_HEAP].Cap must be 0 or < PTRDIFF_MAX and         |
//|   Heap[0..TRONDHEIM_MAX_HEAP].Ptr must be freed by the caller.                                              |
//|                                                                                                             |
//| - Program:                                                                                                  |
//|   The name of the program to search for. Program must be passed in as a non-NULL pointer to a non-empty,    |
//|   NUL terminated string.                                                                                    |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int RunSearchPath__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], const char *Program) {
	struct BifrostSlice Path = { 0 };
	extern char **environ;

	for (size_t Index = 0; environ[Index] != NULL; Index += 1) {
		if (strncmp(environ[Index], "PATH=", 5) == 0) {
			Path.Ptr = &environ[Index][5];
			Path.Len = strlen(Path.Ptr);
			break;
		}
	}

	if (Path.Ptr == NULL || Path.Len == 0) {
		Path.Ptr = "/bin:/usr/bin";
		Path.Len = strlen(Path.Ptr);
	}

	int Error = -ENOENT;

	for (struct BifrostToken Token = { 0 }; BifrostSplit(&Token, Path.Ptr, Path.Len, ":") == 0; /* ( * .*) */) {
		Heap[1].Len = 0;
		Error = BifrostHeapAppend(&Heap[1], "%.*s%s%s", (int)Token.Len, Token.Ptr, (Token.Ptr[Token.Len - 1] == BIFROST_PATHSEP[0]) ? "" : BIFROST_PATHSEP, Program);

		if (Error < 0) {
			return Error;
		}

		Error = BifrostOpen(&Heap[0], Heap[1].Ptr, O_RDONLY | O_NONBLOCK, 0);

		if (Error >= 0) {
			(void)close(Error);
			return 0;
		}
	}

	return Error;
}

//+=============================================================================================================+
//| Runs the provided command as a child process.                                                               |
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
//| - Envp:                                                                                                     |
//|   The environment of the program to execute. If Envp is passed in as NULL, the environment of the parent    |
//|   process will be inherited by the child process. If Envp is non-NULL, it must refer to a NULL terminated   |
//|   array of NUL terminated strings in the form `NAME=CONTENT'.                                               |
//|                                                                                                             |
//| - UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Run__(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], char *Argv[], char *Envp[], struct RunOpt UserOpt) {
	struct BifrostStdio Stdinp = { .File = -1, .Flag = (UserOpt.Stdinp.Arg != NULL) ? BIFROST_STDIO_USERFD : BIFROST_STDIO_PARENT };
	struct BifrostStdio Stderr = { .File = -1, .Flag = (UserOpt.Stderr.Arg != NULL) ? BIFROST_STDIO_USERFD : BIFROST_STDIO_PARENT };
	struct BifrostStdio Stdout = { .File = -1, .Flag = (UserOpt.Stdout.Arg != NULL) ? BIFROST_STDIO_USERFD : BIFROST_STDIO_PARENT };

	int Error = RunOpenFile__(Heap, &Stdinp, "standard input file", UserOpt.Stdinp.Arg, UserOpt);

	if (Error != TRONDHEIM_EXIT_SUCCESS) {
		return RunCloseFile__(Stdinp, Stderr, Stdout, Error);
	}

	Error = RunOpenFile__(Heap, &Stderr, "standard error file", UserOpt.Stderr.Arg, UserOpt);

	if (Error != TRONDHEIM_EXIT_SUCCESS) {
		return RunCloseFile__(Stdinp, Stderr, Stdout, Error);
	}

	Error = RunOpenFile__(Heap, &Stdout, "standard output file", UserOpt.Stdout.Arg, UserOpt);

	if (Error != TRONDHEIM_EXIT_SUCCESS) {
		return RunCloseFile__(Stdinp, Stderr, Stdout, Error);
	}

	if (UserOpt.FromPath != NULL) {
		Error = RunSearchPath__(Heap, Argv[0]);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to find `%s' in PATH: %s.\n", RUN, Argv[0], strerror(-Error));
			return RunCloseFile__(Stdinp, Stderr, Stdout, TRONDHEIM_EXIT_FAILURE);
		}

		Argv[0] = Heap[1].Ptr;
	}

	if (Argv[0][0] != BIFROST_PATHSEP[0]) {
		int BinFd = BifrostOpen(&Heap[0], Argv[0], O_RDONLY | O_PATH | O_NOFOLLOW, 0);

		if (BinFd < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to open `%s': %s.\n", RUN, Argv[0], strerror(-BinFd));
			return RunCloseFile__(Stdinp, Stderr, Stdout, TRONDHEIM_EXIT_FAILURE);
		}

		Error = BifrostGetPath(&Heap[1], BinFd);
		(void)close(BinFd);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to resolve executable filepath: %s.\n", RUN, strerror(-Error));
			return RunCloseFile__(Stdinp, Stderr, Stdout, TRONDHEIM_EXIT_FAILURE);
		}

		Argv[0] = Heap[1].Ptr;
	}

	Error = BifrostProcInit(Argv, Envp, UserOpt.Cwd.Arg, &Stdinp, &Stderr, &Stdout);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to spawn child process `%s': %s.\n", RUN, Argv[0], strerror(-Error));
		return RunCloseFile__(Stdinp, Stderr, Stdout, TRONDHEIM_EXIT_FAILURE);
	}

	Error = RunCloseFile__(Stdinp, Stderr, Stdout, BifrostProcWait(Error));

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Failed to wait for child process `%s': %s.\n", RUN, Argv[0], strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Verbose == 1) {
		(void)BifrostHeapWrite(&Heap[0], STDOUT_FILENO, 0, "%s: Child process `%s' exited (error code %d).\n", RUN, Argv[0], Error);
	}

	return (Error == 0) ? TRONDHEIM_EXIT_SUCCESS : TRONDHEIM_EXIT_FAILURE;
}

//+=============================================================================================================+
//| Main function / entry point for Run.                                                                        |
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
int RunMain(struct BifrostHeap Heap[static TRONDHEIM_MAX_HEAP], int Argc, char *Argv[]) {
	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "--cwd",
			.ShtOpt = "-C",
			.Ident  = 'C',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--env",
			.ShtOpt = "-e",
			.Ident  = 'e',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--from-path",
			.ShtOpt = "-f",
			.Ident  = 'f',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--help",
			.ShtOpt = "-h",
			.Ident  = 'h',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--parent",
			.ShtOpt = "-p",
			.Ident  = 'p',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--stdin",
			.ShtOpt = "-I",
			.Ident  = 'I',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--stderr",
			.ShtOpt = "-E",
			.Ident  = 'E',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--stdout",
			.ShtOpt = "-O",
			.Ident  = 'O',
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

	struct RunOpt UserOpt = { 0 };

	struct RunEnv Arg = { 0 };
	struct RunEnv Opt = { 0 };

	int Error = 0;
	struct ApolloOptRes OptRes = { 0 };

	while (1) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), APOLLO_PARSE_SUBCOMMAND)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s'.\n", RUN, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				if (strcmp(OptRes.Option, Argv[OptRes.OptInd__]) == 0) {
					(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s'.\n", RUN, OptRes.Option);
				}
				else {
					(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unrecognized option `%s' in `%s'.\n", RUN, OptRes.Option, Argv[OptRes.OptInd__]);
				}

				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No argument was specified with `%s'.\n", RUN, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s' was specified with an unexpected argument `%s'.\n", RUN, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: API violation detected. Please file a bug report at `%s'.\n", RUN, TRONDHEIM_CONTACT);
				return TRONDHEIM_EXIT_FAILURE;
		}

		switch (OptRes.Ident) {
			case 'C':
				if (UserOpt.Cwd.Arg == NULL || strcmp(UserOpt.Cwd.Arg, OptRes.OptArg) == 0) {
					UserOpt.Cwd.Opt = OptRes.Option;
					UserOpt.Cwd.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s:%s' conflicts with previous directive `%s:%s'.\n", RUN, OptRes.Option, OptRes.OptArg, UserOpt.Cwd.Opt, UserOpt.Cwd.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'E':
				if (UserOpt.Stderr.Arg == NULL || strcmp(UserOpt.Stderr.Arg, OptRes.OptArg) == 0) {
					UserOpt.Stderr.Opt = OptRes.Option;
					UserOpt.Stderr.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s:%s' conflicts with previous directive `%s:%s'.\n", RUN, OptRes.Option, OptRes.OptArg, UserOpt.Stderr.Opt, UserOpt.Stderr.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'e':
				Error = RunParseEnv__(Heap, (size_t)Argc - OptRes.OptLen, &Opt, &Arg, &OptRes);

				if (Error == TRONDHEIM_EXIT_SUCCESS) {
					break;
				}

				return Error;

			case 'f':
				UserOpt.FromPath = OptRes.Option;
				break;

			case 'h':
				UserOpt.Help = 1;
				break;

			case 'I':
				if (UserOpt.Stdinp.Arg == NULL || strcmp(UserOpt.Stdinp.Arg, OptRes.OptArg) == 0) {
					UserOpt.Stdinp.Opt = OptRes.Option;
					UserOpt.Stdinp.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s:%s' conflicts with previous directive `%s:%s'.\n", RUN, OptRes.Option, OptRes.OptArg, UserOpt.Stdinp.Opt, UserOpt.Stdinp.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'O':
				if (UserOpt.Stdout.Arg == NULL || strcmp(UserOpt.Stdout.Arg, OptRes.OptArg) == 0) {
					UserOpt.Stdout.Opt = OptRes.Option;
					UserOpt.Stdout.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: `%s:%s' conflicts with previous directive `%s:%s'.\n", RUN, OptRes.Option, OptRes.OptArg, UserOpt.Stdout.Opt, UserOpt.Stdout.Arg);
				return TRONDHEIM_EXIT_FAILURE;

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
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Unhandled option `%s'. Please file a bug report at `%s'.\n", RUN, OptRes.Option, TRONDHEIM_CONTACT);
				return TRONDHEIM_EXIT_FAILURE;
		}
	}

ResumeFunction:
	if (UserOpt.Help == 1) {
		(void)BifrostWrite(RunHelp, sizeof(RunHelp) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Info == 1) {
		(void)BifrostWrite(RunInfo, sizeof(RunInfo) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (OptRes.PosLen == 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: No PROGRAM argument was specified.\n", RUN);
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.FromPath != NULL && OptRes.PosArg[0][0] == BIFROST_PATHSEP[0]) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "%s: Invalid argument `%s'. Only relative filepaths can be specified when `%s' is specified.\n", RUN, OptRes.PosArg[0], UserOpt.FromPath);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return Run__(Heap, OptRes.PosArg, Arg.Ptr, UserOpt);
}
