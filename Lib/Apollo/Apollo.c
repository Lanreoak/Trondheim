//+=============================================================================================================+
//| Copyright (C) 2025-2026 Kolade Ayomide                                                                      |
//+=============================================================================================================+
//| This file is part of Apollo: `https://codeberg.org/Lanre/Apollo'.                                           |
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

#include "Apollo.h"

//+=============================================================================================================+
//| Removes all matching Needle bytes from the start of the specified string.                                   |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Input:                                                                                                    |
//|   The string to search through. Input must be passed in as a non-NULL pointer to a NUL terminated string.   |
//|                                                                                                             |
//| - Needle:                                                                                                   |
//|   The character to trim from the start of Input.                                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return Input with all the Needle bytes trimmed from the start, and If no Needle bytes    |
//| were found, Input is returned as-is.                                                                        |
//+=============================================================================================================+
static inline const char *ApolloTrimStart__(const char *Input, char Needle) {
	while (Input[0] == Needle) {
		Input += 1;
	}

	return Input;
}

//+=============================================================================================================+
//| Finds and returns the index of the Needle byte in the specified string.                                     |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Input:                                                                                                    |
//|   The string to search through. Input must be passed in as a non-NULL pointer to a NUL terminated string.   |
//|                                                                                                             |
//| - Needle:                                                                                                   |
//|   The character to search for in Input.                                                                     |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return the index of the Needle byte on success, and will return -1, if no Needle byte    |
//| is present in Input.                                                                                        |
//+=============================================================================================================+
static inline ptrdiff_t__ ApolloGetPosition__(const char *Input, char Needle) {
	for (const char *Ptr = Input; Ptr[0] != '\0'; Ptr += 1) {
		if (Ptr[0] == Needle) {
			return Ptr - Input;
		}
	}

	return -1;
}

//+=============================================================================================================+
//| Compares two strings without taking the locale of either into account.                                      |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - S1, S2:                                                                                                   |
//|   The strings to compare. S1 and S2 must be passed in as non-NULL pointers to NUL terminated strings.       |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 if both strings are the same, and will return a positive or negative number     |
//| that is the difference of the first non matching byte if not.                                               |
//+=============================================================================================================+
static int ApolloStrCmp__(const char *S1, const char *S2) {
	for (int Diff = 0; /* (* ~ *) */; S1 += 1, S2 += 1) {
		Diff = (unsigned char)S1[0] - (unsigned char)S2[0];

		if (S1[0] == '\0' || Diff != 0) {
			return Diff;
		}
	}
}

//+=============================================================================================================+
//| Compares (at most) Len bytes between two strings without taking the locale of either into account.          |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - S1, S2:                                                                                                   |
//|   The strings to compare. S1 and S2 must be passed in as non-NULL pointers to NUL terminated strings.       |
//|                                                                                                             |
//| - Len:                                                                                                      |
//|   The maximum number of bytes to compare.                                                                   |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 if both strings are the same, and will return a positive or negative number     |
//| that is the difference of the first non matching byte if not.                                               |
//+=============================================================================================================+
static int ApolloStrnCmp__(const char *S1, const char *S2, size_t__ Len) {
	for (int Diff = 0; Len > 0; S1 += 1, S2 += 1) {
		Diff = (unsigned char)S1[0] - (unsigned char)S2[0];
		Len -= 1;

		if (Len == 0 || S1[0] == '\0' || Diff != 0) {
			return Diff;
		}
	}

	return 0;
}

//+=============================================================================================================+
//| Calculates and returns the length of the specified string.                                                  |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Input:                                                                                                    |
//|   The string to return the length of. Input must be passed in as a non-NULL pointer to a NUL terminated     |
//|   string.                                                                                                   |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return the number of bytes in Input, excluding the terminating NUL byte.                 |
//+=============================================================================================================+
static inline size_t__ ApolloStrLen__(const char *Input) {
	for (size_t__ Cursor = 0; /* (* ~ *) */; Cursor += 1) {
		if (Input[Cursor] == '\0') {
			return Cursor;
		}
	}
}

//+=============================================================================================================+
//| Checks if the specified byte is a valid UTF-8 continuation byte.                                            |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Input:                                                                                                    |
//|   The character to check the status of.                                                                     |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 if the provided byte is a valid UTF-8 continuation byte and -1 if not.          |
//+=============================================================================================================+
static int ApolloIsCont__(char Input) {
	return (((unsigned char)Input & 0xC0) == 0x80) ? 0 : -1;
}

