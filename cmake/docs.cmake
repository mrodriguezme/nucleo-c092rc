# SPDX-License-Identifier: MIT
#
# Copyright 2026 Michael Rodriguez <me@mrodriguez.me>
#
# Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
# documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
# rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit
# persons to whom the Software is furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all copies or substantial portions of the
# Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
# THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS
# OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
# OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

find_package(Doxygen REQUIRED)

set(DOXY_CCDB_DIR "${CMAKE_BINARY_DIR}/doxygen_ccdb")
set(DOXY_STRIP_FLAGS "crt0|printf|scanf")

file(GLOB _clang_inc_dirs "/usr/lib/llvm-19/lib/clang/*/include")
set(DOXY_CLANG_INC "")

list(GET _clang_inc_dirs 0 DOXY_CLANG_INC)

execute_process(
	COMMAND ${CMAKE_C_COMPILER} --specs=picolibc.specs -E -x c /dev/null -v
	ERROR_VARIABLE _cc_verbose
	OUTPUT_QUIET
)

set(_inc_dirs "")

if (_cc_verbose MATCHES "#include <\\.\\.\\.> search starts here:\n(.*)\nEnd of search list")
	string(REPLACE "\n" ";" _lines "${CMAKE_MATCH_1}")

	foreach (_l IN LISTS _lines)
		string(STRIP "${_l}" _l)

		if (_l AND NOT _l MATCHES "^#" AND NOT _l MATCHES "/gcc/[^/]+/[^/]+/include")
			list(APPEND _inc_dirs "-isystem" "${_l}")
		endif()
	endforeach()
endif()

string(
	REPLACE ";" " " DOXY_CLANG_OPTS
	"-isystem ${DOXY_CLANG_INC} ${_inc_dirs}"
)

add_custom_command(
	OUTPUT  "${DOXY_CCDB_DIR}/compile_commands.json"
	COMMAND ${CMAKE_COMMAND} -E make_directory "${DOXY_CCDB_DIR}"
	COMMAND ${CMAKE_COMMAND}
		"-DIN=${CMAKE_BINARY_DIR}/compile_commands.json"
		"-DOUT=${DOXY_CCDB_DIR}/compile_commands.json"
		"-DSTRIP=${DOXY_STRIP_FLAGS}"
		-P "${CMAKE_CURRENT_LIST_DIR}/ccdb_strip.cmake"
	DEPENDS "${CMAKE_BINARY_DIR}/compile_commands.json"
		"${CMAKE_CURRENT_LIST_DIR}/ccdb_strip.cmake"
	VERBATIM
)

add_custom_target(
	docs ALL
	COMMAND ${CMAKE_COMMAND} -E env
		"DOXY_CCDB_DIR=${DOXY_CCDB_DIR}"
		"DOXY_CLANG_OPTS=${DOXY_CLANG_OPTS}"
		${DOXYGEN_EXECUTABLE} "${CMAKE_SOURCE_DIR}/docs/Doxyfile"
		DEPENDS "${DOXY_CCDB_DIR}/compile_commands.json"
		WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
		VERBATIM
)
