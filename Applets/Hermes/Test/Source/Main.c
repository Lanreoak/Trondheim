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

#include "Hermes.h"

#if defined(_WIN32)
	#define BIN "./Build/Trondheim.exe", "Hermes"
	#define TAIL "\r\n"
#else
	#define BIN "./Build/Trondheim", "Hermes"
	#define TAIL "\n"
#endif

static void RunTest__(struct BifrostHeap *Heap) {
	(void)BifrostHeapWrite(Heap, STDERR_FILENO, 0,
		"+===============================================================================================================+\n"
		"| Running Hermes tests.                                                                                         |\n"
		"+===============================================================================================================+\n"
	);

	//+=====================================================================================================+
	//| Hermes --/help.                                                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help", NULL },
		"",
		"Hermes: Cannot proceed. Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes --help=sdsd.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help=sdsd", NULL },
		"",
		"Hermes: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Hermes --/help=sdsd.                                                                                |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/help=sdsd", NULL },
		"",
		"Hermes: '--help' does not accept any arguments but 'sdsd' was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Hermes --does-not-exist.                                                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--does-not-exist", NULL },
		"",
		"Hermes: Unrecognized option '--does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Hermes --.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--", NULL },
		"",
		"Hermes: Cannot proceed. Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes --/.                                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/", NULL },
		"",
		"Hermes: Unrecognized option '--/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Hermes --/does-not-exist.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/does-not-exist", NULL },
		"",
		"Hermes: Unrecognized option '--/does-not-exist'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Hermes -/.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-/", NULL },
		"",
		"Hermes: Invalid option -- '/'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Hermes -esd.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-esd", NULL },
		"",
		"Hermes: Invalid option -- 'e'." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Hermes -nall,stderr,test.                                                                           |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-nall,stderr,test", NULL },
		"",
		"Hermes: Failed to parse directive 'test' for '-n': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes -n all, stderr,test.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "all, stderr,test", NULL },
		"",
		"Hermes: Failed to parse directive ' stderr' for '-n': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes -n ,all, stderr,test.                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", ",all, stderr,test", NULL },
		"",
		"Hermes: Failed to parse directive '' for '-n': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes -n ' '.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n ", NULL },
		"",
		"Hermes: Failed to parse directive ' ' for '-n': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes -n a.                                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "a", NULL },
		"",
		"Hermes: Failed to parse directive 'a' for '-n': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes -n al.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "al", NULL },
		"",
		"Hermes: Failed to parse directive 'al' for '-n': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes -n all.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "all", NULL },
		"",
		"Hermes: Cannot proceed. Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes -n all,stderr ,stdout.                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-nall,stderr ,stdout", NULL },
		"",
		"Hermes: Failed to parse directive 'stderr ' for '-n': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes -n all,stderr.stdout.                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-nall,stderr.stdout", NULL },
		"",
		"Hermes: Failed to parse directive 'stderr.stdout' for '-n': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes --no-output all,stderr.stdout.                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "all,stderr.stdout", NULL },
		"",
		"Hermes: Failed to parse directive 'stderr.stdout' for '--no-output': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes -n all,stderr,stdout.                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "all,stderr,stdout", NULL },
		"",
		"Hermes: Cannot proceed. Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes --no-output all,stderr,stdout.                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "all,stderr,stdout", NULL },
		"",
		"Hermes: Cannot proceed. Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes --verbose.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--verbose", NULL },
		"",
		"Hermes: Cannot proceed. Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes --verbose.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-v", NULL },
		"",
		"Hermes: Cannot proceed. Missing executable program argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes --input something --input anotherthing.                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--input", "something", "--input", "anotherthing", NULL },
		"",
		"Hermes: Cannot proceed. '--input:anotherthing' conflicts with previous directive '--input:something'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes --input something --input anotherthing.                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--input", "something", "-ianotherthing", NULL },
		"",
		"Hermes: Cannot proceed. '-i:anotherthing' conflicts with previous directive '--input:something'." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

#if defined (_WIN32)

	//+=====================================================================================================+
	//| Hermes \0.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "", NULL },
		"",
		"Hermes: Failed to spawn child process '\\0': No such file or directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes \0 --help.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "", "--help", NULL },
		"",
		"Hermes: Failed to spawn child process '\\0': No such file or directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes where cmd.exe.                                                                               |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "where", "cmd.exe", NULL },
		"",
		"",
		"C:\\windows\\system32\\cmd.exe" TAIL,
		0
	);

	//+=====================================================================================================+
	//| Hermes --verbose where does\not\exist.                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-v", "where", "cmd.exe", NULL },
		"",
		"",
		"C:\\windows\\system32\\cmd.exe" TAIL
		"Hermes: Child process 'where' exited (error code 0)." TAIL,
		0
	);

	//+=====================================================================================================+
	//| Hermes where does\not\exist.                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "where", "does\\not\\exist", NULL },
		"",
		"File not found" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Hermes --verbose where does\not\exist.                                                              |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--verbose", "where", "does\\not\\exist", NULL },
		"",
		"File not found" TAIL,
		"Hermes: Child process 'where' exited (error code 1)." TAIL,
		1
	);

	//+=====================================================================================================+
	//| Hermes --no-output stderr -- where does\not\exist.                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "stderr", "--", "where", "does\\not\\exist", NULL },
		"",
		"",
		"",
		1
	);

	//+=====================================================================================================+
	//| Hermes --no-output stdout -- where does\not\exist.                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "stdout", "--", "where", "does\\not\\exist", NULL },
		"",
		"File not found" TAIL,
		"",
		1
	);

