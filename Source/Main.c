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

#include "Trondheim.h"

int main(int Argc, char *Argv[]) {
	Argc = TrondheimMain(TrondheimHeap, Argc, Argv);

	for (size_t Index = 0; Index < TRONDHEIM_MAX_HEAP; Index += 1) {
		BifrostFree(TrondheimHeap[Index].Ptr, TrondheimHeap[Index].Cap, 1, BIFROST_MEM_ZEROED);
	}

	return Argc;
}
