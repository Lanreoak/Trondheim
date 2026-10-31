//+=============================================================================================================+
//| Copyright (C) 2025-2026 Kolade Ayomide                                                                      |
//+=============================================================================================================+
//| This file is part of Apollo: <https://codeberg.org/Lanre/Apollo/>.                                          |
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

#include <Apollo.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//+=============================================================================================================+
//| Handles the 'Commit' subcommand.                                                                            |
//+=============================================================================================================+
//| For multi-call binaries, the logic is the same, just add a check to call this function if Argv[0] is        |
//| Commit.                                                                                                     |
//+=============================================================================================================+
static int CommitMain(int Argc, char *Argv[]) {
	//+=====================================================================================================+
	//| (Optionally) declare the name of this subcommand.                                                   |
	//+=====================================================================================================+
	const char *Program = "Commit";

	//+=====================================================================================================+
	//| Register supported program options -- LngOpt, ShtOpt, Ident, HasArg.                                |
	//+=====================================================================================================+
	//| - Either LngOpt or ShtOpt can be empty for options that do not have corresponding long option or    |
	//|   short option respectively, but both cannot be empty and neither can be NULL.                      |
	//| - HasArg can only be either of the APOLLO_ARG_* constants.                                          |
	//+=====================================================================================================+
	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "--help",
			.ShtOpt = "-h",
			.Ident  = 'h',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--something",
			.ShtOpt = "-s",
			.Ident  = 's',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--version",
			.ShtOpt = "-V",
			.Ident  = 'V',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--parse-arg",
			.ShtOpt = "-p",
			.Ident  = 2,
			.HasArg = APOLLO_ARG_REQUIRED,
		},
	};

	//+=====================================================================================================+
	//| Register supported suboptions for '--parse-arg' -- SubOpt, Ident.                                   |
	//+=====================================================================================================+
	//| - SubOpt cannot be empty or NULL.                                                                   |
	//+=====================================================================================================+
	struct ApolloArg ArgList[] = {
		{
			.SubOpt = "ftime",
			.Ident  = 'f',
		},
		{
			.SubOpt = "mode",
			.Ident  = 'm',
		},
		{
			.SubOpt = "owner",
			.Ident  = 'o',
		},
	};

	//+=====================================================================================================+
	//| OptRes must be zero initialized before calling ApolloParseOpt().                                    |
	//+=====================================================================================================+
	struct ApolloOptRes OptRes = { 0 };

	//+=====================================================================================================+
	//| To ensure efficiency, OptRes.{ Option, OptArg, PosArg } contain pointers into Argv[], so Argv[]     |
	//| must not be modified after passing it to this function().                                           |
	//+=====================================================================================================+
	//| - ApolloParseOpt guarantees that neither Option nor OptArg will be NULL pointers, and that Option   |
	//|   will always be at least 3 characters, i.e., '-', 'a', '\0'.                                       |
	//|                                                                                                     |
	//| - ApolloParseOpt also guarantees that for all APOLLO_ARG_REQUIRED, OptArg will never be an empty    |
	//|   string ("\0"), for all APOLLO_ARG_OPTIONAL, OptArg may be optionally empty, and that for all      |
	//|   APOLLO_ARG_NOOPTARG OptArg will always be empty.                                                  |
	//+=====================================================================================================+
	while (1) {
		switch (ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), 0)) {
			case 0:
				break;

			//+=============================================================================================+
			//| No error was detected.                                                                      |
			//+=============================================================================================+
			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			//+=============================================================================================+
			//| An unregistered long option was detected.                                                   |
			//+=============================================================================================+
			case APOLLO_EXIT_INVLNGOPT:
				(void)fprintf(stderr, "%s: Unrecognized option '%s'\n", Program, OptRes.Option);
				return 2;

			//+=============================================================================================+
			//| An unregistered short option was detected. This will print the UTF-8 replacement char,      |
			//| if the short option is not valid UTF-8.                                                     |
			//+=============================================================================================+
			case APOLLO_EXIT_INVSHTOPT:
				(void)fprintf(stderr, "%s: Invalid option -- '%s'\n", Program, &OptRes.Option[1]);
				return 2;

			//+=============================================================================================+
			//| An APOLLO_ARG_OPTIONAL or APOLLO_ARG_REQUIRED option was not provided an argument.          |
			//+=============================================================================================+
			case APOLLO_EXIT_MISOPTARG:
				(void)fprintf(stderr, "%s: An argument is required for '%s' but none was supplied\n", Program, OptRes.Option);
				return 2;

			//+=============================================================================================+
			//| An APOLLO_ARG_NOOPTARG option was provided an argument.                                     |
			//+=============================================================================================+
			case APOLLO_EXIT_INVOPTARG:
				(void)fprintf(stderr, "%s: '%s' does not accept any arguments but '%s' was supplied\n", Program, OptRes.Option, OptRes.OptArg);
				return 2;

			//+=============================================================================================+
			//| An API precondition was violated. Check your code.                                          |
			//+=============================================================================================+
			default:
				(void)fprintf(stderr, "%s: Fatal error: API precondition violation\n", Program);
				return 2;
		}

		switch (OptRes.Ident) {
			case 2:
				for (struct ApolloArgRes ArgRes = { 0 }; /* (* ~ *) */; /* ( * .*) */) {
					switch (ApolloParseArg(&ArgRes, OptRes.OptArg, ArgList, sizeof(ArgList) / sizeof(ArgList[0]), ':')) {
						case 0:
							break;

						case APOLLO_EXIT_NOFAILURE:
							goto ResumeParsing;

						case APOLLO_EXIT_INVSUBOPT:
							(void)fprintf(stderr, "%s: Invalid suboption '%.*s' in directive '%s:%s'\n", Program, (int)ArgRes.SubOpt.Len, ArgRes.SubOpt.Ptr, OptRes.Option, OptRes.OptArg);
							return 2;

						default:
							(void)fprintf(stderr, "%s: Fatal error: Suboption API precondition violation\n", Program);
							return 2;
					}

					switch (ArgRes.Ident) {
						case 'f':
							(void)fprintf(stdout, "%s: Option: '%s', SubOpt: '%.*s'\n", Program, OptRes.Option, (int)ArgRes.SubOpt.Len, ArgRes.SubOpt.Ptr);
							break;

						case 'm':
							(void)fprintf(stdout, "%s: Option: '%s', SubOpt: '%.*s'\n", Program, OptRes.Option, (int)ArgRes.SubOpt.Len, ArgRes.SubOpt.Ptr);
							break;

						case 'o':
							(void)fprintf(stdout, "%s: Option: '%s', SubOpt: '%.*s'\n", Program, OptRes.Option, (int)ArgRes.SubOpt.Len, ArgRes.SubOpt.Ptr);
							break;

						default:
							(void)fprintf(stderr, "%s: Fatal error: Unhandled Suboption '%.*s'\n", Program, (int)ArgRes.SubOpt.Len, ArgRes.SubOpt.Ptr);
							return EXIT_FAILURE;
					}
				}

			ResumeParsing:
				break;

			case 'h':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			case 's':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			case 'V':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			//+=====================================================================================+
			//| Unreachable, since all registered options have been handled above.                  |
			//+=====================================================================================+
			default:
				(void)fprintf(stderr, "%s: Fatal error: Unhandled Option '%s'\n", Program, OptRes.Option);
				return EXIT_FAILURE;
		}
	}