//+=============================================================================================================+
//| Extracts the UTF-8 represention of the short option currently being parsed.                                 |
//+=============================================================================================================+
//|  REFERENCE                                                                                                  |
//+==========================+====================+====================+====================+===================+
//|       Code Points        |      1st byte      |      2nd byte      |      3rd byte      |     4th byte      |
//+==========================+====================+====================+====================+===================+
//|      U+0000..U+007F      |     0x00..0x7F     |                    |                    |                   |
//|      U+0080..U+07FF      |     0xC2..0xDF     |     0x80..0xBF     |                    |                   |
//|      U+0800..U+0FFF      |     0xE0           |     0xA0..0xBF     |     0x80..0xBF     |                   |
//|      U+1000..U+CFFF      |     0xE1..0xEC     |     0x80..0xBF     |     0x80..0xBF     |                   |
//|      U+D000..U+D7FF      |     0xED           |     0x80..0x9F     |     0x80..0xBF     |                   |
//|      U+E000..U+FFFF      |     0xEE..0xEF     |     0x80..0xBF     |     0x80..0xBF     |                   |
//|     U+10000..U+3FFFF     |     0xF0           |     0x90..0xBF     |     0x80..0xBF     |    0x80..0xBF     |
//|     U+40000..U+FFFFF     |     0xF1..0xF3     |     0x80..0xBF     |     0x80..0xBF     |    0x80..0xBF     |
//|    U+100000..U+10FFFF    |     0xF4           |     0x80..0x8F     |     0x80..0xBF     |    0x80..0xBF     |
//+==========================+====================+====================+====================+===================+
//|  PARAMETERS                                                                                                 |
//+=============================================================================================================+
//| - OptRes:                                                                                                   |
//|   The structure to store the parsed command line arguments into. OptRes must refer to an ApolloOptRes       |
//|   already processed by ApolloShortOption__().                                                               |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function has no return value.                                                                          |
//+=============================================================================================================+
static void ApolloGetUtf8Char__(struct ApolloOptRes *OptRes) {
	const char *Option = &OptRes->Option[OptRes->ShtInd__];

	unsigned char Head = (unsigned char)Option[0];
	unsigned char Next = (unsigned char)Option[1];

	OptRes->Buffer__[0] = '-';
	OptRes->Buffer__[1] = (char)Head;
	OptRes->Buffer__[2] = (char)Next;

	if (Head <= 0x7F) {
		OptRes->Buffer__[2] = '\0';
		return;
	}

	if ((Head & 0xE0) == 0xC0 && Head >= 0xC2 && ApolloIsCont__((char)Next) == 0) {
		OptRes->Buffer__[3] = '\0';
		return;
	}

	if ((Head & 0xF0) == 0xE0) {
		if (ApolloIsCont__((char)Next) < 0 || ApolloIsCont__(Option[2]) < 0 || (Head == 0xE0 && Next < 0xA0) || (Head == 0xED && Next > 0x9F)) {
			goto SetReplacementChar;
		}

		OptRes->Buffer__[3] = Option[2];
		OptRes->Buffer__[4] = '\0';
		return;
	}

	if ((Head & 0xF8) == 0xF0) {
		if (ApolloIsCont__((char)Next) < 0 || ApolloIsCont__(Option[2]) < 0 || ApolloIsCont__(Option[3]) < 0 || Head > 0xF4 || (Head == 0xF0 && Next < 0x90) || (Head == 0xF4 && Next > 0x8F)) {
			goto SetReplacementChar;
		}

		OptRes->Buffer__[3] = Option[2];
		OptRes->Buffer__[4] = Option[3];
		OptRes->Buffer__[5] = '\0';
		return;
	}

SetReplacementChar:
	OptRes->Buffer__[1] = (char)0xEF;
	OptRes->Buffer__[2] = (char)0xBF;
	OptRes->Buffer__[3] = (char)0xBD;
	OptRes->Buffer__[4] = '\0';
}

//+=============================================================================================================+
//| Checks if Argv contains any NULL pointers.                                                                  |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - Argv:                                                                                                     |
//|   The array containing the command line arguments to parse. Argv must be passed in as a non-NULL pointer.   |
//|                                                                                                             |
//| - Argc:                                                                                                     |
//|   The total number of objects stored in Argv.                                                               |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return -1.                        |
//+=============================================================================================================+
static inline int ApolloValidateArgv__(char *Argv[], size_t__ Argc) {
	while (Argc > 0) {
		Argc -= 1;

		if (Argv[Argc] == NULL__) {
			return -1;
		}
	}

	return 0;
}

