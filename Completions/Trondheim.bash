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

_Applets="Artemis Athena Heimdall Hermes"

_Artemis() {
	if [[ "$cur" == "--" ]]; then
		_filedir
	fi

	local OPTS="
		--help
		--no-clobber
		--no-limit
		--output
		--parent
		--threads
		--verbose
		--version"

	local prev="${COMP_WORDS[COMP_CWORD - 1]}"
	local cur="${COMP_WORDS[COMP_CWORD]}"

	case $prev in
		-h | --help | -V | --version)
			return
		;;
		-o | --output)
			_filedir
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

_Athena() {
	if [[ "$cur" == "--" ]]; then
		_filedir
	fi

	local OPTS="
		--force
		--help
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
		-p | --priority)
			local PRIORITY="
				{0..9}
				32767"

			COMPREPLY=($(compgen -W "${PRIORITY[*]}" -- "${cur#*=}"))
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

_Heimdall() {
	local OPTS="
		--cpu-governor
		--help
		--verbose
		--version
		--wait-for-device"

	local prev="${COMP_WORDS[COMP_CWORD - 1]}"
	local cur="${COMP_WORDS[COMP_CWORD]}"

	case "$prev" in
		-c | --cpu-governor)
			local GOVERNOR="$(cat "/sys/devices/system/cpu/cpu0/cpufreq/scaling_available_governors" 2>/dev/null)"

			if [[ -n "$GOVERNOR" ]]; then
				COMPREPLY=($(compgen -W "${GOVERNOR[*]}" -- "${cur#*=}"))
			fi
		;;
		-h | --help | -V | --version)
			return
		;;
		*)
			COMPREPLY=($(compgen -W "${OPTS[*]}" -- "$cur"))
			return
		;;
	esac
}

_Hermes() {
	local OPTS="
		--help
		--input
		--no-output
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
		COMPREPLY=($(compgen -W "${_Applets[*]}" -- "$cur"))
		return
	fi

	local OPTS="
		--help
		--install
		--list
		--verbose
		--version"

	case "$prev" in
		Artemis)
			_Artemis
		;;
		Athena)
			_Athena
		;;
		Heimdall)
			_Heimdall
		;;
		Hermes)
			_Hermes
		;;
		-i | --install)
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
