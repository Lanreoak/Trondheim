#+==============================================================================================================+
#| Copyright (C) 2024-2026 Kolade Ayomide                                                                       |
#+==============================================================================================================+
#| This file is part of Trondheim: <https://codeberg.org/Lanre/Trondheim/>.                                     |
#+==============================================================================================================+
#| This program is free software: you can redistribute it and / or modify it under the terms of the GNU         |
#| General Public License as published by the Free Software Foundation, either version 3 of the License,        |
#| or (at your option) any later version.                                                                       |
#|                                                                                                              |
#| This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even       |
#| the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public      |
#| License for more details.                                                                                    |
#|                                                                                                              |
#| You should have received a copy of the GNU General Public License along with this program. If not, see       |
#| <https://www.gnu.org/licenses/>.                                                                             |
#+==============================================================================================================+

_Create() {
	if [[ "$cur" == "--" ]]; then
		_filedir
	fi

	local OPTS="
		--backup
		--clobber
		--device-number
		--filetype
		--help
		--interactive
		--mode
		--owner
		--parent
		--target
		--verbose
		--version"

	local prev="${COMP_WORDS[COMP_CWORD - 1]}"
	local cur="${COMP_WORDS[COMP_CWORD]}"

	case $prev in
		-h | --help | -V | --version)
			return
		;;
		-f | --filetype)
			local FILETYPE="
				block
				char
				directory
				fifo
				hardlink
				regular
				symlink"

			COMPREPLY=($(compgen -W "${FILETYPE[*]}" -- "${cur#*=}"))
			return
		;;
		*)
			if [[ "$cur" == -* ]]; then
				COMPREPLY=($(compgen -W "${OPTS[*]}" -- "$cur"))
			fi

			_filedir
			return
		;;
	esac
}

complete -F _Create Create
