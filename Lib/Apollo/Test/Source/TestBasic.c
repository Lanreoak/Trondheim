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

#if defined(_WIN32)
	#define BIN "./Build/Basic.exe"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/Basic"
	#define TAIL "\n"
#endif

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running ApolloParseOpt() basic tests.                                                                         |\n"
		"+===============================================================================================================+\n"
	);

	//+=====================================================================================================+
	//| Basic --help.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
		"",
		"Basic: Missing arguments" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Basic --/help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", NULL },
		"",
		"Basic: Missing options" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Basic --/.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/", NULL },
		"",
		"Basic: Unrecognized option '--/'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic -/.                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/", NULL },
		"",
		"Basic: Invalid option -- '/'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --.                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", NULL },
		"",
		"Basic: Missing options" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Basic --never-matched=ersta.                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--never-matched=ersta", NULL },
		"",
		"Basic: Unrecognized option '--never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --never-matched=ersta.                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-nersta", NULL },
		"",
		"Basic: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --never-matched.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--never-matched", NULL },
		"",
		"Basic: Unrecognized option '--never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --never-matched.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", NULL },
		"",
		"Basic: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --/never-matched.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/never-matched", NULL },
		"",
		"Basic: Unrecognized option '--/never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --/never-matched.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/n", NULL },
		"",
		"Basic: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --tower=sd.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--tower=sd", NULL },
		"",
		"Basic: Unrecognized option '--tower'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --heling=s.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--heling=s", NULL },
		"",
		"Basic: Unrecognized option '--heling'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --help -kppow -y12 -\xFF.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "-kppow", "-y12", "-\xFF", NULL },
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
		Heap,
		(char *[]) { BIN, "--help", "-kppow", "-y12", "-kkd=k\xFF", NULL },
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
				.Inp = (char *[]) { BIN, "-}", NULL },
				.Out = "Basic: Invalid option -- '}'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-€", NULL },
				.Out = "Basic: Invalid option -- '€'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-߿", NULL },
				.Out = "Basic: Invalid option -- '߿'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-ࠀ", NULL },
				.Out = "Basic: Invalid option -- 'ࠀ'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-က", NULL },
				.Out = "Basic: Invalid option -- 'က'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-쿿", NULL },
				.Out = "Basic: Invalid option -- '쿿'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-퀀", NULL },
				.Out = "Basic: Invalid option -- '퀀'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-ퟀ", NULL },
				.Out = "Basic: Invalid option -- 'ퟀ'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-\uE000", NULL },
				.Out = "Basic: Invalid option -- '\uE000'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-\uFFFF", NULL },
				.Out = "Basic: Invalid option -- '\uFFFF'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-𐀀", NULL },
				.Out = "Basic: Invalid option -- '𐀀'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-𘚟", NULL },
				.Out = "Basic: Invalid option -- '𘚟'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-■", NULL },
				.Out = "Basic: Invalid option -- '■'" TAIL,
			},
		};

		for (size_t Index = 0; Index < sizeof(Args) / sizeof(Args[0]); Index += 1) {
			BifrostTestBin(Heap, Args[Index].Inp, "", Args[Index].Out, "", 2);
		}
	}

	//+=====================================================================================================+
	//| Basic test_string --help -kppow -p12 -p 1445 -p=56675 -y=-23 --help=--testing=1212 -kdp23 \         |
	//| -- broken_symlink_copy.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "--help=--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "-d=testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "-d-testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "--help", "-kppow", "-y", "--disable", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "--help", "-kdp23", "--testing", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "--/help", "-/kdp23", "--/testing", "--", "broken_symlink_copy", NULL },
		"",
		"Basic: An argument is required for '--testing' but none was supplied" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --help -/kdp23 --/testing -- broken_symlink_copy.                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", "-/kdp", "--/testing", "--", "broken_symlink_copy", NULL },
		"",
		"Basic: An argument is required for '-p' but none was supplied" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Basic --help -p12 -p 1445 -p=56675 -y=-23 --testing= 1212 -kdp23 -- broken_symlink_copy.            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "-p12", "-p", "1445", "-p=56675", "-y=-23", "--testing=", "1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "--help", "-p12", "-p", "1445", "-p=56675", "-y=-23", "-y=", "1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "--help", "-p12", "-p", "1445", "-p=56675", "-y=-23", "-kdy=", "1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "test_string", "--help", "--testing", "-1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"Basic: An argument is required for '--testing' but none was supplied" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --help --testing1212 -kdp23 -- broken_symlink_copy.                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "--testing1212", "-kdp23", "--", "broken_symlink_copy", NULL },
		"",
		"Basic: Unrecognized option '--testing1212'" TAIL,
		"Basic: Option: '--help' Argument: ''" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Basic --help --testing-1212 -kdp23 -- broken_symlink_copy.                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "--testing-1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-- ", "-y=-23", "--help", "--testing=1212", "-kdp23", "--" "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "- ", "-y=-23", "--help", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-2p=56675", "-y=-23", "--help", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, NULL },
		"",
		"Basic: Missing options" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Basic test_string.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "test_string", NULL },
		"",
		"",
		"Basic: Argument [0]: 'test_string'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Basic --help.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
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
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-", "-y=-23", "--help", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "test_string", "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "--help", "peeking", "--testing=1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "test_string", "--/help", "-kppow", "-/p12", "-/p", "1445", "-/p=56675", "-/y=-23", "--help", "peeking", "--/testing=1212", "-/kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "--", "--help", "--testing", "1212", "-kdp23", "--", "broken_symlink_copy", NULL },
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
		Heap,
		(char *[]) { BIN, "--aruba", "1212", "--aruba=1223", "--aruba", "--aruba", "--aruba=-12", "--aruba", NULL },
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
		Heap,
		(char *[]) { BIN, "-e", "1212", "-e=1223", "-e2323", "-ee", "-e", "-e=-12", "-e", NULL },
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
}

int main(void) {
	struct BifrostHeap Heap = { 0 };
	return RunTest__(&Heap), BifrostMemFree(Heap.Ptr, Heap.Cap, 1, BIFROST_MEM_ZEROED), 0;
}
