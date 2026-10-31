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
		"| Running ApolloParseOpt() subcommand tests.                                                                    |\n"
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

	Error = BifrostHeapAppend(&Stack[1], "%s%s", (Stack[1].Ptr[Stack[1].Len - 1] == BIFROST_PATHSEP[0]) ? "" : BIFROST_PATHSEP, "Special");

	if (Error < 0) {
		(void)BifrostHeapWrite(&Stack[0], STDERR_FILENO, 0, "Failed to append test executable filepath: %s.\n", strerror(-Error));
		return;
	}

	//+=====================================================================================================+
	//| Special commit --help.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--/help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--/", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-/", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--never-matched", "ersta", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-n=ersta", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--never-matched", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-n", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--/never-matched", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-/n", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--tower=sd", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--heling=s", NULL },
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
				.Inp = (char *[]) { Stack[1].Ptr, "-}", NULL },
				.Out = "Special: Invalid option -- '}'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-€", NULL },
				.Out = "Special: Invalid option -- '€'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-߿", NULL },
				.Out = "Special: Invalid option -- '߿'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-ࠀ", NULL },
				.Out = "Special: Invalid option -- 'ࠀ'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-က", NULL },
				.Out = "Special: Invalid option -- 'က'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-쿿", NULL },
				.Out = "Special: Invalid option -- '쿿'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-퀀", NULL },
				.Out = "Special: Invalid option -- '퀀'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-ퟀ", NULL },
				.Out = "Special: Invalid option -- 'ퟀ'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-\uE000", NULL },
				.Out = "Special: Invalid option -- '\uE000'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-\uFFFF", NULL },
				.Out = "Special: Invalid option -- '\uFFFF'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-𐀀", NULL },
				.Out = "Special: Invalid option -- '𐀀'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-𘚟", NULL },
				.Out = "Special: Invalid option -- '𘚟'" TAIL,
			},
			{
				.Inp = (char *[]) { Stack[1].Ptr, "-■", NULL },
				.Out = "Special: Invalid option -- '■'" TAIL,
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
	//| Special test_string --help -kppow -p12 -p 1445 -r=56675 -y=-23 --help peeking \                     |
	//| --testing=1212 -kdp23 -- broken_symlink_copy.                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "-kppow", "-p12", "-p", "1445", "-p=56675", "-y=-23", "--help", "--testing=1212", "-kdp23", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--/help", "-/kppow", "-/p12", "-p", "1445", "-/p=56675", "-y=-23", "--/help", "--testing=1212", "-/kdp23", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "--■", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "--", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "-", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "-", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "Commit", "--help", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "Commit", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "--", "Commit", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "Commit", "--something", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--help", "--", "Commit", "--something", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "--help", "--", "Commit", "--something", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "Commit", "--", "--help", "--something", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "Commit", "-sh", "--", "--help", "--something", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "sd", "-", NULL },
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
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "--", "Commit", "sd", "-", NULL },
		NULL,
		NULL,
		"",
		"",
		"Commit: Argument [0]: 'sd'" TAIL
		"Commit: Argument [1]: '-'" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Commit --parse-arg .                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "", NULL },
		NULL,
		NULL,
		"",
		"Commit: An argument is required for '--parse-arg' but none was supplied" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Commit --parse-arg m.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "m", NULL },
		NULL,
		NULL,
		"",
		"Commit: Invalid suboption 'm' in directive '--parse-arg:m'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Commit --parse-arg mo.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "-pmo", NULL },
		NULL,
		NULL,
		"",
		"Commit: Invalid suboption 'mo' in directive '-p:mo'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Commit --parse-arg mod.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "-p=mod", NULL },
		NULL,
		NULL,
		"",
		"Commit: Invalid suboption 'mod' in directive '-p:mod'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Commit --parse-arg modee.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "-p", "modee", NULL },
		NULL,
		NULL,
		"",
		"Commit: Invalid suboption 'modee' in directive '-p:modee'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Commit --parse-arg ftim.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "ftim", NULL },
		NULL,
		NULL,
		"",
		"Commit: Invalid suboption 'ftim' in directive '--parse-arg:ftim'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Commit --parse-arg ftimee.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "ftimee", NULL },
		NULL,
		NULL,
		"",
		"Commit: Invalid suboption 'ftimee' in directive '--parse-arg:ftimee'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Commit --parse-arg owner.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "owner", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing arguments" TAIL,
		"Commit: Option: '--parse-arg', SubOpt: 'owner'" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Commit --parse-arg ftime,mode.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "ftime,mode", NULL },
		NULL,
		NULL,
		"",
		"Commit: Invalid suboption 'ftime,mode' in directive '--parse-arg:ftime,mode'" TAIL,
		"",
		2
	);

	//+=====================================================================================================+
	//| Commit --parse-arg ftime:mode.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "ftime:mode", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing arguments" TAIL,
		"Commit: Option: '--parse-arg', SubOpt: 'ftime'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'mode'" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Commit --parse-arg mode:ftime.                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "mode:ftime", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing arguments" TAIL,
		"Commit: Option: '--parse-arg', SubOpt: 'mode'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'ftime'" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Commit --parse-arg mode:ftime:.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "mode:ftime:", NULL },
		NULL,
		NULL,
		"",
		"Commit: Invalid suboption '' in directive '--parse-arg:mode:ftime:'" TAIL,
		"Commit: Option: '--parse-arg', SubOpt: 'mode'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'ftime'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Commit --parse-arg mode:ftime:unknown.                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "mode:ftime:unknown", NULL },
		NULL,
		NULL,
		"",
		"Commit: Invalid suboption 'unknown' in directive '--parse-arg:mode:ftime:unknown'" TAIL,
		"Commit: Option: '--parse-arg', SubOpt: 'mode'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'ftime'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Commit --parse-arg mode::ftime:unknown.                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "mode::ftime:unknown", NULL },
		NULL,
		NULL,
		"",
		"Commit: Invalid suboption '' in directive '--parse-arg:mode::ftime:unknown'" TAIL,
		"Commit: Option: '--parse-arg', SubOpt: 'mode'" TAIL,
		2
	);

	//+=====================================================================================================+
	//| Commit --parse-arg owner:mode: --parse-arg mode --parse-arg=mode:ftime:owner.                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "owner:mode", "--parse-arg", "mode", "--parse-arg=mode:ftime:owner", NULL },
		NULL,
		NULL,
		"",
		"Commit: Missing arguments" TAIL,
		"Commit: Option: '--parse-arg', SubOpt: 'owner'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'mode'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'mode'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'mode'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'ftime'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'owner'" TAIL,
		1
	);

	//+=====================================================================================================+
	//| Commit --parse-arg owner:ftime:ftime:mode:mode:owner:ftime:.                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Stack[0],
		(char *[]) { Stack[1].Ptr, "Commit", "--parse-arg", "owner:ftime:ftime:mode:mode:owner:ftime:", NULL },
		NULL,
		NULL,
		"",
		"Commit: Invalid suboption '' in directive '--parse-arg:owner:ftime:ftime:mode:mode:owner:ftime:'" TAIL,
		"Commit: Option: '--parse-arg', SubOpt: 'owner'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'ftime'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'ftime'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'mode'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'mode'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'owner'" TAIL
		"Commit: Option: '--parse-arg', SubOpt: 'ftime'" TAIL,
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
		BifrostFree(Stack[Index].Ptr, Stack[Index].Cap, 1, BIFROST_MEM_ZEROED);
	}

	return 0;
}
