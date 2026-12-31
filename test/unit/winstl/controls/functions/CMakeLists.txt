define_automated_test_program(test.unit.winstl.controls.functions entry.cpp)
if(WIN32)
	target_link_libraries(test.unit.winstl.controls.functions
		gdi32
		user32
	)
endif()
