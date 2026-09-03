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
#include <signal.h>
#include <stdlib.h>
#include <string.h>

#include "Run.h"

//+=============================================================================================================+
//| --no-output flags.                                                                                          |
//+=============================================================================================================+
enum { NO_STDERR = (1 << 0), NO_STDOUT = (1 << 1) };

//+=============================================================================================================+
//| Parse --no-output arguments.                                                                                |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as a non-NULL pointer and Heap->Cap must be    |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing the user specified options. UserOpt must be passed in as a non-NULL pointer.     |
//|                                                                                                             |
//| * OptRes:                                                                                                   |
//|   The structure containing the results of the command line argument parser. OptRes must be passed in as     |
//|   a non-NULL pointer.                                                                                       |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int RunParseNoOutput__(struct BifrostHeap *Heap, struct RunOpt *UserOpt, struct ApolloOptRes *OptRes) {
	struct ApolloArg ArgList[] = {
		{
			.SubOpt = "all",
			.Ident  = 'a',
		},
		{
			.SubOpt = "stderr",
			.Ident  = 'e',
		},
		{
			.SubOpt = "stdout",
			.Ident  = 'o',
		},
	};

	struct ApolloArgRes ArgRes = { 0 };

	while (1) {
		switch (ApolloParseArg(&ArgRes, OptRes->OptArg, ArgList, sizeof(ArgList) / sizeof(ArgList[0]))) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				return TRONDHEIM_EXIT_SUCCESS;

			case APOLLO_EXIT_INVSUBOPT:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: Invalid suboption '%.*s' in directive '%s:%s'.\n", RUN, (int)ArgRes.SubOpt.Len, ArgRes.SubOpt.Ptr, OptRes->Option, OptRes->OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Fatal error: API precondition violation detected.\n", RUN);
				return TRONDHEIM_EXIT_CLERROR;
		}

		switch (ArgRes.Ident) {
			case 'a':
				UserOpt->NoOutput = NO_STDERR | NO_STDOUT;
				break;

			case 'e':
				UserOpt->NoOutput |= NO_STDERR;
				break;

			case 'o':
				UserOpt->NoOutput |= NO_STDOUT;
				break;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Fatal error: Unhandled registered suboption '%.*s' in directive '%s:%s'.\n", RUN, (int)ArgRes.SubOpt.Len, ArgRes.SubOpt.Ptr, OptRes->Option, OptRes->OptArg);
				return TRONDHEIM_EXIT_FAILURE;
		}
	}
}

