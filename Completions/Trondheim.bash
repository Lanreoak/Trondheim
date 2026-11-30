#+==============================================================================================================+
#| Copyright (C) 2024-2026 Kolade Ayomide                                                                       |
#+==============================================================================================================+
#| This file is part of Trondheim: `https://codeberg.org/Lanre/Trondheim'.                                      |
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
#| `https://www.gnu.org/licenses'.                                                                              |
#+==============================================================================================================+

#+==============================================================================================================+
#| Built in programs.                                                                                           |
#+==============================================================================================================+
APPLETS="Create Prune Remove Run Swapfile"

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

_Prune() {
	if [[ "$cur" == "--" ]]; then
		_filedir
	fi

	local OPTS="
		--help
		--no-limit
		--parent
		--verbose
		--version"

	local prev="${COMP_WORDS[COMP_CWORD - 1]}"
	local cur="${COMP_WORDS[COMP_CWORD]}"

	case $prev in
		-h | --help | -V | --version)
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

_Remove() {
	if [[ "$cur" == "--" ]]; then
		_filedir
	fi

	local OPTS="
		--clobber
		--help
		--verbose
		--version"

	local prev="${COMP_WORDS[COMP_CWORD - 1]}"
	local cur="${COMP_WORDS[COMP_CWORD]}"

	case $prev in
		-h | --help | -V | --version)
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

_Run() {
	local OPTS="
		--cwd
		--env
		--from-path
		--help
		--parent
		--stdin
		--stderr
		--stdout
		--verbose
		--version"

	local cur="${COMP_WORDS[COMP_CWORD]}"
	local prev="${COMP_WORDS[COMP_CWORD - 1]}"

	case $prev in
		-h | --help | -V | --version)
			return
		;;
		-I | --stdin | -E | --stderr | -O | --stdout)
			_filedir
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

_Swapfile() {
	if [[ "$cur" == "--" ]]; then
		_filedir
	fi

	local OPTS="
		--backup
		--clobber
		--help
		--interactive
		--parent
		--priority
		--size
		--sparse-file
		--verbose
		--version"

	local prev="${COMP_WORDS[COMP_CWORD - 1]}"
	local cur="${COMP_WORDS[COMP_CWORD]}"

	case $prev in
		-h | --help | -V | --version)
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

_Trondheim() {
	local prev="${COMP_WORDS[COMP_CWORD - 1]}"
	local cur="${COMP_WORDS[COMP_CWORD]}"

	if [[ $COMP_CWORD -eq 1 && "$cur" != -* ]] || [[ $COMP_CWORD -eq 2 && "$prev" == "--" ]]; then
		COMPREPLY=($(compgen -W "${APPLETS[*]}" -- "$cur"))
		return
	fi

	local OPTS="
		--help
		--install
		--list
		--parent
		--verbose
		--version"

	if [[ ${COMP_WORDS[1]} == "--" ]]; then
		prev="${COMP_WORDS[2]}"
	fi

	if [[ ${COMP_WORDS[1]} != -* ]]; then
		prev="${COMP_WORDS[1]}"
	fi

	case "$prev" in
		Create)
			_Create
		;;
		Prune)
			_Prune
		;;
		Remove)
			_Remove
		;;
		Run)
			_Run
		;;
		Swapfile)
			_Swapfile
		;;
		-I | --install)
			_filedir
			return
		;;
		-h | --help | -V | --version)
			return
		;;
		*)
			if [[ "$cur" == -* ]]; then
				COMPREPLY=($(compgen -W "${OPTS[*]}" -- "$cur"))
			fi
		;;
	esac
}

complete -F _Trondheim Trondheim
