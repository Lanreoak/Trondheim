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

#include "Run.h"

//+=============================================================================================================+
//| Parse --env arguments.                                                                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stack:                                                                                                    |
//|   The memory to use in this function. Stack must be passed in as an array of BifrostHeap structures in      |
//|   which the following are conserved: Stack[..] must be non-NULL, Stack[..].Cap must be 0 or < PTRDIFF_MAX   |
//|   and Stack[..].Ptr must be freed by the caller.                                                            |
//|                                                                                                             |
//| - Env:                                                                                                      |
//|   The memory to use in this function. Env must be passed in as an array of RunOpt structures in which the   |
//|   following are conserved: Env[..] must be non-NULL, Env[..].Cap * sizeof(Env[0].Ptr[0]) must be 0 or <     |
//|   PTRDIFF_MAX and Env[..].Ptr must be freed by the caller.                                                  |
//|                                                                                                             |
//| - OptRes:                                                                                                   |
//|   The structure containing the results of the command line argument parser. OptRes must be passed in as     |
//|   a non-NULL pointer.                                                                                       |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int RunParseEnv__(struct BifrostHeap Stack[], struct RunEnv Env[], struct ApolloOptRes *OptRes) {
	struct BifrostToken Token = { 0 };

	if (BifrostSplit(&Token, OptRes->OptArg, strlen(OptRes->OptArg), "=") == -1) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", RUN, OptRes->Option, OptRes->OptArg, strerror(EINVAL));
		return TRONDHEIM_EXIT_FAILURE;
	}

	for (size_t Index = 0; Index < Env[1].Len; Index += 1) {
		if (strncmp(Token.Ptr, Env[1].Ptr[Index], Token.Len) == 0) {
			if (strcmp(OptRes->OptArg, Env[1].Ptr[Index]) == 0) {
				return TRONDHEIM_EXIT_SUCCESS;
			}

			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", RUN, OptRes->Option, OptRes->OptArg, Env[0].Ptr[Index], Env[1].Ptr[Index]);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	int Error = 0;

	for (size_t Index = 0; Index < 2; Index += 1) {
		if (Env[Index].Len + 1 > Env[Index].Cap) {
			Error = BifrostAlloc(&Env[Index].Ptr, &Env[Index].Cap, sizeof(Env[Index].Ptr[0]), (BIFROST_BUFSIZE > Env[Index].Len + 1) ? BIFROST_BUFSIZE : (Env[Index].Len + 1) * 2, BIFROST_MEM_RALLOC);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to allocate memory for directive '%s:%s': %s.\n", RUN, OptRes->Option, OptRes->OptArg, strerror(-Error));
				return TRONDHEIM_EXIT_FAILURE;
			}
		}
	}

	Env[0].Ptr[Env[0].Len] = (char *)OptRes->Option, Env[0].Ptr[Env[0].Len += 1] = NULL;
	Env[1].Ptr[Env[1].Len] = (char *)OptRes->OptArg, Env[1].Ptr[Env[1].Len += 1] = NULL;

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Searches for the specified program using the PATH environment variable.                                     |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stack:                                                                                                    |
//|   The memory to use in this function. Stack must be passed in as an array of BifrostHeap structures in      |
//|   which the following are conserved: Stack[..] must be non-NULL, Stack[..].Cap must be 0 or < PTRDIFF_MAX   |
//|   and Stack[..].Ptr must be freed by the caller.                                                            |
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
static int RunSearchPath__(struct BifrostHeap Stack[], const char *Program) {
	struct BifrostSlice Path = { 0 }; extern char **environ;

	for (size_t Index = 0; environ[Index] != NULL; Index += 1) {
		if (strncmp(environ[Index], "PATH=", 5) == 0) {
			Path.Ptr = &environ[Index][5], Path.Len = strlen(Path.Ptr);
			break;
		}
	}

	if (Path.Ptr == NULL || Path.Len == 0) {
		Path.Ptr = "/bin:/usr/bin", Path.Len = strlen(Path.Ptr);
	}

	int Error = -ENOENT;

	for (struct BifrostToken Token = { 0 }; BifrostSplit(&Token, Path.Ptr, Path.Len, ":") == 0; /* ( * .*) */) {
		if (Token.Len != 0) {
			Error = BifrostHeapAppend((Stack[1].Len = 0, &Stack[1]), "%.*s%s%s", (int)Token.Len, Token.Ptr, (Token.Ptr[Token.Len - 1] == BIFROST_PATHSEP[0]) ? "" : BIFROST_PATHSEP, Program);

			if (Error < 0) {
				return Error;
			}

			Error = BifrostOpen(&Stack[0], Stack[1].Ptr, O_RDONLY | O_NONBLOCK, 0);

			if (Error >= 0) {
				return close(Error), 0;
			}
		}
	}

	return -ENOENT;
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
static int RunClose__(struct BifrostStdio Stdinp, struct BifrostStdio Stderr, struct BifrostStdio Stdout, int Error) {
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
//| Runs the provided command as a child process.                                                               |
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
//| - Envp:                                                                                                     |
//|   The environment of the program to execute. If Envp is passed in as NULL, the environment of the parent    |
//|   process will be inherited by the child process. If Envp is non-NULL, it must refer to a NULL terminated   |
//|   array of NUL terminated strings in the form 'NAME=CONTENT'.                                               |
//|                                                                                                             |
//| - UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Run__(struct BifrostHeap Stack[], char *Argv[], char *Envp[], struct RunOpt UserOpt) {
	struct BifrostStdio Stdinp = {
		.File = -1,
		.Flag = (UserOpt.Stdinp.Arg != NULL) ? BIFROST_STDIO_USERFD : BIFROST_STDIO_PARENT
	};

	struct BifrostStdio Stderr = {
		.File = -1,
		.Flag = (UserOpt.Stderr.Arg != NULL) ? BIFROST_STDIO_USERFD : BIFROST_STDIO_PARENT
	};

	struct BifrostStdio Stdout = {
		.File = -1,
		.Flag = (UserOpt.Stdout.Arg != NULL) ? BIFROST_STDIO_USERFD : BIFROST_STDIO_PARENT
	};

	struct { struct BifrostStdio *Ptr; const char *Info; const char *Path; } Stdio[] = {
		{
			.Ptr  = &Stdinp,
			.Info = "standard input file",
			.Path = UserOpt.Stdinp.Arg,
		},
		{
			.Ptr  = &Stderr,
			.Info = "standard error file",
			.Path = UserOpt.Stderr.Arg,
		},
		{
			.Ptr  = &Stdout,
			.Info = "standard output file",
			.Path = UserOpt.Stdout.Arg,
		},
	};

	int Error = 0;

	for (size_t Index = 0; Index < sizeof(Stdio) / sizeof(Stdio[0]); Index += 1) {
		if (Stdio[Index].Ptr->Flag != BIFROST_STDIO_USERFD) {
			continue;
		}

		Error = BifrostDirname(&Stack[1], Stdio[Index].Path);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to extract '%s' dirname: %s.\n", RUN, Stdio[Index].Path, strerror(-Error));
			return RunClose__(Stdinp, Stderr, Stdout, TRONDHEIM_EXIT_FAILURE);
		}

		if (UserOpt.Parent == 1) {
			Error = BifrostCreateDir(&Stack[0], Stack[1].Ptr, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH, BIFROST_PATH_CREATEALL);

			if (Error < 0 && Error != -EEXIST) {
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to create target directory '%s': %s.\n", RUN, Stack[1].Ptr, strerror(-Error));
				return RunClose__(Stdinp, Stderr, Stdout, TRONDHEIM_EXIT_FAILURE);
			}
		}

		Error = BifrostOpen(&Stack[0], Stdio[Index].Path, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to open %s '%s': %s.\n", RUN, Stdio[Index].Info, Stdio[Index].Path, strerror(-Error));
			return RunClose__(Stdinp, Stderr, Stdout, TRONDHEIM_EXIT_FAILURE);
		}

		Stdio[Index].Ptr->File = Error;
	}

	if (UserOpt.FromPath.Arg == 1) {
		Error = RunSearchPath__(Stack, Argv[0]);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to run '%s' from PATH: %s.\n", RUN, Argv[0], strerror(-Error));
			return RunClose__(Stdinp, Stderr, Stdout, TRONDHEIM_EXIT_FAILURE);
		}

		Argv[0] = Stack[1].Ptr;
	}

	if (Argv[0][0] != BIFROST_PATHSEP[0]) {
		int BinFd = BifrostOpen(&Stack[0], Argv[0], O_RDONLY | O_NONBLOCK, 0);

		if (BinFd < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to open '%s': %s.\n", RUN, Argv[0], strerror(-BinFd));
			return RunClose__(Stdinp, Stderr, Stdout, TRONDHEIM_EXIT_FAILURE);
		}

		Error = BifrostGetPath(&Stack[0], BinFd), close(BinFd);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to resolve '%s': %s.\n", RUN, Argv[0], strerror(-Error));
			return RunClose__(Stdinp, Stderr, Stdout, TRONDHEIM_EXIT_FAILURE);
		}

		Error = BifrostHeapAppend((Stack[1].Len = 0, &Stack[1]), "%s", Stack[0].Ptr);

		if (Error < 0) {
			(void)BifrostHeapWrite(&Stack[1], STDERR_FILENO, 0, "%s: Failed to allocate memory for '%s': %s.\n", RUN, Stack[0].Ptr, strerror(-Error));
			return RunClose__(Stdinp, Stderr, Stdout, TRONDHEIM_EXIT_FAILURE);
		}

		Argv[0] = Stack[1].Ptr;
	}

	Error = BifrostProcInit(Argv, Envp, UserOpt.Cwd.Arg, &Stdinp, &Stderr, &Stdout);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to spawn child process '%s': %s.\n", RUN, Argv[0], strerror(-Error));
		return RunClose__(Stdinp, Stderr, Stdout, TRONDHEIM_EXIT_FAILURE);
	}

	Error = RunClose__(Stdinp, Stderr, Stdout, BifrostProcWait(Error));

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Failed to spawn child process '%s': %s.\n", RUN, Argv[0], strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Verbose == 1) {
		(void)BifrostHeapWrite(&Stack[0], STDOUT_FILENO, 0, "%s: Child process '%s' exited (error code %d).\n", RUN, Argv[0], Error);
	}

	return (Error == 0) ? TRONDHEIM_EXIT_SUCCESS : TRONDHEIM_EXIT_FAILURE;
}