//+=============================================================================================================+
//| #if !defined(_WIN32).                                                                                       |
//+=============================================================================================================+
#else

	//+=====================================================================================================+
	//| Hermes \0.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "", NULL },
		"",
		"Hermes: Failed to wait for child process '': No such file or directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes \0 --help.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "", "--help", NULL },
		"",
		"Hermes: Failed to wait for child process '': No such file or directory." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes --help.                                                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--help", NULL },
		"",
		"",
		HermesHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Hermes -h.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-h", NULL },
		"",
		"",
		HermesHelp,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Hermes --version.                                                                                   |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--version", NULL },
		"",
		"",
		HermesInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Hermes -V.                                                                                          |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-V", NULL },
		"",
		"",
		HermesInfo,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Hermes -- ls.                                                                                       |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "ls", NULL },
		"",
		"Hermes: Failed to wait for child process 'ls': No such file or directory." TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Hermes /bin/ls 𘚟.                                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "/bin/ls", "𘚟", NULL },
		"",
		"/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Hermes --verbose /bin/ls 𘚟.                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--verbose", "/bin/ls", "𘚟", NULL },
		"",
		"/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"Hermes: Child process '/bin/ls' exited (error code 2)." TAIL,
		1
	);

	//+=====================================================================================================+
	//| Hermes --verbose /bin/ls 𘚟.                                                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-v", "/bin/ls", "𘚟", NULL },
		"",
		"/bin/ls: cannot access '𘚟': No such file or directory" TAIL,
		"Hermes: Child process '/bin/ls' exited (error code 2)." TAIL,
		1
	);

	//+=====================================================================================================+
	//| Hermes /bin/ls 𘚟 s'ss.                                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "/bin/ls", "𘚟 s'ss", NULL },
		"",
		"/bin/ls: cannot access \"𘚟 s'ss\": No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Hermes /bin/ls 𘚟 .                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "/bin/ls", "𘚟 ", NULL },
		"",
		"/bin/ls: cannot access '𘚟 ': No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Hermes /bin/ls  𘚟.                                                                                 |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "/bin/ls", " 𘚟", NULL },
		"",
		"/bin/ls: cannot access ' 𘚟': No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Hermes /bin/ls .                                                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "/bin/ls", " ", NULL },
		"",
		"/bin/ls: cannot access ' ': No such file or directory" TAIL,
		"",
		1
	);

	//+=====================================================================================================+
	//| Hermes -- /bin/ls /bin/cat.                                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "/bin/ls", "/bin/cat", NULL },
		"",
		"",
		"/bin/cat" TAIL,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Hermes --no-output stdout -- /bin/ls /bin/cat.                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "stdout", "--", "/bin/ls", "/bin/cat", NULL },
		"",
		"",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Hermes --no-output stderr /bin/ls /bin/cat.                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "stderr", "/bin/ls", "/bin/cat", NULL },
		"",
		"",
		"/bin/cat" TAIL,
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Hermes --no-output all -- /bin/ls /bin/cat.                                                         |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "all", "--", "/bin/ls", "/bin/cat", NULL },
		"",
		"",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Hermes --no-output -- /bin/ls /bin/cat.                                                             |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "--", "/bin/ls", "/bin/cat", NULL },
		"",
		"Hermes: An argument is required for '-n' but none was supplied." TAIL,
		"",
		TRONDHEIM_EXIT_CLERROR
	);

	//+=====================================================================================================+
	//| Hermes --no-output testing -- /bin/ls /bin/cat.                                                     |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "-n", "testing", "--", "/bin/ls", "/bin/cat", NULL },
		"",
		"Hermes: Failed to parse directive 'testing' for '-n': Invalid argument." TAIL,
		"",
		TRONDHEIM_EXIT_FAILURE
	);

	//+=====================================================================================================+
	//| Hermes --no-output stderr /bin/cp.                                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "stderr", "/bin/cp", NULL },
		"",
		"",
		"",
		1
	);

	//+=====================================================================================================+
	//| Hermes --input no --/no-output stderr -- /bin/rm -i /bin/rm.                                        |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--input", "no", "--/no-output", "stderr", "--", "/bin/rm", "-i", "/bin/rm", NULL },
		"",
		"/bin/rm: remove write-protected regular file '/bin/rm'? ",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Hermes --input no --no-output stderr /bin/rm -i /bin/rm.                                            |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--input", "no", "--no-output", "stderr", "/bin/rm", "-i", "/bin/rm", NULL },
		"",
		"",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Hermes --no-output stderr -- /bin/rm -i /bin/rm.                                                    |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--no-output", "stderr", "--", "/bin/rm", "-i", "/bin/rm", NULL },
		"n",
		"",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Hermes --/no-output stderr /bin/rm -i /bin/rm.                                                      |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/no-output", "stderr", "/bin/rm", "-i", "/bin/rm", NULL },
		"n",
		"/bin/rm: remove write-protected regular file '/bin/rm'? ",
		"",
		TRONDHEIM_EXIT_SUCCESS
	);

	//+=====================================================================================================+
	//| Hermes --/no-output invalid -- /bin/rm -i /bin/rm.                                                  |
	//+=====================================================================================================+
	BifrostTestBin(
		Heap,
		(char *[]) { BIN, "--/no-output", "invalid", "--", "/bin/rm", "-i", "/bin/rm", NULL },
		"n",
		"/bin/rm: remove write-protected regular file '/bin/rm'? ",
		"",
		TRONDHEIM_EXIT_SUCCESS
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
