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

complete -F _Heimdall Heimdall