//+=============================================================================================================+
//| Parse --env arguments.                                                                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as a non-NULL pointer and Heap->Cap must be    |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Env:                                                                                                      |
//|   Dynamic array of environment variables. Env must be passed in as a non-NULL pointer and must refer to     |
//|   a zero initialized RunEnv structure. Additionally, Env->{ Arg, Opt }.Ptr is (re)allocated by this         |
//|   function and must be freed by the caller.                                                                 |
//|                                                                                                             |
//| * OptRes:                                                                                                   |
//|   The structure containing the results of the command line argument parser. OptRes must be passed in as     |
//|   a non-NULL pointer.                                                                                       |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int RunParseEnv__(struct BifrostHeap *Heap, struct RunEnv *Env, struct ApolloOptRes *OptRes) {
	struct BifrostToken Token = { 0 };

	if (BifrostSplit(&Token, OptRes->OptArg, strlen(OptRes->OptArg), "=") < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to parse directive '%s:%s': %s.\n", RUN, OptRes->Option, OptRes->OptArg, strerror(EINVAL));
		return TRONDHEIM_EXIT_FAILURE;
	}

	for (size_t Index = 0; Index < Env->Arg.Len; Index += 1) {
		if (strncmp(Token.Ptr, Env->Arg.Ptr[Index], Token.Len) == 0) {
			if (strcmp(OptRes->OptArg, Env->Arg.Ptr[Index]) == 0) {
				return TRONDHEIM_EXIT_SUCCESS;
			}

			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", RUN, OptRes->Option, OptRes->OptArg, Env->Opt.Ptr[Index], Env->Arg.Ptr[Index]);
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	if (Env->Opt.Len + 1 > Env->Opt.Cap) {
		int Error = BifrostMemAlloc((void **)&Env->Opt.Ptr, &Env->Opt.Cap, sizeof(char *), (BIFROST_BUFSIZE > Env->Opt.Len + 1) ? BIFROST_BUFSIZE : (Env->Opt.Len + 1) * 2, BIFROST_MEM_RALLOC);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to allocate memory for directive '%s:%s': %s.\n", RUN, OptRes->Option, OptRes->OptArg, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	if (Env->Arg.Len + 1 > Env->Arg.Cap) {
		int Error = BifrostMemAlloc((void **)&Env->Arg.Ptr, &Env->Arg.Cap, sizeof(char *), (BIFROST_BUFSIZE > Env->Arg.Len + 1) ? BIFROST_BUFSIZE : (Env->Arg.Len + 1) * 2, BIFROST_MEM_RALLOC);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to allocate memory for directive '%s:%s': %s.\n", RUN, OptRes->Option, OptRes->OptArg, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}
	}

	Env->Opt.Ptr[Env->Opt.Len] = (char *)OptRes->Option, Env->Opt.Ptr[Env->Opt.Len += 1] = NULL;
	Env->Arg.Ptr[Env->Arg.Len] = (char *)OptRes->OptArg, Env->Arg.Ptr[Env->Arg.Len += 1] = NULL;

	return TRONDHEIM_EXIT_SUCCESS;
}

//+=============================================================================================================+
//| Searches for the specified program using the PATH environment variable.                                     |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as a non-NULL pointer and Heap->Cap must be    |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Program:                                                                                                  |
//|   The name of the program to search for. Program must be passed in as a non-NULL pointer to a non-empty,    |
//|   NUL terminated string.                                                                                    |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int RunSearchPath__(struct BifrostHeap *Heap, const char *Program) {
	struct BifrostSlice Path = { 0 }; extern char **environ; int Error = -ENOENT;

	for (size_t Index = 0; environ[Index] != NULL; Index += 1) {
		if (strncmp(environ[Index], "PATH=", 5) == 0) {
			Path.Ptr = &environ[Index][5], Path.Len = strlen(Path.Ptr);
			break;
		}
	}

	if (Path.Ptr == NULL || Path.Len == 0) {
		Path.Ptr = (BIFROST_OS_WINDOWS == 1) ? "C:\\windows\\system32;C:\\windows;C:\\windows\\system32\\wbem;C:\\windows\\system32\\WindowsPowershell\\v1.0" : "/bin:/usr/bin";
		Path.Len = strlen(Path.Ptr);
	}

	for (struct BifrostToken Token = { 0 }; BifrostSplit(&Token, Path.Ptr, Path.Len, (BIFROST_OS_WINDOWS == 1) ? ";" : ":") == 0; /* ( x _ x) */) {
		if (Token.Len != 0 && Token.Ptr[Token.Len - 1] == BIFROST_PATHSEP[0]) {
			Token.Len -= 1;
		}

		Error = BifrostHeapAppend((Heap->Len = 0, Heap), "%.*s%s%s", (int)Token.Len, Token.Ptr, BIFROST_PATHSEP, Program);

		if (Error < 0) {
			return Error;
		}

		Error = open(Heap->Ptr, O_RDONLY | O_MSLOP), Error = (Error < 0) ? -errno : Error;

		if (Error >= 0) {
			return (void)close(Error), 0;
		}
	}

	return Error;
}

