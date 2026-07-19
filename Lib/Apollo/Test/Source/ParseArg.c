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
#include <Bifrost.h>
#include <stdlib.h>
#include <string.h>

enum {
	SYMBOLIC = (1U << 0),
	WILDCARD = (1U << 1),
};

struct ApolloArg ArgList[] = {
	{
		.Arg = "all",
		.Val = SYMBOLIC | WILDCARD,
	},
	{
		.Arg = "symbolic",
		.Val = SYMBOLIC,
	},
	{
		.Arg = "wildcard",
		.Val = WILDCARD,
	},
};

struct TestArgs {
	const char *Inp;
	const char *Out;
	int Val;
	int Error;
};

static int TestParseArg__(struct BifrostHeap *Heap, struct TestArgs Args, struct ApolloArgRes ArgRes) {
	int Error = ApolloParseArg(&ArgRes, (char *)Args.Inp, (Args.Inp == NULL) ? 0 : strlen(Args.Inp), ArgList, sizeof(ArgList) / sizeof(ArgList[0]), ',');

	if (Error != Args.Error || (ArgRes.Len != 0 && strlen(Args.Out) != ArgRes.Len) || (ArgRes.Len != 0 && memcmp(Args.Out, ArgRes.Ptr, ArgRes.Len) != 0) || ArgRes.Val != (size_t)Args.Val) {
		(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
			"[-] TEST FAILED: '%s'\n"
			"\t+=======================================================================================================+\n"
			"\t| Expected Result.                                                                                      |\n"
			"\t+=======================================================================================================+\n"
			"\tPtr: '%s', Val: '%d', Error: '%d'\n"
			"\t+=======================================================================================================+\n"
			"\t| Actual Result.                                                                                        |\n"
			"\t+=======================================================================================================+\n"
			"\tPtr: '%.*s', Val: '%zu', Error: '%d'\n", Args.Inp, Args.Out, Args.Val, Args.Error, (int)ArgRes.Len, ArgRes.Ptr, ArgRes.Val, Error
		);
		return -1;
	}

	return BifrostHeapWrite(Heap, STDERR_FILENO, 0, "[+] TEST PASSED: '%s' -> '%d'\n", Args.Inp, Args.Val), 0;
}

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running ApolloParseArg() tests.                                                                               |\n"
		"+===============================================================================================================+\n"
	);

	struct TestArgs Args[] = {
		{
			.Inp = NULL,
			.Out = NULL,
			.Val = 0,
			.Error = APOLLO_EXIT_VIOLATION,
		},
		{
			.Inp = "",
			.Out = "",
			.Val = 0,
			.Error = APOLLO_EXIT_VIOLATION,
		},
		{
			.Inp = "a",
			.Out = "a",
			.Val = 0,
			.Error = APOLLO_EXIT_INVOPTARG,
		},
		{
			.Inp = "al",
			.Out = "al",
			.Val = 0,
			.Error = APOLLO_EXIT_INVOPTARG,
		},
		{
			.Inp = "wildcar",
			.Out = "wildcar",
			.Val = 0,
			.Error = APOLLO_EXIT_INVOPTARG,
		},
		{
			.Inp = "wildcardd",
			.Out = "wildcardd",
			.Val = 0,
			.Error = APOLLO_EXIT_INVOPTARG,
		},
		{
			.Inp = "wildcard",
			.Out = "wildcard",
			.Val = WILDCARD,
			.Error = 0,
		},
		{
			.Inp = "wildcard,all",
			.Out = "wildcard,all",
			.Val = SYMBOLIC | WILDCARD,
			.Error = 0,
		},
		{
			.Inp = "symbolic,wildcard",
			.Out = "symbolic,wildcard",
			.Val = SYMBOLIC | WILDCARD,
			.Error = 0,
		},
		{
			.Inp = "symbolic,wildcard,",
			.Out = "",
			.Val = 0,
			.Error = APOLLO_EXIT_INVOPTARG,
		},
		{
			.Inp = "symbolic,wildcard,unreal",
			.Out = "unreal",
			.Val = 0,
			.Error = APOLLO_EXIT_INVOPTARG,
		},
		{
			.Inp = "symbolic,,wildcard",
			.Out = "",
			.Val = 0,
			.Error = APOLLO_EXIT_INVOPTARG,
		},
		{
			.Inp = "symbolic,d,wildcard",
			.Out = "d",
			.Val = 0,
			.Error = APOLLO_EXIT_INVOPTARG,
		},
		{
			.Inp = "symbolic,all,wildcard",
			.Out = "symbolic,all,wildcard",
			.Val = SYMBOLIC | WILDCARD,
			.Error = 0,
		},
		{
			.Inp = "symbolic,all,wildcard,wildcard,all,wildcard",
			.Out = "symbolic,all,wildcard,wildcard,all,wildcard",
			.Val = SYMBOLIC | WILDCARD,
			.Error = 0,
		},
		{
			.Inp = "wildcard,all,symbolic, wildcard,all,wildcard",
			.Out = " wildcard",
			.Val = 0,
			.Error = APOLLO_EXIT_INVOPTARG,
		},
	};

	for (size_t Index = 0; Index < sizeof(Args) / sizeof(Args[0]); Index += 1) {
		(void)TestParseArg__(Heap, Args[Index], (struct ApolloArgRes) { 0 });
	}
}

int main(void) {
	struct BifrostHeap Heap = { 0 };
	return RunTest__(&Heap), BifrostMemFree(Heap.Ptr, Heap.Cap, 1, BIFROST_MEM_ZEROED), 0;
}
