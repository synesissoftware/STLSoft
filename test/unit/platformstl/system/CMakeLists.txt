add_subdirectory(commandline_parser)

# unixstl::pid_sequence is Linux/macOS only. Under USE_UNIXEM,
# PLATFORMSTL_OS_IS_UNIX selects that implementation on Windows and the
# header #errors; skip the unit test for this cell.

if(NOT USE_UNIXEM)

	add_subdirectory(pid_sequence)
endif()

add_subdirectory(console_functions)
add_subdirectory(console_functions.C)
add_subdirectory(str_set)
