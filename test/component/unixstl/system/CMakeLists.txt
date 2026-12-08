add_subdirectory(environment_variable)
add_subdirectory(console_functions)
add_subdirectory(console_functions.C)
add_subdirectory(directory_functions)
add_subdirectory(directory_functions.C)
add_subdirectory(home_directory)

# unixstl::pid_sequence is Linux/macOS only. Under USE_UNIXEM the header
# #errors on Windows; skip the component test for this cell.

if(NOT USE_UNIXEM)

	add_subdirectory(pid_sequence)
endif()

add_subdirectory(process_paths)
add_subdirectory(system_traits)