//+=============================================================================================================+
//| Parses long options in the form --option=argument or --/option=argument.                                    |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - OptRes:                                                                                                   |
//|   The structure to store the parsed command line arguments into. OptRes must be passed in as a non-NULL     |
//|   pointer to a zero initialized ApolloOptRes structure.                                                     |
//|                                                                                                             |
//| - OptList:                                                                                                  |
//|   The array containing registered options. OptList must be passed in as a non-NULL pointer.                 |
//|                                                                                                             |
//| - ListLen:                                                                                                  |
//|   The total number of objects stored in OptList.                                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected state.                                                                          |
//+=============================================================================================================+
static int ApolloLongOptArg__(struct ApolloOptRes *OptRes, struct ApolloOpt OptList[], size_t__ ListLen) {
	for (size_t__ Index = 0; Index < ListLen; Index += 1) {
		if (OptList[Index].LngOpt[0] != '-' || OptList[Index].LngOpt[1] != '-' || ApolloStrCmp__(&OptList[Index].LngOpt[2], &OptRes->Option[(OptRes->Option[2] == '/') ? 3 : 2]) != 0) {
			continue;
		}

		OptRes->Ident = OptList[Index].Ident;
		OptRes->Option = OptList[Index].LngOpt;

		switch (OptList[Index].HasArg) {
			case APOLLO_ARG_NOOPTARG:
				return APOLLO_EXIT_INVOPTARG;

			case APOLLO_ARG_OPTIONAL:
			case APOLLO_ARG_REQUIRED:
				if (OptRes->OptArg[0] == '\0') {
					return APOLLO_EXIT_MISOPTARG;
				}
				else {
					OptRes->OptLen += 1;
					return 0;
				}

			default:
				return APOLLO_EXIT_VIOLATION;
		}
	}

	return APOLLO_EXIT_INVLNGOPT;
}

//+=============================================================================================================+
//| Parses long options in the form --option argument, --/option argument, --option, --/option.                 |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - OptRes:                                                                                                   |
//|   The structure to store the parsed command line arguments into. OptRes must be passed in as a non-NULL     |
//|   pointer to a zero initialized ApolloOptRes structure.                                                     |
//|                                                                                                             |
//| - OptList:                                                                                                  |
//|   The array containing registered options. OptList must be passed in as a non-NULL pointer.                 |
//|                                                                                                             |
//| - ListLen:                                                                                                  |
//|   The total number of objects stored in OptList.                                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected state.                                                                          |
//+=============================================================================================================+
static int ApolloLongOption__(struct ApolloOptRes *OptRes, struct ApolloOpt OptList[], size_t__ ListLen) {
	for (size_t__ Index = 0; Index < ListLen; Index += 1) {
		if (OptList[Index].LngOpt[0] != '-' || OptList[Index].LngOpt[1] != '-' || ApolloStrCmp__(&OptList[Index].LngOpt[2], &OptRes->Option[(OptRes->Option[2] == '/') ? 3 : 2]) != 0) {
			continue;
		}

		OptRes->Buffer__[0] = '\0';
		OptRes->Ident = OptList[Index].Ident;
		OptRes->Option = OptList[Index].LngOpt;

		switch (OptList[Index].HasArg) {
			case APOLLO_ARG_OPTIONAL:
				if (OptRes->OptArg[0] != '\0' && OptRes->OptArg[0] != '-') {
					OptRes->OptInd += 1;
					OptRes->OptLen += 1;
					return 0;
				}
				// Fallthrough.

			case APOLLO_ARG_NOOPTARG:
				OptRes->OptArg = OptRes->Buffer__;
				OptRes->OptLen += 1;
				return 0;

			case APOLLO_ARG_REQUIRED:
				if (OptRes->OptArg[0] == '\0' || OptRes->OptArg[0] == '-') {
					return APOLLO_EXIT_MISOPTARG;
				}

				OptRes->OptInd += 1;
				OptRes->OptLen += 1;
				return 0;

			default:
				return APOLLO_EXIT_VIOLATION;
		}
	}

	return APOLLO_EXIT_INVLNGOPT;
}

