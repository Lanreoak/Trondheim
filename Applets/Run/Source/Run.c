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
#include <signal.h>
#include <stdlib.h>
#include <string.h>

#include "Run.h"

//+=============================================================================================================+
//| --no-output flags.                                                                                          |
//+=============================================================================================================+
enum { NO_STDERR = (1 << 0), NO_STDOUT = (1 << 1) };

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
//| * OptRes:                                                                                                   |
//|   The structure containing the results of the command line argument parser.                                 |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing the user specified options.                                                      |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Run__(struct BifrostHeap *Heap, struct ApolloOptRes OptRes, struct RunOpt UserOpt) {
#if !defined(_WIN32)
	(void)sigaction(SIGPIPE, &(struct sigaction) { .sa_handler = SIG_IGN }, NULL);
#endif

	long long int Pid = 0;

	int StdInp = -1;
	int StdErr = -1;
	int StdOut = -1;

	int Error = BifrostProcInit(OptRes.PosArg, (UserOpt.Stdin.Opt != NULL) ? &StdInp : NULL, ((UserOpt.NoOutput & NO_STDERR) == NO_STDERR) ? &StdErr : NULL, ((UserOpt.NoOutput & NO_STDOUT) == NO_STDOUT) ? &StdOut : NULL, &Pid);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to spawn child process '%s': %s.\n", RUN, OptRes.PosArg[0], strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (StdInp != -1) {
		struct BifrostSlice Input = { .Ptr = (char *)UserOpt.Stdin.Arg, .Len = strlen(Input.Ptr) };

		if (Input.Ptr[Input.Len - 1] != '\n') {
			Error = BifrostHeapAppend((Heap->Len = 0, Heap), "%s%s", Input.Ptr, (BIFROST_OS_WINDOWS == 1) ? "\r\n" : "\n");

			if (Error < 0) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to write into child process standard input: %s.\n", RUN, strerror(-Error));
				goto WaitForProcess;
			}

			Input.Ptr = Heap->Ptr, Input.Len = Heap->Len;
		}

		while ((Error = BifrostWrite(Input.Ptr, Input.Len, StdInp, 0)) < 0) {
			if (Error != -EAGAIN && Error != -EWOULDBLOCK) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to write into child process standard input: %s.\n", RUN, strerror(-Error));
				goto WaitForProcess;
			}
		}
	}

WaitForProcess:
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
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to wait for child process '%s': %s.\n", RUN, OptRes.PosArg[0], strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Verbose == 1) {
		(void)BifrostHeapWrite(Heap, STDOUT_FILENO, 0, "%s: Child process '%s' exited (error code %d).\n", RUN, OptRes.PosArg[0], Error);
	}

	return (Error == 0) ? TRONDHEIM_EXIT_SUCCESS : TRONDHEIM_EXIT_FAILURE;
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
	struct ApolloOpt OptList[] = {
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

	struct ApolloOptRes OptRes = { 0 };
	int Error = 0;

	struct RunOpt UserOpt = { 0 };

	while ((Error = ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), APOLLO_PARSE_SUBCOMMAND)) == 0) {
		switch (OptRes.Ident) {
			case 'h':
				UserOpt.Help = 1;
				break;

			case 'n':;
				struct ApolloArgRes ArgRes = { 0 };

				while ((Error = ApolloParseArg(&ArgRes, OptRes.OptArg, ArgList, sizeof(ArgList) / sizeof(ArgList[0]))) == 0) {
					switch (ArgRes.Ident) {
						case 'a':
							UserOpt.NoOutput = NO_STDERR | NO_STDOUT;
							break;

						case 'e':
							UserOpt.NoOutput |= NO_STDERR;
							break;

						case 'o':
							UserOpt.NoOutput |= NO_STDOUT;
							break;

						default:
							(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Fatal error: Unhandled registered suboption '%.*s' in directive '%s:%s'.\n", RUN, (int)ArgRes.SubOpt.Len, ArgRes.SubOpt.Ptr, OptRes.Option, OptRes.OptArg);
							return TRONDHEIM_EXIT_FAILURE;
					}
				}

				switch (Error) {
					case APOLLO_EXIT_NOFAILURE:
						break;

					case APOLLO_EXIT_INVSUBOPT:
						(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed: Invalid suboption '%.*s' in directive '%s:%s'.\n", RUN, (int)ArgRes.SubOpt.Len, ArgRes.SubOpt.Ptr, OptRes.Option, OptRes.OptArg);
						return TRONDHEIM_EXIT_CLERROR;

					default:
						(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Fatal error: API precondition violation detected.\n", RUN);
						return TRONDHEIM_EXIT_CLERROR;
				}

				break;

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

	switch (Error) {
		case APOLLO_EXIT_NOFAILURE:
			break;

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

	return Run__(Heap, OptRes, UserOpt);
}
