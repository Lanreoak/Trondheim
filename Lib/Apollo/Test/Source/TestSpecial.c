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
	#define BIN "./Build/Special.exe"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/Special"
	#define TAIL "\n"
#endif

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running ApolloParseOpt() subcommand tests.                                                                    |\n"
		"+===============================================================================================================+\n"
	);

	//+=====================================================================================================+
	//| Special commit --help.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Commit", "--help", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing arguments" TAIL,
		"Commit: Option: '--help' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Special commit --/help.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Commit", "--/help", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing options" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Special --/.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/", NULL },
		NULL,
		NULL,
		"",
		"Special: Unrecognized option '--/'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Special -/.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/", NULL },
		NULL,
		NULL,
		"",
		"Special: Invalid option -- '/'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Special --.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", NULL },
		NULL,
		NULL,
		"",
		"Special: Missing arguments" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Special Commit --.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Commit", "--", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing options" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Special --never-matched=ersta.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--never-matched", "ersta", NULL },
		NULL,
		NULL,
		"",
		"Special: Unrecognized option '--never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Special --never-matched=ersta.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n=ersta", NULL },
		NULL,
		NULL,
		"",
		"Special: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Special --never-matched.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--never-matched", NULL },
		NULL,
		NULL,
		"",
		"Special: Unrecognized option '--never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Special --never-matched.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", NULL },
		NULL,
		NULL,
		"",
		"Special: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Special --/never-matched.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/never-matched", NULL },
		NULL,
		NULL,
		"",
		"Special: Unrecognized option '--/never-matched'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Special --/never-matched.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/n", NULL },
		NULL,
		NULL,
		"",
		"Special: Invalid option -- 'n'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Special --tower=sd.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--tower=sd", NULL },
		NULL,
		NULL,
		"",
		"Special: Unrecognized option '--tower'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Special --heling=s.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--heling=s", NULL },
		NULL,
		NULL,
		"",
		"Special: Unrecognized option '--heling'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Special -<UTF-8 CHARACTER>.                                                                         |
	//+=====================================================================================================+
	{
		struct TestUnicode { char **Inp; const char *Out; } Args[] = {
			{
				.Inp = (char *[]) { BIN, "-}", NULL },
				.Out = "Special: Invalid option -- '}'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-€", NULL },
				.Out = "Special: Invalid option -- '€'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-߿", NULL },
				.Out = "Special: Invalid option -- '߿'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-ࠀ", NULL },
				.Out = "Special: Invalid option -- 'ࠀ'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-က", NULL },
				.Out = "Special: Invalid option -- 'က'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-쿿", NULL },
				.Out = "Special: Invalid option -- '쿿'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-퀀", NULL },
				.Out = "Special: Invalid option -- '퀀'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-ퟀ", NULL },
				.Out = "Special: Invalid option -- 'ퟀ'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-\uE000", NULL },
				.Out = "Special: Invalid option -- '\uE000'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-\uFFFF", NULL },
				.Out = "Special: Invalid option -- '\uFFFF'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-𐀀", NULL },
				.Out = "Special: Invalid option -- '𐀀'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-𘚟", NULL },
				.Out = "Special: Invalid option -- '𘚟'" TAIL,
			},
			{
				.Inp = (char *[]) { BIN, "-■", NULL },
				.Out = "Special: Invalid option -- '■'" TAIL,
			},
		};

		for (size_t Index = 0; Index < sizeof(Args) / sizeof(Args[0]); Index += 1) {
			BifrostTestBin(
				Heap,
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
	//| Special test_string --help -kppow -p12 -p 1445 -r=56675 -y=-23 --help peeking \                     |
	//| --testing=1212 -kdp23 -- broken_symlink_copy.                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "--help", "--testing=1212", "-kdp23", NULL },
		NULL,
		NULL,
		"",
		"Special: Missing arguments" TAIL,
		"Special: Option: '--help' Argument: ''" TAIL
		"Special: Option: '-k' Argument: ''" TAIL
		"Special: Option: '-p' Argument: 'pow'" TAIL
		"Special: Option: '-p' Argument: '12'" TAIL
		"Special: Option: '-p' Argument: '1445'" TAIL
		"Special: Option: '-p' Argument: '56675'" TAIL
		"Special: Option: '-y' Argument: '-23'" TAIL
		"Special: Option: '--help' Argument: ''" TAIL
		"Special: Option: '--testing' Argument: '1212'" TAIL
		"Special: Option: '-k' Argument: ''" TAIL
		"Special: Option: '-d' Argument: ''" TAIL
		"Special: Option: '-p' Argument: '23'" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Special --/help -/kppow -/p12 -p 1445 -/p=56675 -y=-23 --/help --testing=1212 -/kdp23.              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", "-/kppow", "-/p12", "-p", "1445", "-/p=56675", "-y=-23", "--/help", "--testing=1212", "-/kdp23", NULL },
		NULL,
		NULL,
		"",
		"Special: Missing arguments" TAIL,
		"Special: Option: '-p' Argument: '1445'" TAIL
		"Special: Option: '-y' Argument: '-23'" TAIL
		"Special: Option: '--testing' Argument: '1212'" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Special -- --■.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--■", NULL },
		NULL,
		NULL,
		"",
		"Special: '--■' is not a built in program" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Special -- --.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--", NULL },
		NULL,
		NULL,
		"",
		"Special: '--' is not a built in program" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Special -- -.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "-", NULL },
		NULL,
		NULL,
		"",
		"Special: '-' is not a built in program" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Special -.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-", NULL },
		NULL,
		NULL,
		"",
		"Special: '-' is not a built in program" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Special Commit --help.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Commit", "--help", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing arguments" TAIL,
		"Commit: Option: '--help' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Special -- Commit --help.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "Commit", "--help", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing arguments" TAIL,
		"Commit: Option: '--help' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Special --help Commit.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "Commit", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing options" TAIL,
		"Special: Option: '--help' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Special --help -- Commit.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "--", "Commit", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing options" TAIL,
		"Special: Option: '--help' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Special --help Commit --something.                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "Commit", "--something", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing arguments" TAIL,
		"Special: Option: '--help' Argument: ''" TAIL
		"Commit: Option: '--something' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Special --help -- Commit --something.                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", "--", "Commit", "--something", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing arguments" TAIL,
		"Special: Option: '--help' Argument: ''" TAIL
		"Commit: Option: '--something' Argument: ''" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Special -- --help -- Commit --something.                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "--help", "--", "Commit", "--something", NULL },
		NULL,
		NULL,
		"",
		"Special: '--help' is not a built in program" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Special -- Commit -- --help --something.                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "Commit", "--", "--help", "--something", NULL },
		NULL,
		NULL,
		"",
		"",
		"Commit: Argument [0]: '--help'" TAIL
		"Commit: Argument [1]: '--something'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Special -- Commit -sh -- --help --something.                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "Commit", "-sh", "--", "--help", "--something", NULL },
		NULL,
		NULL,
		"",
		"",
		"Commit: Option: '-s' Argument: ''" TAIL
		"Commit: Option: '-h' Argument: ''" TAIL
		"Commit: Argument [0]: '--help'" TAIL
		"Commit: Argument [1]: '--something'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Special.                                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, NULL },
		NULL,
		NULL,
		"",
		"Special: Missing arguments" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Special Commit sd -.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "Commit", "sd", "-", NULL },
		NULL,
		NULL,
		"",
		"",
		"Commit: Argument [0]: 'sd'" TAIL
		"Commit: Argument [1]: '-'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Special -- Commit sd -.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", "Commit", "sd", "-", NULL },
		NULL,
		NULL,
		"",
		"",
		"Commit: Argument [0]: 'sd'" TAIL
		"Commit: Argument [1]: '-'" TAIL,
		0
	);
}

int main(void) {
	struct BifrostHeap Heap = { 0 };
	return RunTest__(&Heap), BifrostMemFree(Heap.Ptr, Heap.Cap, 1, BIFROST_MEM_ZEROED), 0;
}