//+=============================================================================================================+
//| Parses short options in the form -o=argument, -/o=argument, -vVo=argument, -/vVo=argument, ...              |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - OptRes:                                                                                                   |
//|   The structure to store the parsed command line arguments into. OptRes must be passed in as a non-NULL     |
//|   pointer to a zero initialized ApolloOptRes structure.                                                     |
//|                                                                                                             |
//| - OptList:                                                                                                  |
//|   The array containing registered options. OptList must be passed in as a non-NULL pointer.                 |
//|                                                                                                             |
//| - ListLen:                                                                                                  |
//|   The total number of objects stored in OptList.                                                            |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, this function will return a negative number that     |
//| corresponds to the detected state.                                                                          |
//+=============================================================================================================+
static int ApolloShortOption__(struct ApolloOptRes *OptRes, struct ApolloOpt OptList[], size_t__ ListLen) {
	char *Option = NULL__;

	for (size_t__ Index = 0; Index < ListLen; Index += 1) {
		if (OptList[Index].ShtOpt[0] != '-' || OptList[Index].ShtOpt[1] != OptRes->Option[OptRes->ShtInd__]) {
			continue;
		}

		Option = (char *)OptRes->Option;

		OptRes->Buffer__[0] = '\0';
		OptRes->Ident = OptList[Index].Ident;

		OptRes->Option = OptList[Index].ShtOpt;

		switch (OptList[Index].HasArg) {
			case APOLLO_ARG_NOOPTARG:
				switch (Option[OptRes->ShtInd__ + 1]) {
					case '=':
						OptRes->OptArg = &Option[OptRes->ShtInd__ + 2];
						return APOLLO_EXIT_INVOPTARG;

					case '\0':
						OptRes->OptInd += 1;
						OptRes->ShtLen__ = 0;
						// Fallthrough.

					default:
						OptRes->OptArg = "";
						OptRes->ShtInd__ += 1;
						OptRes->OptLen += 1;
						return 0;
				}

			case APOLLO_ARG_OPTIONAL:
				switch (Option[OptRes->ShtInd__ + 1]) {
					case '\0':
						if (OptRes->OptArg[0] == '\0' || OptRes->OptArg[0] == '-') {
							OptRes->OptArg = OptRes->Buffer__;
							OptRes->OptInd += 1;
						}
						else {
							OptRes->OptInd += 2;
						}

						OptRes->ShtLen__ = 0;
						OptRes->OptLen += 1;
						return 0;

					case '=':
						OptRes->OptArg = &Option[OptRes->ShtInd__ + 2];

						if (OptRes->OptArg[0] == '\0') {
							return APOLLO_EXIT_MISOPTARG;
						}

						OptRes->OptInd += 1;
						OptRes->ShtLen__ = 0;
						OptRes->OptLen += 1;
						return 0;

					default:
						OptRes->OptArg = &Option[OptRes->ShtInd__ + 1];
						OptRes->OptInd += 1;
						OptRes->ShtLen__ = 0;
						OptRes->OptLen += 1;
						return 0;
				}

			case APOLLO_ARG_REQUIRED:
				switch (Option[OptRes->ShtInd__ + 1]) {
					case '\0':
						if (OptRes->OptArg[0] == '\0' || OptRes->OptArg[0] == '-') {
							return APOLLO_EXIT_MISOPTARG;
						}

						OptRes->OptInd += 2;
						OptRes->ShtLen__ = 0;
						OptRes->OptLen += 1;
						return 0;

					case '=':
						OptRes->OptArg = &Option[OptRes->ShtInd__ + 2];

						if (OptRes->OptArg[0] == '\0') {
							return APOLLO_EXIT_MISOPTARG;
						}

						OptRes->OptInd += 1;
						OptRes->ShtLen__ = 0;
						OptRes->OptLen += 1;
						return 0;

					default:
						OptRes->OptArg = &Option[OptRes->ShtInd__ + 1];
						OptRes->OptInd += 1;
						OptRes->ShtLen__ = 0;
						OptRes->OptLen += 1;
						return 0;
				}

			default:
				return APOLLO_EXIT_VIOLATION;
		}
	}

	ApolloGetUtf8Char__(OptRes);
	OptRes->Option = OptRes->Buffer__;

	return APOLLO_EXIT_INVSHTOPT;
}

