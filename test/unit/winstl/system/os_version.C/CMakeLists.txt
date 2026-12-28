list(APPEND X_MSVC_CUSTOM_WARNINGS_TO_BE_SUPPRESSED
	4232
	4996
)
define_automated_test_program(test.unit.winstl.system.os_version.C entry.c)
