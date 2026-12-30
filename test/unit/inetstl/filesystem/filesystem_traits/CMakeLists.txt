define_automated_test_program(test.unit.inetstl.filesystem.filesystem_traits entry.cpp)

target_link_libraries(test.unit.inetstl.filesystem.filesystem_traits
	wininet
)