//+=============================================================================================================+
//| Parses the provided string for suboptions separated by the specified delimiter.                             |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - ArgRes:                                                                                                   |
//|   The structure to store the parsed suboption into. ArgRes must be passed in as a non-NULL pointer to a     |
//|   zero initialized ApolloArgRes structure.                                                                  |
//|                                                                                                             |
//| - OptArg:                                                                                                   |
//|   The string containing the suboptions to parse. OptArg must be passed in as a non-NULL pointer to a        |
//|   modifiable, NUL terminated string.                                                                        |
//|                                                                                                             |
//| - ArgList:                                                                                                  |
//|   The array containing registered suboptions. ArgList must be passed in as a non-NULL pointer.              |
//|                                                                                                             |
//| - ListLen:                                                                                                  |
//|   The total number of objects stored in ArgList.                                                            |
//|                                                                                                             |
//| - Delim:                                                                                                    |
//|   The seperator character to search for in OptArg.                                                          |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, or if OptArg has been parsed completely, this        |
//| function will return the APOLLO_EXIT_* constant that corresponds to the detected state.                     |
//+=============================================================================================================+
int ApolloParseArg(struct ApolloArgRes *ArgRes, char *OptArg, struct ApolloArg ArgList[], size_t__ ListLen, char Delim) {
	// NOTE: This is intentional. Your program SHOULD segfault if ArgRes is NULL.
	if (ArgRes->SubInd__ == 0 && ArgRes->SubLen__ == 0) {
		if (OptArg == NULL__ || ListLen == 0 || ArgList == NULL__) {
			return APOLLO_EXIT_VIOLATION;
		}

		ArgRes->SubLen__ = ApolloStrLen__(OptArg);

		if (ArgRes->SubLen__ == 0) {
			return APOLLO_EXIT_VIOLATION;
		}
	}

	for (ArgRes->SubOpt.Len = 0, ArgRes->SubOpt.Ptr = OptArg; ArgRes->SubInd__ < ArgRes->SubLen__ + 1; ArgRes->SubInd__ += 1) {
		if (ArgRes->SubInd__ != ArgRes->SubLen__ && OptArg[ArgRes->SubInd__] != Delim) {
			ArgRes->SubOpt.Len += 1;
			continue;
		}

		ArgRes->SubOpt.Ptr = &OptArg[ArgRes->SubInd__ - ArgRes->SubOpt.Len];

		if (ArgRes->SubOpt.Len != 0) {
			for (size_t__ Index = 0; Index < ListLen; Index += 1) {
				if (ArgRes->SubOpt.Len == ApolloStrLen__(ArgList[Index].SubOpt) && ApolloStrnCmp__(ArgRes->SubOpt.Ptr, ArgList[Index].SubOpt, ArgRes->SubOpt.Len) == 0) {
					ArgRes->Ident = ArgList[Index].Ident;
					ArgRes->SubInd__ += 1;
					return 0;
				}
			}
		}

		return APOLLO_EXIT_INVSUBOPT;
	}

	return (ArgRes->SubInd__ >= ArgRes->SubLen__) ? APOLLO_EXIT_NOFAILURE : APOLLO_EXIT_VIOLATION;
}

