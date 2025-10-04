find_package(Boost COMPONENTS unit_test_framework REQUIRED )

add_executable (fb_utils_test
		test.cpp
        test_flags.cpp
		test_net_parsers.cpp
		test_ini_parser.cpp
		test_simd.cpp
		test_log.cpp
		histogram_test.cpp
)

target_link_libraries(fb_utils_test
		fb::utils::utils
		fb::utils::flags
		fb::utils::program_options
		fb::utils::ini_parser
		fb::utils::log
		fb::utils::boost_log
		fb::utils::simd
	    Boost::disable_autolinking
        Boost::boost
		Boost::unit_test_framework
)

target_compile_options(fb_utils_test PRIVATE
     $<$<CXX_COMPILER_ID:MSVC>:/bigobj>
)

if (MSVC)
    target_compile_options(fb_utils_test PRIVATE /arch:AVX512)
else()
    target_compile_options(fb_utils_test PRIVATE -mamx-avx512)
endif()

add_test(NAME test COMMAND fb_utils_test WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
