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

#include <errno.h>
#include <stdlib.h>

#include "Run.h"

#if defined(_WIN32)
	#define BIN "./Build/Trondheim.exe", "Run"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/Trondheim", "Run"
	#define TAIL "\n"
#endif

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Run tests.                                                                                            |\n"
		"+===============================================================================================================+\n"
	);

	//+=====================================================================================================+
	//| Run --/help.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --help=sdsd.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Run: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --/help=sdsd.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Run: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --does-not-exist.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Run: Unrecognized option '--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --.                                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --/.                                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/", NULL },
		NULL,
		NULL,
		"",
		"Run: Unrecognized option '--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --/does-not-exist.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Run: Unrecognized option '--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -/.                                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/", NULL },
		NULL,
		NULL,
		"",
		"Run: Invalid option -- '/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -2sd.                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-2sd", NULL },
		NULL,
		NULL,
		"",
		"Run: Invalid option -- '2'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -nall,stderr,test.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-nall,stderr,test", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Invalid suboption 'test' in directive '-n:all,stderr,test'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -n all, stderr,test.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "all, stderr,test", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Invalid suboption ' stderr' in directive '-n:all, stderr,test'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -n ,all, stderr,test.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", ",all, stderr,test", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Invalid suboption '' in directive '-n:,all, stderr,test'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -n ' '.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n ", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Invalid suboption ' ' in directive '-n: '." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -n a.                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "a", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Invalid suboption 'a' in directive '-n:a'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -n al.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "al", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Invalid suboption 'al' in directive '-n:al'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -n all.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "all", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run -n all,stderr ,stdout.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-nall,stderr ,stdout", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Invalid suboption 'stderr ' in directive '-n:all,stderr ,stdout'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -n all,stderr.stdout.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-nall,stderr.stdout", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Invalid suboption 'stderr.stdout' in directive '-n:all,stderr.stdout'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --no-output all,stderr.stdout.                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "all,stderr.stdout", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Invalid suboption 'stderr.stdout' in directive '--no-output:all,stderr.stdout'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -n all,stderr,stdout.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "all,stderr,stdout", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --no-output all,stderr,stdout.                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "all,stderr,stdout", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --verbose.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --verbose.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-v", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --stdin something --stdin something --stdin something.                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--stdin", "something", "--stdin", "something", "-ssomething", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --stdin something --stdin anotherthing.                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--stdin", "something", "--stdin", "anotherthing", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: '--stdin:anotherthing' conflicts with previous directive '--stdin:something'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --stdin something --stdin anotherthing.                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--stdin", "something", "-sanotherthing", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: '-s:anotherthing' conflicts with previous directive '--stdin:something'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