//+=============================================================================================================+
//| Writes into the standard input file descriptor of the executed program.                                     |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as a non-NULL pointer and Heap->Cap must be    |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Input:                                                                                                    |
//|   The data to write into the standard input stream of the child process.                                    |
//|                                                                                                             |
//| * File:                                                                                                     |
//|   The file descriptor of the standard input stream of the child process.                                    |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected error, i.e., -errno.                                                            |
//+=============================================================================================================+
static int RunStdinWrite__(struct BifrostHeap *Heap, struct BifrostSlice Input, int File) {
	int Error = 0;

	if (Input.Ptr[Input.Len - 1] != '\n') {
		Error = BifrostHeapAppend((Heap->Len = 0, Heap), "%s%s", Input.Ptr, (BIFROST_OS_WINDOWS == 1) ? "\r\n" : "\n");

		if (Error < 0) {
			return Error;
		}

		Input.Ptr = Heap->Ptr, Input.Len = Heap->Len;
	}

	while ((Error = BifrostWrite(Input.Ptr, Input.Len, File, 0)) < 0) {
		if (Error != -EAGAIN && Error != -EWOULDBLOCK) {
			break;
		}
	}

	return Error;
}

//+=============================================================================================================+
//| Runs the provided command as a child process.                                                               |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| * Heap:                                                                                                     |
//|   The memory to use in this function. Heap must be passed in as a non-NULL pointer and Heap->Cap must be    |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * Argv:                                                                                                     |
//|   The command line of the program to execute. Argv must be passed in as a non-NULL pointer to a NULL        |
//|   terminated array of NUL terminated strings.                                                               |
//|                                                                                                             |
//| * Envp:                                                                                                     |
//|   The environment of the program to execute. If Envp is passed in as NULL, the environment of the parent    |
//|   process will be inherited by the child process. If Envp is non-NULL, it must refer to a NULL terminated   |
//|   array of NUL terminated strings in the form 'NAME=CONTENT'.                                               |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Run__(struct BifrostHeap *Heap, char *Argv[], char *Envp[], struct RunOpt UserOpt) {
#if !defined(_WIN32)
	(void)sigaction(SIGPIPE, &(struct sigaction) { .sa_handler = SIG_IGN }, NULL);
#endif

	int Error = 0; char *Program = Argv[0];

	if (UserOpt.FromPath == 1) {
		Error = RunSearchPath__(Heap, Program);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to find binary '%s' in PATH: %s.\n", RUN, Program, strerror(-Error));
			return TRONDHEIM_EXIT_FAILURE;
		}

		Argv[0] = Heap->Ptr;
	}

	long long int Pid = 0;

	int StdInp = -1;
	int StdErr = -1;
	int StdOut = -1;

	Error = BifrostProcInit(Argv, Envp, UserOpt.Cwd.Arg, (UserOpt.Stdin.Opt != NULL) ? &StdInp : NULL, ((UserOpt.NoOutput & NO_STDERR) == NO_STDERR) ? &StdErr : NULL, ((UserOpt.NoOutput & NO_STDOUT) == NO_STDOUT) ? &StdOut : NULL, &Pid);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to spawn child process '%s': %s.\n", RUN, Program, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (StdInp != -1) {
		Error = RunStdinWrite__(Heap, (struct BifrostSlice) { .Ptr = (char *)UserOpt.Stdin.Arg, .Len = strlen(UserOpt.Stdin.Arg) }, StdInp);

		if (Error < 0) {
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to write into child process standard input: %s.\n", RUN, strerror(-Error));
			// Fallthrough.
		}
	}

	Error = BifrostProcWait(Pid);

	if (StdInp != -1) {
		(void)close(StdInp);
	}

	if (StdErr != -1) {
		(void)close(StdErr);
	}

	if (StdOut != -1) {
		(void)close(StdOut);
	}

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to wait for child process '%s': %s.\n", RUN, Program, strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Verbose == 1) {
		(void)BifrostHeapWrite(Heap, STDOUT_FILENO, 0, "%s: Child process '%s' exited (error code %d).\n", RUN, Program, Error);
	}

	return (Error == 0) ? TRONDHEIM_EXIT_SUCCESS : TRONDHEIM_EXIT_FAILURE;
}

