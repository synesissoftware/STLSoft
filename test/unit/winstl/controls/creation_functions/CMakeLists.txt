define_automated_test_program(test.unit.winstl.controls.creation_functions entry.cpp)
if(WIN32)
	target_link_libraries(test.unit.winstl.controls.creation_functions
		gdi32
		user32
	)
endif()