ResumeFunction:
	//+=====================================================================================================+
	//| No options were provided to the program.                                                            |
	//+=====================================================================================================+
	if (OptRes.OptLen == 0 && OptRes.PosLen == 0) {
		(void)fprintf(stderr, "%s: Missing options\n", Program);
		return EXIT_FAILURE;
	}

	//+=====================================================================================================+
	//| No non-option arguments were provided to the program.                                               |
	//+=====================================================================================================+
	if (OptRes.PosLen == 0) {
		(void)fprintf(stderr, "%s: Missing arguments\n", Program);
		return EXIT_FAILURE;
	}

	//+=====================================================================================================+
	//| ApolloParseOpt guarantees that for Index values < Apollo.PosLen, Apollo.PosArg[Index] will not      |
	//| be a NULL pointer.                                                                                  |
	//+=====================================================================================================+
	for (size_t Index = 0; Index < OptRes.PosLen; Index += 1) {
		(void)fprintf(stdout, "%s: Argument [%zu]: '%s'\n", Program, Index, OptRes.PosArg[Index]);
	}

	return EXIT_SUCCESS;
}

int main(int Argc, char *Argv[]) {
	const char *Program = "Special";

	struct ApolloOpt OptList[] = {
		{
			.LngOpt = "",
			.ShtOpt = "-e",
			.Ident  = 'e',
			.HasArg = APOLLO_ARG_OPTIONAL,
		},
		{
			.LngOpt = "",
			.ShtOpt = "-k",
			.Ident  = 'k',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "",
			.ShtOpt = "-y",
			.Ident  = 'y',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--color",
			.ShtOpt = "-C",
			.Ident  = 'C',
			.HasArg = APOLLO_ARG_OPTIONAL,
		},
		{
			.LngOpt = "--disable",
			.ShtOpt = "-d",
			.Ident  = 'd',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--power-level",
			.ShtOpt = "-p",
			.Ident  = 'p',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		{
			.LngOpt = "--aruba",
			.ShtOpt = "",
			.Ident  = 'a',
			.HasArg = APOLLO_ARG_OPTIONAL,
		},
		{
			.LngOpt = "--help",
			.ShtOpt = "",
			.Ident  = 'h',
			.HasArg = APOLLO_ARG_NOOPTARG,
		},
		{
			.LngOpt = "--testing",
			.ShtOpt = "",
			.Ident  = 't',
			.HasArg = APOLLO_ARG_REQUIRED,
		},
		//+=============================================================================================+
		//| Invalid option. Used for tests only.                                                        |
		//+=============================================================================================+
		{
			.LngOpt = "++never-matched",
			.ShtOpt = "+n",
			.Ident  = 'n',
			.HasArg = APOLLO_ARG_OPTIONAL,
		},
	};

	struct ApolloOptRes OptRes = { 0 };

	//+=====================================================================================================+
	//| In subcommand mode, Apollo.PosArg will contain the arguments remaining in Argv after the first      |
	//| detected non-option argument.                                                                       |
	//+=====================================================================================================+
	while (1) {
		switch(ApolloParseOpt(&OptRes, Argv, Argc, OptList, sizeof(OptList) / sizeof(OptList[0]), APOLLO_PARSE_SUBCOMMAND)) {
			case 0:
				break;

			case APOLLO_EXIT_NOFAILURE:
				goto ResumeFunction;

			case APOLLO_EXIT_INVLNGOPT:
				(void)fprintf(stderr, "%s: Unrecognized option '%s'\n", Program, OptRes.Option);
				return 2;

			case APOLLO_EXIT_INVSHTOPT:
				(void)fprintf(stderr, "%s: Invalid option -- '%s'\n", Program, &OptRes.Option[1]);
				return 2;

			case APOLLO_EXIT_MISOPTARG:
				(void)fprintf(stderr, "%s: An argument is required for '%s' but none was supplied\n", Program, OptRes.Option);
				return 2;

			case APOLLO_EXIT_INVOPTARG:
				(void)fprintf(stderr, "%s: '%s' does not accept any arguments but '%s' was supplied\n", Program, OptRes.Option, OptRes.OptArg);
				return 2;

			default:
				(void)fprintf(stderr, "%s: Fatal error: API precondition violation\n", Program);
				return 2;
		}

		switch (OptRes.Ident) {
			case 'e':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			case 'k':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			case 'y':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			case 'C':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			case 'd':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			case 'p':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			case 'a':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			case 'h':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			case 'n':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			case 't':
				(void)fprintf(stdout, "%s: Option: '%s' Argument: '%s'\n", Program, OptRes.Option, OptRes.OptArg);
				break;

			default:
				(void)fprintf(stderr, "%s: Fatal error: Unhandled Option '%s'\n", Program, OptRes.Option);
				return EXIT_FAILURE;
		}
	}

ResumeFunction:
	if (OptRes.PosLen == 0) {
		(void)fprintf(stderr, "%s: Missing arguments\n", Program);
		return EXIT_FAILURE;
	}

	const char *Subcommand = OptRes.PosArg[0];

	if (strcmp(Subcommand, "Commit") != 0) {
		(void)fprintf(stderr, "%s: '%s' is not a built in program\n", Program, Subcommand);
		return EXIT_FAILURE;
	}

	return CommitMain((int)OptRes.PosLen, OptRes.PosArg);
}
