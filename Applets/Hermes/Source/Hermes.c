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

#include "Hermes.h"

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
//|   The memory to use in this function. Heap must be passed in as non-NULL pointer and Heap->Cap must be      |
//|   0 or < PTRDIFF_MAX. Additionally, Heap->Ptr is (re)allocated by this function and must be freed by the    |
//|   caller.                                                                                                   |
//|                                                                                                             |
//| * OptRes:                                                                                                   |
//|   The structure containing the results of the command line argument parser.                                 |
//|                                                                                                             |
//| * UserOpt:                                                                                                  |
//|   The structure containing user specified options.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return one of the TRONDHEIM_EXIT_* constants.                                            |
//+=============================================================================================================+
static int Hermes__(struct BifrostHeap *Heap, struct ApolloOptRes OptRes, struct HermesOpt UserOpt) {
#if !defined(_WIN32)
	(void)sigaction(SIGPIPE, &(struct sigaction) { .sa_handler = SIG_IGN }, NULL);
#endif

	int StdInp = -1;
	int StdErr = -1;
	int StdOut = -1;

	long long int Pid = 0;
	int Error = BifrostProcInit(OptRes.PosArg, (UserOpt.Input.Arg != NULL) ? &StdInp : NULL, ((UserOpt.NoOutput & NO_STDERR) == NO_STDERR) ? &StdErr : NULL, ((UserOpt.NoOutput & NO_STDOUT) == NO_STDOUT) ? &StdOut : NULL, &Pid);

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to spawn child process '%s': %s.\n", HERMES, OptRes.PosArg[0], strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (StdInp != -1) {
		for (size_t ArgLen = strlen(UserOpt.Input.Arg); (Error = BifrostWrite(UserOpt.Input.Arg, ArgLen, StdInp, 0)) < 0; /* ( x _ x) */) {
			if (Error != -EAGAIN && Error != -EWOULDBLOCK) {
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to write into child process standard input: %s.\n", HERMES, strerror(-Error));
				break;
			}
		}

		(void)close(StdInp);
	}

	Error = BifrostProcWait(Pid);

	if (StdErr != -1) {
		(void)close(StdErr);
	}

	if (StdOut != -1) {
		(void)close(StdOut);
	}

	if (Error < 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to wait for child process '%s': %s.\n", HERMES, OptRes.PosArg[0], strerror(-Error));
		return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Verbose == 1) {
		(void)BifrostHeapWrite(Heap, STDOUT_FILENO, 0, "%s: Child process '%s' exited (error code %d).\n", HERMES, OptRes.PosArg[0], Error);
	}

	return (Error == 0) ? TRONDHEIM_EXIT_SUCCESS : TRONDHEIM_EXIT_FAILURE;
}

//+=============================================================================================================+
//| Main function / entry point for Hermes.                                                                     |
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
int HermesMain(struct BifrostHeap *Heap, int Argc, char *Argv[]) {
	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "--help",
			.ShtOpt = "-h",
			.Ident  = 'h',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--input",
			.ShtOpt = "-i",
			.Ident  = 'i',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--no-output",
			.ShtOpt = "-n",
			.Ident  = 'n',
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
			.Arg = "all",
			.Val = NO_STDERR | NO_STDOUT,
		},
		{
			.Arg = "stderr",
			.Val = NO_STDERR,
		},
		{
			.Arg = "stdout",
			.Val = NO_STDOUT,
		},
	};

	struct ApolloOptRes OptRes = { 0 };
	struct ApolloArgRes ArgRes = { 0 };
	int Error = 0;

	struct HermesOpt UserOpt = { 0 };

	while ((Error = ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), APOLLO_PARSE_SUBCOMMAND)) == 0) {
		switch (OptRes.Ident) {
			case 'h':
				UserOpt.Help = 1;
				break;

			case 'i':
				if (UserOpt.Input.Arg == NULL) {
					UserOpt.Input = (__typeof__(UserOpt.Input)) { .Opt = OptRes.Option, .Arg = OptRes.OptArg };
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed. '%s:%s' conflicts with previous directive '%s:%s'.\n", HERMES, OptRes.Option, OptRes.OptArg, UserOpt.Input.Opt, UserOpt.Input.Arg);
				return TRONDHEIM_EXIT_FAILURE;

			case 'n':
				if (ApolloParseArg(&ArgRes, OptRes.OptArg, strlen(OptRes.OptArg), ArgList, sizeof(ArgList) / sizeof(ArgList[0]), ',') == 0) {
					UserOpt.NoOutput |= (unsigned short int)ArgRes.Val;
					break;
				}

				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Failed to parse directive '%.*s' for '%s': %s.\n", HERMES, (int)ArgRes.Len, ArgRes.Ptr, OptRes.Option, strerror(EINVAL));
				return TRONDHEIM_EXIT_FAILURE;

			case 'V':
				UserOpt.Info = 1;
				break;

			case 'v':
				UserOpt.Verbose = 1;
				break;

			default:
				(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unhandled Option '%s'. This is a bug, stop trying to eat it.\n", HERMES, OptRes.Option);
				return TRONDHEIM_EXIT_FAILURE;
		}
	}

	switch (Error) {
		case APOLLO_EXIT_NOFAILURE:
			break;

		case APOLLO_EXIT_INVLNGOPT:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Unrecognized option '%s'.\n", HERMES, OptRes.Option);
			return TRONDHEIM_EXIT_CLERROR;

		case APOLLO_EXIT_INVSHTOPT:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Invalid option -- '%s'.\n", HERMES, &OptRes.Option[1]);
			return TRONDHEIM_EXIT_CLERROR;

		case APOLLO_EXIT_MISOPTARG:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: An argument is required for '%s' but none was supplied.\n", HERMES, OptRes.Option);
			return TRONDHEIM_EXIT_CLERROR;

		case APOLLO_EXIT_INVOPTARG:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: '%s' does not accept any arguments but '%s' was supplied.\n", HERMES, OptRes.Option, OptRes.OptArg);
			return TRONDHEIM_EXIT_CLERROR;

		default:
			(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: API precondition violation. Please, ignore the unmarked van outside.\n", HERMES);
			return TRONDHEIM_EXIT_FAILURE;
	}

	if (UserOpt.Help == 1) {
		(void)BifrostWrite(HermesHelp, sizeof(HermesHelp) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (UserOpt.Info == 1) {
		(void)BifrostWrite(HermesInfo, sizeof(HermesInfo) - 1, STDOUT_FILENO, 0);
		return TRONDHEIM_EXIT_SUCCESS;
	}

	if (OptRes.PosLen == 0) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0, "%s: Cannot proceed. Missing executable program argument.\n", HERMES);
		return TRONDHEIM_EXIT_FAILURE;
	}

	return Hermes__(Heap, OptRes, UserOpt);
}