//+=============================================================================================================+
//| Actual main function / entry point for Run.                                                                 |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Stack:                                                                                                    |
//|   The memory to use in this function. Stack must be passed in as an array of BifrostHeap structures in      |
//|   which the following are conserved: Stack[..] must be non-NULL, Stack[..].Cap must be 0 or < PTRDIFF_MAX   |
//|   and Stack[..].Ptr must be freed by the caller.                                                            |
//|                                                                                                             |
//| - Env:                                                                                                      |
//|   The memory to use in this function. Env must be passed in as an array of RunOpt structures in which the   |
//|   following are conserved: Env[..] must be non-NULL, Env[..].Cap * sizeof(Env[0].Ptr[0]) must be 0 or <     |
//|   PTRDIFF_MAX and Env[..].Ptr must be freed by the caller.                                                  |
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
static int RunMain__(struct BifrostHeap Stack[], struct RunEnv Env[], int Argc, char *Argv[]) {
	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "--cwd",
			.ShtOpt = "-d",
			.Ident  = 'd',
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
			.LngOpt = "--stdinp",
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

	struct ApolloOptRes OptRes = { 0 }; struct RunOpt UserOpt = { 0 }; int Error = 0;

	while (1) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), APOLLO_PARSE_SUBCOMMAND)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Unrecognized option '%s'.\n", RUN, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Invalid option -- '%s'.\n", RUN, &OptRes.Option[1]);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: An argument is required for '%s' but none was supplied.\n", RUN, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: '%s' does not accept any arguments but '%s' was supplied.\n", RUN, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Fatal error: API precondition violation detected.\n", RUN);
				return TRONDHEIM_EXIT_FAILURE;
		}

		switch (OptRes.Ident) {
			case 'd':
				if (UserOpt.Cwd.Arg == NULL || strcmp(UserOpt.Cwd.Arg, OptRes.OptArg) == 0) {
					UserOpt.Cwd.Opt = OptRes.Option, UserOpt.Cwd.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", RUN, OptRes.Option, OptRes.OptArg, UserOpt.Cwd.Opt, UserOpt.Cwd.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'E':
				if (UserOpt.Stderr.Arg == NULL || strcmp(UserOpt.Stderr.Arg, OptRes.OptArg) == 0) {
					UserOpt.Stderr.Opt = OptRes.Option, UserOpt.Stderr.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", RUN, OptRes.Option, OptRes.OptArg, UserOpt.Stderr.Opt, UserOpt.Stderr.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'e':
				Error = RunParseEnv__(Stack, Env, &OptRes);

				if (Error == TRONDHEIM_EXIT_SUCCESS) {
					break;
				}

				return Error;

			case 'f':
				UserOpt.FromPath.Opt = OptRes.Option, UserOpt.FromPath.Arg = 1;
				break;

			case 'h':
				UserOpt.Help = 1;
				break;

			case 'I':
				if (UserOpt.Stdinp.Arg == NULL || strcmp(UserOpt.Stdinp.Arg, OptRes.OptArg) == 0) {
					UserOpt.Stdinp.Opt = OptRes.Option, UserOpt.Stdinp.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", RUN, OptRes.Option, OptRes.OptArg, UserOpt.Stdinp.Opt, UserOpt.Stdinp.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'O':
				if (UserOpt.Stdout.Arg == NULL || strcmp(UserOpt.Stdout.Arg, OptRes.OptArg) == 0) {
					UserOpt.Stdout.Opt = OptRes.Option, UserOpt.Stdout.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", RUN, OptRes.Option, OptRes.OptArg, UserOpt.Stdout.Opt, UserOpt.Stdout.Arg);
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
				(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Fatal error: Unhandled registered option '%s'.\n", RUN, OptRes.Option);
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
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: No PROGRAM argument was specified.\n", RUN);
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.FromPath.Arg == 1 && OptRes.PosArg[0][0] == BIFROST_PATHSEP[0]) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "%s: Cannot proceed: Absolute filepath '%s' specified with option '%s'.\n", RUN, OptRes.PosArg[0], UserOpt.FromPath.Opt);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return Run__(Stack, OptRes.PosArg, Env[1].Ptr, UserOpt);
}

//+=============================================================================================================+
//| Main function / entry point for Run.                                                                        |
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
int RunMain(struct BifrostHeap Stack[], int Argc, char *Argv[]) {
	struct RunEnv Env[] = {
		{
			.Ptr = NULL,
			.Len = 0,
			.Cap = 0,
		},
		{
			.Ptr = NULL,
			.Len = 0,
			.Cap = 0,
		},
	};

	Argc = RunMain__(Stack, Env, Argc, Argv);

	for (size_t Index = 0; Index < sizeof(Env) / sizeof(Env[0]); Index += 1) {
		BifrostFree(Env[Index].Ptr, Env[Index].Cap, sizeof(Env[Index].Ptr[0]), 0);
	}

	return Argc;
}