#if defined (_WIN32)

	//+=====================================================================================================+
	//| Run \0.                                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to spawn child process '': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run \0 --help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "", "--help", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to spawn child process '': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --from-path where.exe cmd.exe.                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--from-path", "where.exe", "cmd.exe", NULL },
		NULL,
		NULL,
		"",
		"",
		"C:\\windows\\system32\\cmd.exe" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Run where.exe cmd.exe.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "where.exe", "cmd.exe", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to spawn child process 'where.exe': No such file or directory." TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run where.exe cmd.exe.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "C:\\windows\\system32\\where.exe", "cmd.exe", NULL },
		NULL,
		NULL,
		"",
		"",
		"C:\\windows\\system32\\cmd.exe" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Run --verbose where.exe does\not\exist.                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-v", "C:\\windows\\system32\\where.exe", "cmd.exe", NULL },
		NULL,
		NULL,
		"",
		"",
		"C:\\windows\\system32\\cmd.exe" TAIL
		"Run: Child process 'C:\\windows\\system32\\where.exe' exited (error code 0)." TAIL,
		0
	);

	//+=====================================================================================================+
	//| Run where.exe does\not\exist.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "C:\\windows\\system32\\where.exe", "does\\not\\exist", NULL },
		NULL,
		NULL,
		"",
		"File not found" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run --verbose where.exe does\not\exist.                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--verbose", "C:\\windows\\system32\\where.exe", "does\\not\\exist", NULL },
		NULL,
		NULL,
		"",
		"File not found" TAIL,
		"Run: Child process 'C:\\windows\\system32\\where.exe' exited (error code 1)." TAIL,
		1
	);

	//+=====================================================================================================+
	//| Run --no-output stderr -- where.exe does\not\exist.                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "stderr", "--", "C:\\windows\\system32\\where.exe", "does\\not\\exist", NULL },
		NULL,
		NULL,
		"",
		"",
		"",
		1
	);

	//+=====================================================================================================+
	//| Run --no-output stdout -- where.exe does\not\exist.                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "stdout", "--", "C:\\windows\\system32\\where.exe", "does\\not\\exist", NULL },
		NULL,
		NULL,
		"",
		"File not found" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run --cwd C:\windows\system32 where.exe cmd.exe.                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--cwd", "C:\\windows\\system32", "where.exe", "cmd.exe", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to spawn child process 'where.exe': No such file or directory." TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run --env PATH= --from-path where.exe cmd.exe.                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--env", "PATH=", "--from-path", "where.exe", "cmd.exe", NULL },
		NULL,
		NULL,
		"",
		"File not found" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run --env PATH=C:\\windows\\system32 --from-path where.exe cmd.exe.                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--env", "PATH=C:\\windows\\system32", "--from-path", "where.exe", "cmd.exe", NULL },
		NULL,
		NULL,
		"",
		"",
		"C:\\windows\\system32\\cmd.exe" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Run --from-path where.exe does\not\exist.                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--from-path", "C:\\windows\\system32\\where.exe", "does\\not\\exist", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to find binary 'C:\\windows\\system32\\where.exe' in PATH: No such file or directory." TAIL,
		"",
		1
	);

