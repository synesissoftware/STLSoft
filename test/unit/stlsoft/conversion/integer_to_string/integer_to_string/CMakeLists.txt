list(APPEND X_GCC_CUSTOM_WARNINGS_TO_BE_SUPPRESSED
	deprecated-declarations
)
list(APPEND X_MSVC_CUSTOM_WARNINGS_TO_BE_SUPPRESSED
	4996
)

define_automated_test_program(test.unit.stlsoft.conversion.integer_to_string.integer_to_string entry.cpp)