//+=============================================================================================================+
//| Command line argument parser.                                                                               |
//+=============================================================================================================+
//| PARAMETERS                                                                                                  |
//+=============================================================================================================+
//| - OptRes:                                                                                                   |
//|   The structure to store the parsed command line arguments into. OptRes must be passed in as a non-NULL     |
//|   pointer to a zero initialized ApolloOptRes structure.                                                     |
//|                                                                                                             |
//| - Argv:                                                                                                     |
//|   The array containing the command line arguments to parse. Argv must be passed in as a non-NULL pointer    |
//|   to a NULL terminated array of modifiable, NUL terminated strings.                                         |
//|                                                                                                             |
//| - Argc:                                                                                                     |
//|   The total number of objects stored in Argv.                                                               |
//|                                                                                                             |
//| - OptList:                                                                                                  |
//|   The array containing registered options. OptList must be passed in as a non-NULL pointer.                 |
//|                                                                                                             |
//| - ListLen:                                                                                                  |
//|   The total number of objects stored in OptList.                                                            |
//|                                                                                                             |
//| - Flag:                                                                                                     |
//|   APOLLO_PARSE_SUBCOMMAND                                                                                   |
//|   Stop parsing and immediately return if a non-option argument is detected.                                 |
//+=============================================================================================================+
//| RETURN VALUE                                                                                                |
//+=============================================================================================================+
//| This function will return 0 on success, and on errors, or if Argv has been parsed completely, this          |
//| function will return the APOLLO_EXIT_* constant that corresponds to the detected state.                     |
//+=============================================================================================================+
int ApolloParseOpt(struct ApolloOptRes *OptRes, char *Argv[], int Argc, struct ApolloOpt OptList[], size_t__ ListLen, unsigned int Flag) {
	// NOTE: This is intentional. Your program SHOULD segfault if OptRes is NULL.
	if (OptRes->OptInd == 0) {
		if (Argc <= 0 || Argv == NULL__ || ListLen == 0 || OptList == NULL__ || ApolloValidateArgv__(Argv, (size_t__)Argc) == -1) {
			return APOLLO_EXIT_VIOLATION;
		}

		OptRes->OptInd = 1;
	}

	char *CurOpt = NULL__;
	ptrdiff_t__ Error = 0;

RestartParser:
	if (OptRes->OptInd == (unsigned int)Argc) {
		OptRes->PosArg = Argv;
		return APOLLO_EXIT_NOFAILURE;
	}

	CurOpt = Argv[OptRes->OptInd];
	OptRes->Option = CurOpt;

	// A previously detected short option is still being parsed.
	if (OptRes->ShtLen__ != 0) {
		goto ResumeParsing;
	}

	if ((Flag & APOLLO_PARSE_SUBCOMMAND) == APOLLO_PARSE_SUBCOMMAND) {
		if (CurOpt[0] != '-' || CurOpt[1] == '\0') {
			OptRes->PosArg = &Argv[OptRes->OptInd];
			OptRes->PosLen = (unsigned int)Argc - OptRes->OptInd;
			return APOLLO_EXIT_NOFAILURE;
		}

		if (CurOpt[1] == '-' && CurOpt[2] == '\0') {
			OptRes->OptInd += 1;
			OptRes->PosArg = &Argv[OptRes->OptInd];
			OptRes->PosLen = (unsigned int)Argc - OptRes->OptInd;
			return APOLLO_EXIT_NOFAILURE;
		}
	}

	if (CurOpt[0] != '-' || CurOpt[1] == '\0') {
		Argv[OptRes->OptInd] = Argv[OptRes->PosLen];
		Argv[OptRes->PosLen] = CurOpt;
		OptRes->OptInd += 1;
		OptRes->PosLen += 1;
		goto RestartParser;
	}

	if (CurOpt[1] == '-' && CurOpt[2] == '\0') {
		OptRes->OptInd += 1;

		while (OptRes->OptInd < (unsigned int)Argc) {
			CurOpt = Argv[OptRes->OptInd];
			Argv[OptRes->OptInd] = Argv[OptRes->PosLen];
			Argv[OptRes->PosLen] = CurOpt;
			OptRes->OptInd += 1;
			OptRes->PosLen += 1;
		}

		OptRes->PosArg = Argv;
		return APOLLO_EXIT_NOFAILURE;
	}

	if (ApolloTrimStart__(CurOpt, '-')[0] == '\0') {
		return APOLLO_EXIT_INVLNGOPT;
	}

	if (CurOpt[1] == '-') {
		Error = ApolloGetPosition__(CurOpt, '=');

		if (Error != -1) {
			OptRes->OptArg = &CurOpt[(size_t__)Error + 1];
			CurOpt[(size_t__)Error] = '\0';
			Error = ApolloLongOptArg__(OptRes, OptList, ListLen);
		}
		else {
			OptRes->OptArg = (OptRes->OptInd + 1 < (unsigned int)Argc) ? Argv[OptRes->OptInd + 1] : OptRes->Buffer__;
			Error = ApolloLongOption__(OptRes, OptList, ListLen);
		}

		OptRes->OptInd += 1;

		if (Error == 0 && CurOpt[2] == '/') {
			OptRes->OptLen -= 1;
			goto RestartParser;
		}

		return (int)Error;
	}

	if (OptRes->ShtLen__ == 0) {
		OptRes->ShtLen__ = ApolloStrLen__(CurOpt);
		OptRes->ShtInd__ = (CurOpt[1] == '/' && OptRes->ShtLen__ != 2) ? 2 : 1;
	}

ResumeParsing:
	if (OptRes->ShtInd__ == OptRes->ShtLen__) {
		OptRes->ShtLen__ = 0;
		OptRes->OptInd += 1;
		goto RestartParser;
	}

	OptRes->OptArg = (OptRes->OptInd + 1 < (unsigned int)Argc) ? Argv[OptRes->OptInd + 1] : OptRes->Buffer__;
	Error = ApolloShortOption__(OptRes, OptList, ListLen);

	if (Error == 0 && CurOpt[1] == '/') {
		OptRes->OptLen -= 1;
		goto RestartParser;
	}

	return (int)Error;
}
