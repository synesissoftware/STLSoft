# unixstl::pid_sequence is Linux/macOS only. Under USE_UNIXEM,
# PLATFORMSTL_OS_IS_UNIX selects that implementation on Windows and the
# header #errors; skip the example for this cell.

if(NOT USE_UNIXEM)

	add_subdirectory(pid_sequence)
endif()
