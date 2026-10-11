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

#include <Bifrost.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAIL "\n"

static void RunTest__(struct BifrostHeap Stack[]) {
	(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running ApolloParseOpt() basic tests.                                                                         |\n"
		"+===============================================================================================================+\n"
	);

	int Error = BifrostExecPath(&Stack[0]);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to resolve current executable filepath: %s.\n", strerror(-Error));
		return;
	}

	Error = BifrostDirname(&Stack[1], Stack[0].Ptr);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[1], STDERR_FILENO, 0, "Failed to extract '%s' basename: %s.\n", Stack[0].Ptr, strerror(-Error));
		return;
	}

	if (Stack[1].Ptr[Stack[1].Len - 1] == BIFROST_PATHSEP[0]) {
		Stack[1].Ptr[Stack[1].Len -= 1] = '\0';
	}

	Error = BifrostHeapAppend(&Stack[1], "%s%s", BIFROST_PATHSEP, "Basic");

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to append test executable filepath: %s.\n", strerror(-Error));
		return;
	}

	//+=====================================================================================================+
	//| Basic --help.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", NULL },
		NULL,
		NULL,
		"",
		"Basic: Missing arguments" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Basic --/help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Basic: Missing options" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Basic --/.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--/", NULL },
		NULL,
		NULL,
		"",
		"Basic: Unrecognized option '--/'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic -/.                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-/", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid option -- '/'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --.                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", NULL },
		NULL,
		NULL,
		"",
		"Basic: Missing options" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Basic --never-matched=ersta.                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--never-matched=ersta", NULL },
		NULL,
		NULL,
		"",
		"Basic: Unrecognized option '--never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --never-matched=ersta.                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-nersta", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --never-matched.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--never-matched", NULL },
		NULL,
		NULL,
		"",
		"Basic: Unrecognized option '--never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --never-matched.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-n", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --/never-matched.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--/never-matched", NULL },
		NULL,
		NULL,
		"",
		"Basic: Unrecognized option '--/never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --/never-matched.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-/n", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --tower=sd.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--tower=sd", NULL },
		NULL,
		NULL,
		"",
		"Basic: Unrecognized option '--tower'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --heling=s.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--heling=s", NULL },
		NULL,
		NULL,
		"",
		"Basic: Unrecognized option '--heling'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --help -kppow -y12 -\xFF.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "-kppow", "-y12", "-\xFF", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid option -- '\uFFFD'" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: 'pow'" TAIL
		"Basic: Option: '-y' Argument: '12'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --help -kppow -y12 -kkd=k\xFF.                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "-kppow", "-y12", "-kkd=k\xFF", NULL },
		NULL,
		NULL,
		"",
		"Basic: '-d' does not accept any arguments but 'k\xFF' was supplied" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: 'pow'" TAIL
		"Basic: Option: '-y' Argument: '12'" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic -<UTF-8 CHARACTER>.                                                                           |
	//+=====================================================================================================+
	{
		struct TestUnicode { char **Inp; const char *Out; } Args[] = {
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-}", NULL },
				.Out = "Basic: Invalid option -- '}'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-€", NULL },
				.Out = "Basic: Invalid option -- '€'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-߿", NULL },
				.Out = "Basic: Invalid option -- '߿'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-ࠀ", NULL },
				.Out = "Basic: Invalid option -- 'ࠀ'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-က", NULL },
				.Out = "Basic: Invalid option -- 'က'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-쿿", NULL },
				.Out = "Basic: Invalid option -- '쿿'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-퀀", NULL },
				.Out = "Basic: Invalid option -- '퀀'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-ퟀ", NULL },
				.Out = "Basic: Invalid option -- 'ퟀ'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-\uE000", NULL },
				.Out = "Basic: Invalid option -- '\uE000'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-\uFFFF", NULL },
				.Out = "Basic: Invalid option -- '\uFFFF'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-𐀀", NULL },
				.Out = "Basic: Invalid option -- '𐀀'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-𘚟", NULL },
				.Out = "Basic: Invalid option -- '𘚟'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-■", NULL },
				.Out = "Basic: Invalid option -- '■'" TAIL,
			},
		};

		for (size_t Index = 0; Index < sizeof(Args) / sizeof(Args[0]); Index += 1) {
			BifrostTestBin(
				&Stack[0],
				Args[Index].Inp,
				NULL,
				NULL,
				"",
				Args[Index].Out,
				"",
				2
			);
		}
	}

	//+=====================================================================================================+
	//| Basic test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help=--testing=1212 -kdp23 \         |
	//| -- broken_symlink_copy.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "--help=--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: '--help' does not accept any arguments but '--testing=1212' was supplied" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: 'pow'" TAIL
		"Basic: Option: '-p' Argument: '12'" TAIL
		"Basic: Option: '-p' Argument: '1445'" TAIL
		"Basic: Option: '-p' Argument: '56675'" TAIL
		"Basic: Option: '-y' Argument: '-23'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 -d=testing=1212 -kdp23 -- \            |
	//| broken_symlink_copy.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "-d=testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: '-d' does not accept any arguments but 'testing=1212' was supplied" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: 'pow'" TAIL
		"Basic: Option: '-p' Argument: '12'" TAIL
		"Basic: Option: '-p' Argument: '1445'" TAIL
		"Basic: Option: '-p' Argument: '56675'" TAIL
		"Basic: Option: '-y' Argument: '-23'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 -d-testing=1212 -kdp23 -- \            |
	//| broken_symlink_copy.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "-d-testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid option -- '-'" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: 'pow'" TAIL
		"Basic: Option: '-p' Argument: '12'" TAIL
		"Basic: Option: '-p' Argument: '1445'" TAIL
		"Basic: Option: '-p' Argument: '56675'" TAIL
		"Basic: Option: '-y' Argument: '-23'" TAIL
		"Basic: Option: '-d' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --help -kppow -y --disable --testing=1212 -kdp23 -- broken_symlink_copy.                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "-kppow", "-y", "--disable", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: An argument is required for '-y' but none was supplied" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: 'pow'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --help -kdp23 --testing -- broken_symlink_copy.                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "-kdp23", "--testing", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: An argument is required for '--testing' but none was supplied" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-d' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: '23'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --help -kdp23 --/testing -- broken_symlink_copy.                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--/help", "-/kdp23", "--/testing", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: An argument is required for '--testing' but none was supplied" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --help -/kdp23 --/testing -- broken_symlink_copy.                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--/help", "-/kdp", "--/testing", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: An argument is required for '-p' but none was supplied" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --help -p12 -p 1445 -p=56675 -y=-23 --testing= 1212 -kdp23 -- broken_symlink_copy.            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "-p12", "-p", "1445", "-p=56675", "-y=-23", "--testing=", "1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: An argument is required for '--testing' but none was supplied" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: '12'" TAIL
		"Basic: Option: '-p' Argument: '1445'" TAIL
		"Basic: Option: '-p' Argument: '56675'" TAIL
		"Basic: Option: '-y' Argument: '-23'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --help -p12 -p 1445 -p=56675 -y=-23 -y= 1212 -kdp23 -- broken_symlink_copy.                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "-p12", "-p", "1445", "-p=56675", "-y=-23", "-y=", "1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: An argument is required for '-y' but none was supplied" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: '12'" TAIL
		"Basic: Option: '-p' Argument: '1445'" TAIL
		"Basic: Option: '-p' Argument: '56675'" TAIL
		"Basic: Option: '-y' Argument: '-23'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --help -p12 -p 1445 -p=56675 -y=-23 -kdy= 1212 -kdp23 -- broken_symlink_copy.                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "-p12", "-p", "1445", "-p=56675", "-y=-23", "-kdy=", "1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: An argument is required for '-y' but none was supplied" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: '12'" TAIL
		"Basic: Option: '-p' Argument: '1445'" TAIL
		"Basic: Option: '-p' Argument: '56675'" TAIL
		"Basic: Option: '-y' Argument: '-23'" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-d' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic test_string --help --testing -1212 -kdp23 -- broken_symlink_copy.                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "test_string", "--help", "--testing", "-1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: An argument is required for '--testing' but none was supplied" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --help --testing1212 -kdp23 -- broken_symlink_copy.                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "--testing1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: Unrecognized option '--testing1212'" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --help --testing-1212 -kdp23 -- broken_symlink_copy.                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "--testing-1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: Unrecognized option '--testing-1212'" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic test_string --help -kppow -p12 -p 1445 -p=56675 '-- ' -y=-23 --help --testing=1212 \          |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-- ", "-y=-23", "--help", "--testing=1212", "-kdp23", "--" "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: Unrecognized option '-- '" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: 'pow'" TAIL
		"Basic: Option: '-p' Argument: '12'" TAIL
		"Basic: Option: '-p' Argument: '1445'" TAIL
		"Basic: Option: '-p' Argument: '56675'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic test_string --help -kppow -p12 -p 1445 -p=56675 '- ' -y=-23 --help --testing=1212 \           |
	//| -kdp23 -- broken_symlink_copy.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "- ", "-y=-23", "--help", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid option -- ' '" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: 'pow'" TAIL
		"Basic: Option: '-p' Argument: '12'" TAIL
		"Basic: Option: '-p' Argument: '1445'" TAIL
		"Basic: Option: '-p' Argument: '56675'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic test_string --help -kppow -p12 -p 1445 -2p=56675 -y=-23 --help --testing=1212 -kdp23 \        |
	//| -- broken_symlink_copy.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-2p=56675", "-y=-23", "--help", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid option -- '2'" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: 'pow'" TAIL
		"Basic: Option: '-p' Argument: '12'" TAIL
		"Basic: Option: '-p' Argument: '1445'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic.                                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, NULL },
		NULL,
		NULL,
		"",
		"Basic: Missing options" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Basic test_string.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "test_string", NULL },
		NULL,
		NULL,
		"",
		"",
		"Basic: Argument [0]: 'test_string'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Basic --help.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", NULL },
		NULL,
		NULL,
		"",
		"Basic: Missing arguments" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Basic test_string --help -kppow -p12 -p 1445 -p=56675 - -y=-23 --help --testing=1212 -kdp23 \       |
	//|  -- broken_symlink_copy.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-", "-y=-23", "--help", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"",
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: 'pow'" TAIL
		"Basic: Option: '-p' Argument: '12'" TAIL
		"Basic: Option: '-p' Argument: '1445'" TAIL
		"Basic: Option: '-p' Argument: '56675'" TAIL
		"Basic: Option: '-y' Argument: '-23'" TAIL
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '--testing' Argument: '1212'" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-d' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: '23'" TAIL
		"Basic: Argument [0]: 'test_string'" TAIL
		"Basic: Argument [1]: '-'" TAIL
		"Basic: Argument [2]: 'broken_symlink_copy'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Basic test_string --help -kppow -p12 -p 1445 -y=-23 --help peeking --testing=1212 -kdp23 -- \       |
	//| broken_symlink_copy.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "--help", "peeking", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"",
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: 'pow'" TAIL
		"Basic: Option: '-p' Argument: '12'" TAIL
		"Basic: Option: '-p' Argument: '1445'" TAIL
		"Basic: Option: '-p' Argument: '56675'" TAIL
		"Basic: Option: '-y' Argument: '-23'" TAIL
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Option: '--testing' Argument: '1212'" TAIL
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-d' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: '23'" TAIL
		"Basic: Argument [0]: 'test_string'" TAIL
		"Basic: Argument [1]: 'peeking'" TAIL
		"Basic: Argument [2]: 'broken_symlink_copy'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Basic test_string --/help -kppow -/p12 -/p 1445 -/p=56675 -/y=-23 --help peeking \                  |
	//| --/testing=1212 -/kdp23 -- broken_symlink_copy.                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "test_string", "--/help", "-kppow", "-/p12", "-/p", "1445", "-/p=56675", "-/y=-23", "--help", "peeking", "--/testing=1212", "-/kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"",
		"Basic: Option: '-k' Argument: ''" TAIL
		"Basic: Option: '-p' Argument: 'pow'" TAIL
		"Basic: Option: '--help' Argument: ''" TAIL
		"Basic: Argument [0]: 'test_string'" TAIL
		"Basic: Argument [1]: 'peeking'" TAIL
		"Basic: Argument [2]: 'broken_symlink_copy'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Basic -- --help --testing 1212 -kdp23 -- broken_symlink_copy.                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "--help", "--testing", "1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		NULL,
		NULL,
		"",
		"",
		"Basic: Argument [0]: '--help'" TAIL
		"Basic: Argument [1]: '--testing'" TAIL
		"Basic: Argument [2]: '1212'" TAIL
		"Basic: Argument [3]: '-kdp23'" TAIL
		"Basic: Argument [4]: '--'" TAIL
		"Basic: Argument [5]: 'broken_symlink_copy'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Basic --aruba 1212 --aruba=1223 --aruba --aruba --aruba=-12 --aruba.                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--aruba", "1212", "--aruba=1223", "--aruba", "--aruba", "--aruba=-12", "--aruba", NULL },
		NULL,
		NULL,
		"",
		"Basic: Missing arguments" TAIL,
		"Basic: Option: '--aruba' Argument: '1212'" TAIL
		"Basic: Option: '--aruba' Argument: '1223'" TAIL
		"Basic: Option: '--aruba' Argument: ''" TAIL
		"Basic: Option: '--aruba' Argument: ''" TAIL
		"Basic: Option: '--aruba' Argument: '-12'" TAIL
		"Basic: Option: '--aruba' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Basic -e 1212 -e=1223 -e2323 -ee -e -e=-12 -e.                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-e", "1212", "-e=1223", "-e2323", "-ee", "-e", "-e=-12", "-e", NULL },
		NULL,
		NULL,
		"",
		"Basic: Missing arguments" TAIL,
		"Basic: Option: '-e' Argument: '1212'" TAIL
		"Basic: Option: '-e' Argument: '1223'" TAIL
		"Basic: Option: '-e' Argument: '2323'" TAIL
		"Basic: Option: '-e' Argument: 'e'" TAIL
		"Basic: Option: '-e' Argument: ''" TAIL
		"Basic: Option: '-e' Argument: '-12'" TAIL
		"Basic: Option: '-e' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Basic --parse-arg .                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "", NULL },
		NULL,
		NULL,
		"",
		"Basic: An argument is required for '--parse-arg' but none was supplied" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --parse-arg a.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "a", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid suboption 'a' in directive '--parse-arg:a'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --parse-arg al.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "al", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid suboption 'al' in directive '--parse-arg:al'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --parse-arg alll.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "alll", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid suboption 'alll' in directive '--parse-arg:alll'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --parse-arg stder.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "stder", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid suboption 'stder' in directive '--parse-arg:stder'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --parse-arg stderrr.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "stderrr", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid suboption 'stderrr' in directive '--parse-arg:stderrr'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --parse-arg stderr.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "stderr", NULL },
		NULL,
		NULL,
		"",
		"Basic: Missing arguments" TAIL,
		"Basic: Option: '--parse-arg', SubOpt: 'stderr'" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Basic --parse-arg all,stderr.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "all,stderr", NULL },
		NULL,
		NULL,
		"",
		"Basic: Missing arguments" TAIL,
		"Basic: Option: '--parse-arg', SubOpt: 'all'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'stderr'" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Basic --parse-arg stderr,all.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "stderr,all", NULL },
		NULL,
		NULL,
		"",
		"Basic: Missing arguments" TAIL,
		"Basic: Option: '--parse-arg', SubOpt: 'stderr'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'all'" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Basic --parse-arg stderr,all,.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "stderr,all,", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid suboption '' in directive '--parse-arg:stderr,all,'" TAIL,
		"Basic: Option: '--parse-arg', SubOpt: 'stderr'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'all'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --parse-arg stderr,all,unknown.                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "stderr,all,unknown", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid suboption 'unknown' in directive '--parse-arg:stderr,all,unknown'" TAIL,
		"Basic: Option: '--parse-arg', SubOpt: 'stderr'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'all'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --parse-arg stderr,,all,unknown.                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "stderr,,all,unknown", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid suboption '' in directive '--parse-arg:stderr,,all,unknown'" TAIL,
		"Basic: Option: '--parse-arg', SubOpt: 'stderr'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --parse-arg stderr,all, --parse-arg stdout --parse-arg=all,stderr,stdout.                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "stderr,all", "--parse-arg", "stdout", "--parse-arg=all,stderr,stdout", NULL },
		NULL,
		NULL,
		"",
		"Basic: Missing arguments" TAIL,
		"Basic: Option: '--parse-arg', SubOpt: 'stderr'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'all'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'stdout'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'all'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'stderr'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'stdout'" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Basic --parse-arg stdout,stderr,stderr,stdout,all,all,all,.                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--parse-arg", "stdout,stderr,stderr,stdout,all,all,all,", NULL },
		NULL,
		NULL,
		"",
		"Basic: Invalid suboption '' in directive '--parse-arg:stdout,stderr,stderr,stdout,all,all,all,'" TAIL,
		"Basic: Option: '--parse-arg', SubOpt: 'stdout'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'stderr'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'stderr'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'stdout'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'all'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'all'" TAIL
		"Basic: Option: '--parse-arg', SubOpt: 'all'" TAIL,
		2
	);
}

int main(void) {
	struct BifrostHeap Stack[] = {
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

	RunTest__(Stack);

	for (size_t Index = 0; Index < sizeof(Stack) / sizeof(Stack[0]); Index += 1) {
		BifrostMemFree(Stack[Index].Ptr, Stack[Index].Cap, 1, BIFROST_MEM_ZEROED);
	}

	return 0;
}
