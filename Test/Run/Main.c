//+=============================================================================================================+
//| Copyright (C) 2024-2026 Kolade Ayomide                                                                      |
//+=============================================================================================================+
//| This file is part of Trondheim: `https://codeberg.org/Lanre/Trondheim'.                                     |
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

#include <errno.h>
#include <fcntl.h>
#include <string.h>

#include "Create.h"
#include "Run.h"

#define TAIL "\n"
#define TEST_HEAP_MAX (sizeof(TestHeap) / sizeof(TestHeap[0]))

struct BifrostHeap TestHeap[] = {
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
	{
		.Ptr = NULL,
		.Len = 0,
		.Cap = 0,
	},
};

static void RunTest__(struct BifrostHeap Heap[static TEST_HEAP_MAX]) {
	(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Run tests.                                                                                            |\n"
		"+===============================================================================================================+\n"
	);

	int Error = BifrostExecPath(&Heap[0]);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to resolve executable filepath: %s.\n", strerror(-Error));
		return;
	}

	Error = BifrostDirname(&Heap[1], Heap[0].Ptr);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[1], STDERR_FILENO, 0, "Failed to extract basename from filepath `%s': %s.\n", Heap[0].Ptr, strerror(-Error));
		return;
	}

	Error = BifrostHeapAppend(&Heap[1], "%s%s", (Heap[1].Ptr[Heap[1].Len - 1] == BIFROST_PATHSEP[0]) ? "" : BIFROST_PATHSEP, TRONDHEIM);

	if (Error < 0) {
		(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to construct executable filepath: %s.\n", strerror(-Error));
		return;
	}

	//+=====================================================================================================+
	//| Run --/help.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--/help", NULL },
		NULL,
		NULL,
		"",
		"Run: No PROGRAM argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --help=sdsd.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Run: `--help' was specified with an unexpected argument `sdsd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --/help=sdsd.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--/help=sdsd", NULL },
		NULL,
		NULL,
		"",
		"Run: `--help' was specified with an unexpected argument `sdsd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --does-not-exist.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Run: Unrecognized option `--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --.                                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--", NULL },
		NULL,
		NULL,
		"",
		"Run: No PROGRAM argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --/.                                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--/", NULL },
		NULL,
		NULL,
		"",
		"Run: Unrecognized option `--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --/does-not-exist.                                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--/does-not-exist", NULL },
		NULL,
		NULL,
		"",
		"Run: Unrecognized option `--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -/.                                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "-/", NULL },
		NULL,
		NULL,
		"",
		"Run: Unrecognized option `-/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run -2sd.                                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "-2sd", NULL },
		NULL,
		NULL,
		"",
		"Run: Unrecognized option `-2' in `-2sd'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --verbose.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--verbose", NULL },
		NULL,
		NULL,
		"",
		"Run: No PROGRAM argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --verbose.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "-v", NULL },
		NULL,
		NULL,
		"",
		"Run: No PROGRAM argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run \0.                                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to open `': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run \0 --help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "", "--help", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to open `': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --help.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--help", NULL },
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
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "-h", NULL },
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
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--version", NULL },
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
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "-V", NULL },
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
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--from-path", "ls", "𘚟", NULL },
		(char *[]) { "PATH=/usr/bin", "LANG=en_US.UTF-8", NULL },
		NULL,
		"",
		"/usr/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --from-path ls.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "-f", "ls", "𘚟", NULL },
		(char *[]) { "PATH=/usr/bin", "LANG=en_US.UTF-8", NULL },
		NULL,
		"",
		"/usr/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run -- ls.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "ls", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to open `ls': No such file or directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run /bin/ls 𘚟.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "/bin/ls", "𘚟", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --verbose /bin/ls 𘚟.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--verbose", "/bin/ls", "𘚟", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"Run: Child process `/bin/ls' exited (error code 2)." TAIL,
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --verbose /bin/ls 𘚟.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "-v", "/bin/ls", "𘚟", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"Run: Child process `/bin/ls' exited (error code 2)." TAIL,
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run /bin/ls 𘚟 s'ss.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "/bin/ls", "𘚟 s'ss", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access \"𘚟 s'ss\": No such file or directory" TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run /bin/ls 𘚟 .                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "/bin/ls", "𘚟 ", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access '𘚟 ': No such file or directory" TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run /bin/ls  𘚟.                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "/bin/ls", " 𘚟", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access ' 𘚟': No such file or directory" TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run /bin/ls .                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "/bin/ls", " ", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access ' ': No such file or directory" TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run -- /bin/ls /bin/cat.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "/bin/ls", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"",
		"/bin/cat" TAIL,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --stderr /dev/null -- /bin/rm -i /bin/rm.                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--stderr", "/dev/null", "--", "/bin/rm", "-i", "/bin/rm", NULL },
		NULL,
		NULL,
		"n" TAIL,
		"",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --stderr /dev/null /bin/rm -i /bin/rm.                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--/stderr", "/dev/null", "/bin/rm", "-i", "/bin/rm", NULL },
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
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--cwd", "/usr/bin", "-C/usr/bin", "ls", "s", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to open `ls': No such file or directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --cwd /usr/bin --cwd /usr/bin ls s.                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--cwd", "/usr/bin", "-C/usr/bin/", "ls", "s", NULL },
		NULL,
		NULL,
		"",
		"Run: `-C:/usr/bin/' conflicts with previous directive `--cwd:/usr/bin'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --cwd /usr/bin --cwd /usr/bin /bin/ls s.                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--cwd", "/usr/bin", "-C/usr/bin", "/bin/ls", "s", NULL },
		NULL,
		NULL,
		"",
		"/bin/ls: cannot access 's': No such file or directory" TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --cwd /usr/bin --cwd /usr/bin -f ls s.                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--cwd", "/usr/bin", "-C/usr/bin", "-f", "ls", "s", NULL },
		(char *[]) { "PATH=/usr/bin", "LANG=en_US.UTF-8", NULL },
		NULL,
		"",
		"/usr/bin/ls: cannot access 's': No such file or directory" TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --cwd /usr/bin --cwd /usr/bin /bin/ls cat.                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--cwd", "/usr/bin", "-C/usr/bin", "/bin/ls", "cat", NULL },
		NULL,
		NULL,
		"",
		"",
		"cat" TAIL,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --cwd /usr/bin --cwd /usr/bin -f ls cat.                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--cwd", "/usr/bin", "-C/usr/bin", "-f", "ls", "cat", NULL },
		NULL,
		NULL,
		"",
		"",
		"cat" TAIL,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --from-path --env PATH=/usr/bin:/bin --env HOME=/home/user env.                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--from-path", "--env", "PATH=/usr/bin:/bin", "--env", "HOME=/home/user", "env", NULL },
		NULL,
		NULL,
		"",
		"",
		"PATH=/usr/bin:/bin" TAIL
		"HOME=/home/user" TAIL,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --from-path --env PATH=/usr/bin:/bin --env HOME=/home/user --env HOME=/home/user env.           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--from-path", "--env", "PATH=/usr/bin:/bin", "--env", "HOME=/home/user", "-e", "HOME=/home/user", "env", NULL },
		NULL,
		NULL,
		"",
		"",
		"PATH=/usr/bin:/bin" TAIL
		"HOME=/home/user" TAIL,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --from-path --env PATH=/usr/bin:/bin --env HOME=/home/user --env HOME=/home/user env.           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--from-path", "--env", "PATH=/usr/bin:/bin", "--env", "HOME=/home/user", "-e", "HOME=/home/users", "env", NULL },
		NULL,
		NULL,
		"",
		"Run: `-e:HOME=/home/users' conflicts with previous directive `--env:HOME=/home/user'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --from-path /bin/env.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--from-path", "/bin/env", NULL },
		NULL,
		NULL,
		"",
		"Run: Invalid argument `/bin/env'. Only relative filepaths can be specified when `--from-path' is specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --stdout /dev/null -- /bin/ls /bin/cat.                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--stdout", "/dev/null", "--", "/bin/ls", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --stderr /dev/null /bin/ls /bin/cat.                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--stderr", "/dev/null", "/bin/ls", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"",
		"/bin/cat" TAIL,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run --stderr /dev/null --stdout /dev/null -- /bin/ls /bin/cat.                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "-E", "/dev/null", "-O", "/dev/null", "--", "/bin/ls", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Run /dev/null.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "/dev/null", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to wait for child process `/dev/null': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --from-path Create.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "-f", "Create", NULL },
		NULL,
		NULL,
		"",
		"Create: No FILE argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --from-path aarch64-linux-android                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "-f", "aarch64-linux-android", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to wait for child process `/usr/local/bin/aarch64-linux-android': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run /usr/local/bin/aarch64-linux-android                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "/usr/local/bin/aarch64-linux-android", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to wait for child process `/usr/local/bin/aarch64-linux-android': Permission denied." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run /usr/local/bin/aarch64-linux-android/aarch64-linux-android30-clang.                             |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "/usr/local/bin/aarch64-linux-android/aarch64-linux-android30-clang", NULL },
		NULL,
		NULL,
		"",
		"clang: error: no input files" TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --from-path aarch64-linux-android/aarch64-linux-android30-clang                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--from-path", "aarch64-linux-android/aarch64-linux-android30-clang", NULL },
		NULL,
		NULL,
		"",
		"clang: error: no input files" TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --from-path aarch64-linux-android30-clang                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--from-path", "aarch64-linux-android30-clang", NULL },
		NULL,
		NULL,
		"",
		"Run: Failed to find `aarch64-linux-android30-clang' in PATH: No such file or directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --stderr -- /bin/ls /bin/cat.                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "-E", "--", "/bin/ls", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"Run: No argument was specified with `-E'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --stdout -- /bin/ls /bin/cat.                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "-O", "--", "/bin/ls", "/bin/cat", NULL },
		NULL,
		NULL,
		"",
		"Run: No argument was specified with `-O'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Run --stderr /dev/null /bin/cp.                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--stderr", "/dev/null", "/bin/cp", NULL },
		NULL,
		NULL,
		"",
		"",
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --stdin something --stdin something --stdin something.                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--stdin", "something", "--stdin", "something", "-Isomething", NULL },
		NULL,
		NULL,
		"",
		"Run: No PROGRAM argument was specified." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --stdin something --stdin anotherthing.                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--stdin", "something", "--stdin", "anotherthing", NULL },
		NULL,
		NULL,
		"",
		"Run: `--stdin:anotherthing' conflicts with previous directive `--stdin:something'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run --stdin something --stdin anotherthing.                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		&Heap[0],
		(char *[]) { Heap[1].Ptr, RUN, "--stdin", "something", "-Ianotherthing", NULL },
		NULL,
		NULL,
		"",
		"Run: `-I:anotherthing' conflicts with previous directive `--stdin:something'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Run Create.                                                                                         |
	//+=====================================================================================================+
	{
		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, CREATE, "-fsymlink", "-t", Heap[1].Ptr, CREATE, "-c", NULL },
			NULL,
			NULL,
			"",
			"",
			"",
			TRONDHEIM_EXIT_SUCCESS
		);

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, RUN, CREATE, NULL },
			NULL,
			NULL,
			"",
			"Create: No FILE argument was specified." TAIL,
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		(void)BifrostRemove(&Heap[0], CREATE, 0);
	}

	//+=====================================================================================================+
	//| Run --stderr Ls.stderr --stdout Ls.stdout ls /bin/cat /root.                                        |
	//+=====================================================================================================+
	{
		char Stderr[] = "Ls.stderr";
		char Stdout[] = "Ls.stdout";

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, RUN, "--stderr", Stderr, "--stdout", Stdout, "/usr/bin/ls", "/bin/cat", "/root", NULL },
			NULL,
			NULL,
			"",
			"",
			"",
			TRONDHEIM_EXIT_FAILURE
		);

		{
			int ErrFd = BifrostOpen(&Heap[0], Stderr, O_RDONLY, 0);

			if (ErrFd < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to open `%s': %s.\n", Stderr, strerror(-ErrFd));
				return;
			}

			Heap[2].Len = 0;
			Error = BifrostRead(&Heap[2], 0, ErrFd, 0);

			(void)close(ErrFd);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to read from `%s': %s.\n", Stderr, strerror(-Error));
				return;
			}

			struct BifrostSlice Slice = { .Ptr = "/usr/bin/ls: cannot open directory '/root': Permission denied" TAIL, .Len = strlen(Slice.Ptr) };

			if (Heap[2].Len != Slice.Len || memcmp(Heap[2].Ptr, Slice.Ptr, Slice.Len) != 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0,
					"[-] TEST FAILED: Stderr mismatch\n"
					"\t+=======================================================================================================+\n"
					"\t| Expected Result.                                                                                      |\n"
					"\t+=======================================================================================================+\n"
					"\tLen: %zu, Ptr: `%s'\n"
					"\t+=======================================================================================================+\n"
					"\t| Actual Result.                                                                                        |\n"
					"\t+=======================================================================================================+\n"
					"\tLen: %zu, Ptr: `%s'\n", Slice.Len, Slice.Ptr, Heap[2].Len, Heap[2].Ptr
				);
				return;
			}

			Error = BifrostRemove(&Heap[0], Stderr, 0);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test file `%s': %s.\n", Stderr, strerror(-Error));
				return;
			}
		}

		{
			int OutFd = BifrostOpen(&Heap[0], Stdout, O_RDONLY, 0);

			if (OutFd < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to open `%s': %s.\n", Stdout, strerror(-OutFd));
				return;
			}

			Heap[2].Len = 0;
			Error = BifrostRead(&Heap[2], 0, OutFd, 0);

			(void)close(OutFd);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to read from `%s': %s.\n", Stdout, strerror(-Error));
				return;
			}

			struct BifrostSlice Slice = { .Ptr = "/bin/cat" TAIL TAIL, .Len = strlen(Slice.Ptr) };

			if (Heap[2].Len != Slice.Len || memcmp(Heap[2].Ptr, Slice.Ptr, Slice.Len) != 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0,
					"[-] TEST FAILED: Stdout mismatch\n"
					"\t+=======================================================================================================+\n"
					"\t| Expected Result.                                                                                      |\n"
					"\t+=======================================================================================================+\n"
					"\tLen: %zu, Ptr: `%s'\n"
					"\t+=======================================================================================================+\n"
					"\t| Actual Result.                                                                                        |\n"
					"\t+=======================================================================================================+\n"
					"\tLen: %zu, Ptr: `%s'\n", Slice.Len, Slice.Ptr, Heap[2].Len, Heap[2].Ptr
				);
				return;
			}

			Error = BifrostRemove(&Heap[0], Stdout, 0);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test file `%s': %s.\n", Stdout, strerror(-Error));
				return;
			}
		}
	}

	//+=====================================================================================================+
	//| Run --stderr RunFolder1/Ls.stderr --stdout RunFolder2/Ls.stdout ls /bin/cat /root.                  |
	//+=====================================================================================================+
	{
		char Stderr[] = "RunFolder1/Ls.stderr";
		char Stdout[] = "RunFolder2/Ls.stdout";

		char Remerr[] = "RunFolder1";
		char Remout[] = "RunFolder2";

		{
			Error = BifrostRemove(&Heap[0], Remerr, BIFROST_PATH_REMOVEALL);

			if (Error < 0 && Error != -ENOENT) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test directory `%s': %s.\n", Remerr, strerror(-Error));
				return;
			}

			Error = BifrostRemove(&Heap[0], Remout, BIFROST_PATH_REMOVEALL);

			if (Error < 0 && Error != -ENOENT) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test directory `%s': %s.\n", Remout, strerror(-Error));
				return;
			}

			BifrostTestBin(
				&Heap[0],
				(char *[]) { Heap[1].Ptr, RUN, "--stderr", Stderr, "--stdout", Stdout, "/usr/bin/ls", "/bin/cat", "/root", NULL },
				NULL,
				NULL,
				"",
				"Run: Failed to open standard error file `RunFolder1/Ls.stderr': No such file or directory." TAIL,
				"",
				TRONDHEIM_EXIT_FAILURE
			);
		}

		BifrostTestBin(
			&Heap[0],
			(char *[]) { Heap[1].Ptr, RUN, "--stderr", Stderr, "--stdout", Stdout, "--parent", "--verbose", "/usr/bin/ls", "/bin/cat", "/root", NULL },
			NULL,
			NULL,
			"",
			"",
			"Run: Child process `/usr/bin/ls' exited (error code 2)." TAIL,
			TRONDHEIM_EXIT_FAILURE
		);

		{
			int ErrFd = BifrostOpen(&Heap[0], Stderr, O_RDONLY, 0);

			if (ErrFd < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to open `%s': %s.\n", Stderr, strerror(-ErrFd));
				return;
			}

			Heap[2].Len = 0;
			Error = BifrostRead(&Heap[2], 0, ErrFd, 0);

			(void)close(ErrFd);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to read from `%s': %s.\n", Stderr, strerror(-Error));
				return;
			}

			struct BifrostSlice Slice = { .Ptr = "/usr/bin/ls: cannot open directory '/root': Permission denied" TAIL, .Len = strlen(Slice.Ptr) };

			if (Heap[2].Len != Slice.Len || memcmp(Heap[2].Ptr, Slice.Ptr, Slice.Len) != 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0,
					"[-] TEST FAILED: Stderr mismatch\n"
					"\t+=======================================================================================================+\n"
					"\t| Expected Result.                                                                                      |\n"
					"\t+=======================================================================================================+\n"
					"\tLen: %zu, Ptr: `%s'\n"
					"\t+=======================================================================================================+\n"
					"\t| Actual Result.                                                                                        |\n"
					"\t+=======================================================================================================+\n"
					"\tLen: %zu, Ptr: `%s'\n", Slice.Len, Slice.Ptr, Heap[2].Len, Heap[2].Ptr
				);
				return;
			}

			Error = BifrostRemove(&Heap[0], Remerr, BIFROST_PATH_REMOVEALL);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test file `%s': %s.\n", Remerr, strerror(-Error));
				return;
			}
		}

		{
			int OutFd = BifrostOpen(&Heap[0], Stdout, O_RDONLY, 0);

			if (OutFd < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to open `%s': %s.\n", Stdout, strerror(-OutFd));
				return;
			}

			Heap[2].Len = 0;
			Error = BifrostRead(&Heap[2], 0, OutFd, 0);

			(void)close(OutFd);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to read from `%s': %s.\n", Stdout, strerror(-Error));
				return;
			}

			struct BifrostSlice Slice = { .Ptr = "/bin/cat" TAIL TAIL, .Len = strlen(Slice.Ptr) };

			if (Heap[2].Len != Slice.Len || memcmp(Heap[2].Ptr, Slice.Ptr, Slice.Len) != 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0,
					"[-] TEST FAILED: Stdout mismatch\n"
					"\t+=======================================================================================================+\n"
					"\t| Expected Result.                                                                                      |\n"
					"\t+=======================================================================================================+\n"
					"\tLen: %zu, Ptr: `%s'\n"
					"\t+=======================================================================================================+\n"
					"\t| Actual Result.                                                                                        |\n"
					"\t+=======================================================================================================+\n"
					"\tLen: %zu, Ptr: `%s'\n", Slice.Len, Slice.Ptr, Heap[2].Len, Heap[2].Ptr
				);
				return;
			}

			Error = BifrostRemove(&Heap[0], Remout, BIFROST_PATH_REMOVEALL);

			if (Error < 0) {
				(void)BifrostHeapWrite(&Heap[0], STDERR_FILENO, 0, "Failed to remove test file `%s': %s.\n", Remout, strerror(-Error));
				return;
			}
		}
	}
}

int main(void) {
	RunTest__(TestHeap);

	for (size_t Index = 0; Index < TEST_HEAP_MAX; Index += 1) {
		BifrostFree(TestHeap[Index].Ptr, TestHeap[Index].Cap, 1, BIFROST_MEM_ZEROED);
	}

	return 0;
}
