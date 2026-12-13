define_automated_test_program(test.unit.winstl.controls.functions.C entry.c)
if(WIN32)
	target_link_libraries(test.unit.winstl.controls.functions.C
		gdi32
		user32
	)
endif()