//+=============================================================================================================+
//| Actual main function / entry point for Run.                                                                 |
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
//|                                                                                                             |
//| * Env:                                                                                                      |
//|   Dynamic array of environment variables. Env must be passed in as a non-NULL pointer and must refer to     |
//|   a zero initialized RunEnv structure. Additionally, Env->{ Arg, Opt }.Ptr is (re)allocated by this         |
//|   function and must be freed by the caller.                                                                 |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int RunMain__(struct BifrostHeap *Heap, int Argc, char *Argv[], struct RunEnv *Env) {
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
			.LngOpt = "--no-output",
			.ShtOpt = "-n",
			.Ident  = 'n',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--stdin",
			.ShtOpt = "-s",
			.Ident  = 's',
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

	struct RunOpt UserOpt = { 0 };

	while (1) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), APOLLO_PARSE_SUBCOMMAND)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unrecognized option '%s'.\n", RUN, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVSHTOPT:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Invalid option -- '%s'.\n", RUN, &OptRes.Option[1]);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_MISOPTARG:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: An argument is required for '%s' but none was supplied.\n", RUN, OptRes.Option);
				return TRONDHEIM_EXIT_CLERROR;

			case APOLLO_EXIT_INVOPTARG:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: '%s' does not accept any arguments but '%s' was supplied.\n", RUN, OptRes.Option, OptRes.OptArg);
				return TRONDHEIM_EXIT_CLERROR;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Fatal error: API precondition violation detected.\n", RUN);
				return TRONDHEIM_EXIT_FAILURE;
		}

		switch (OptRes.Ident) {
			case 'd':
				if (UserOpt.Cwd.Arg == NULL || strcmp(UserOpt.Cwd.Arg, OptRes.OptArg) == 0) {
					UserOpt.Cwd.Opt = OptRes.Option, UserOpt.Cwd.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", RUN, OptRes.Option, OptRes.OptArg, UserOpt.Cwd.Opt, UserOpt.Cwd.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'e':
				Error = RunParseEnv__(Heap, Env, &OptRes);

				if (Error == TRONDHEIM_EXIT_SUCCESS) {
					break;
				}

				return Error;

			case 'f':
				UserOpt.FromPath = 1;
				break;

			case 'h':
				UserOpt.Help = 1;
				break;

			case 'n':
				Error = RunParseNoOutput__(Heap, &UserOpt, &OptRes);

				if (Error == TRONDHEIM_EXIT_SUCCESS) {
					break;
				}

				return Error;

			case 's':
				if (UserOpt.Stdin.Arg == NULL || strcmp(UserOpt.Stdin.Arg, OptRes.OptArg) == 0) {
					UserOpt.Stdin.Opt = OptRes.Option, UserOpt.Stdin.Arg = OptRes.OptArg;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: '%s:%s' conflicts with previous directive '%s:%s'.\n", RUN, OptRes.Option, OptRes.OptArg, UserOpt.Stdin.Opt, UserOpt.Stdin.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'V':
				UserOpt.Info = 1;
				break;

			case 'v':
				UserOpt.Verbose = 1;
				break;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Fatal error: Unhandled registered option '%s'.\n", RUN, OptRes.Option);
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
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: Missing executable program argument.\n", RUN);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return Run__(Heap, OptRes.PosArg, Env->Arg.Ptr, UserOpt);
}

//+=============================================================================================================+
//| Main function / entry point for Run.                                                                        |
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
int RunMain(struct BifrostHeap *Heap, int Argc, char *Argv[]) {
	struct RunEnv Env = { 0 };
	return Argc = RunMain__(Heap, Argc, Argv, &Env), BifrostMemFree(Env.Opt.Ptr, Env.Opt.Cap, sizeof(char *), 0), BifrostMemFree(Env.Arg.Ptr, Env.Arg.Cap, sizeof(char *), 0), Argc;
}