//+=============================================================================================================+
//| #if !defined(_WIN32).                                                                                       |
//+=============================================================================================================+
#else

	//+=====================================================================================================+
	//| Run \0.                                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to spawn child process '': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run \0 --help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "", "--help", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to spawn child process '': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --help.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
		NULL,
		NULL,
		"",
		"",
		RunHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run -h.                                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-h", NULL },
		NULL,
		NULL,
		"",
		"",
		RunHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --version.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--version", NULL },
		NULL,
		NULL,
		"",
		"",
		RunInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run -V.                                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-V", NULL },
		NULL,
		NULL,
		"",
		"",
		RunInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --from-path ls.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--from-path", "ls", "𘚟", NULL },
		(char *[]) { "PATH=/usr/bin", "LANG=en_US.UTF-8", NULL },
		NULL,
		"",
		"/usr/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run --from-path ls.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-f", "ls", "𘚟", NULL },
		(char *[]) { "PATH=/usr/bin", "LANG=en_US.UTF-8", NULL },
		NULL,
		"",
		"/usr/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run -- ls.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "ls", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to wait for child process 'ls': No such file or directory." TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run /bin/ls 𘚟.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "/bin/ls", "𘚟", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run --verbose /bin/ls 𘚟.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--verbose", "/bin/ls", "𘚟", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"Run: Child process '/bin/ls' exited (error code 2)." TAIL,
		1
	);

	//+=====================================================================================================+
	//| Run --verbose /bin/ls 𘚟.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-v", "/bin/ls", "𘚟", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"Run: Child process '/bin/ls' exited (error code 2)." TAIL,
		1
	);

	//+=====================================================================================================+
	//| Run /bin/ls 𘚟 s'ss.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "/bin/ls", "𘚟 s'ss", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access \"𘚟 s'ss\": No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run /bin/ls 𘚟 .                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "/bin/ls", "𘚟 ", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access '𘚟 ': No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run /bin/ls  𘚟.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "/bin/ls", " 𘚟", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access ' 𘚟': No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run /bin/ls .                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "/bin/ls", " ", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access ' ': No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run -- /bin/ls /bin/cat.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "/bin/ls", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"",
		"/bin/cat" TAIL,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --no-output stdout -- /bin/ls /bin/cat.                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "stdout", "--", "/bin/ls", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --no-output stderr /bin/ls /bin/cat.                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "stderr", "/bin/ls", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"",
		"/bin/cat" TAIL,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --no-output all -- /bin/ls /bin/cat.                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "all", "--", "/bin/ls", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --no-output -- /bin/ls /bin/cat.                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "--", "/bin/ls", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"Run: An argument is required for '-n' but none was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --no-output testing -- /bin/ls /bin/cat.                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "testing", "--", "/bin/ls", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: Invalid suboption 'testing' in directive '-n:testing'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --no-output stderr /bin/cp.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "stderr", "/bin/cp", NULL },
		NULL,
		NULL,
		"",
		"",
		"",
		1
	);

	//+=====================================================================================================+
	//| Run --stdin no --/no-output stderr -- /bin/rm -i /bin/rm.                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--stdin", "no", "--/no-output", "stderr", "--", "/bin/rm", "-i", "/bin/rm", NULL },
		NULL,
		NULL,
		"",
		"/bin/rm: remove write-protected regular file '/bin/rm'? ",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --stdin no --no-output stderr /bin/rm -i /bin/rm.                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--stdin", "no", "--no-output", "stderr", "/bin/rm", "-i", "/bin/rm", NULL },
		NULL,
		NULL,
		"",
		"",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --no-output stderr -- /bin/rm -i /bin/rm.                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "stderr", "--", "/bin/rm", "-i", "/bin/rm", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --/no-output stderr /bin/rm -i /bin/rm.                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/no-output", "stderr", "/bin/rm", "-i", "/bin/rm", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"/bin/rm: remove write-protected regular file '/bin/rm'? ",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --/no-output invalid -- /bin/rm -i /bin/rm.                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/no-output", "invalid", "--", "/bin/rm", "-i", "/bin/rm", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"/bin/rm: remove write-protected regular file '/bin/rm'? ",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --cwd /usr/bin --cwd /usr/bin ls s.                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--cwd", "/usr/bin", "-d/usr/bin", "ls", "s", NULL },
		NULL,
		NULL,
		"",
		"ls: cannot access 's': No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run --cwd /usr/bin --cwd /usr/bin ls s.                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--cwd", "/usr/bin", "-d/usr/bin/", "ls", "s", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: '-d:/usr/bin/' conflicts with previous directive '--cwd:/usr/bin'." TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run --cwd /usr/bin ls cat.                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--cwd", "/usr/bin", "ls", "cat", NULL },
		NULL,
		NULL,
		"",
		"",
		"cat" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Run --from-path --env PATH=/usr/bin:/bin --env HOME=/home/user env.                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--from-path", "--env", "PATH=/usr/bin:/bin", "--env", "HOME=/home/user", "env", NULL },
		NULL,
		NULL,
		"",
		"",
		"PATH=/usr/bin:/bin" TAIL
		"HOME=/home/user" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Run --from-path --env PATH=/usr/bin:/bin --env HOME=/home/user --env HOME=/home/user env.           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--from-path", "--env", "PATH=/usr/bin:/bin", "--env", "HOME=/home/user", "-e", "HOME=/home/user", "env", NULL },
		NULL,
		NULL,
		"",
		"",
		"PATH=/usr/bin:/bin" TAIL
		"HOME=/home/user" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Run --from-path --env PATH=/usr/bin:/bin --env HOME=/home/user --env HOME=/home/user env.           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--from-path", "--env", "PATH=/usr/bin:/bin", "--env", "HOME=/home/user", "-e", "HOME=/home/users", "env", NULL },
		NULL,
		NULL,
		"",
		"Run: Cannot proceed: '-e:HOME=/home/users' conflicts with previous directive '--env:HOME=/home/user'." TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Run --from-path /bin/env.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--from-path", "/bin/env", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to find binary '/bin/env' in PATH: No such file or directory." TAIL,
		"",
		1
	);

//+=============================================================================================================+
//| _WIN32.                                                                                                     |
//+=============================================================================================================+
#endif
}

int main(void) {
	struct BifrostHeap Heap = { 0 };
	return RunTest__(&Heap), BifrostMemFree(Heap.Ptr, Heap.Cap, 1, BIFROST_MEM_ZEROED), 0;
}
