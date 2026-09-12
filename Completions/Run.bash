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

_Run() {
	local OPTS="
		--cwd
		--env
		--from-path
		--help
		--no-output
		--stdin
		--verbose
		--version"

	local cur="${COMP_WORDS[COMP_CWORD]}"
	local prev="${COMP_WORDS[COMP_CWORD - 1]}"

	case $prev in
		-h | --help | -V | --version)
			return
		;;
		-n | --no-output)
			local STREAM="
				all
				stderr
				stdout"

			local realcur="${cur##*,}"
			local prefix="${cur%$realcur}"
			local suffix=""

			for WORD in $STREAM; do
				if ! [[ "$prefix" == *"$WORD"* ]]; then
					TYPE_COLS="$WORD ${TYPE_COLS:-""}"
				fi
			done

			compopt -o nospace

			if [[ -n "$cur" && -z ${cur##*,} ]]; then
				suffix=","
			fi

			COMPREPLY=($(compgen -P "$prefix" -W "$TYPE_COLS" -S "$suffix" -- $realcur))
			return
		;;
		*)
			if [[ "$cur" == -* ]]; then
				COMPREPLY=($(compgen -W "${OPTS[*]}" -- "$cur"))
				return
			fi

			local Files=""

			for Dir in $(echo "$PATH" | tr ':' ' ') $PWD; do
				if [[ -d "$Dir" ]]; then
					for File in $(ls "$Dir" 2>/dev/null); do
						[[ -f "$Dir/$File" && -x "$Dir/$File" ]] && Files+="$File "
					done
				fi
			done

			COMPREPLY=($(compgen -W "${Files[*]}" -- "$cur"))
			_filedir
			return
		;;
	esac
}

complete -F _Run Run
