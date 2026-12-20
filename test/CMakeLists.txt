find_package(Boost COMPONENTS unit_test_framework REQUIRED )

add_executable (fb_utils_test
		test.cpp
        test_flags.cpp
		test_net_parsers.cpp
		test_ini_parser.cpp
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
	    Boost::disable_autolinking
        Boost::boost
		Boost::unit_test_framework
)

target_compile_options(fb_utils_test PRIVATE
     $<$<CXX_COMPILER_ID:MSVC>:/bigobj>
)

add_test(NAME test COMMAND fb_utils_test WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

# the simd tests must be compiled with AVX512 enabled, keep them in a separate
# binary so the rest of the tests still run on machines without AVX512
add_executable (fb_utils_simd_test
		test_simd.cpp
)

target_link_libraries(fb_utils_simd_test
		fb::utils::simd
	    Boost::disable_autolinking
        Boost::boost
		Boost::unit_test_framework
)

if (MSVC)
    target_compile_options(fb_utils_simd_test PRIVATE /arch:AVX512)
else()
    target_compile_options(fb_utils_simd_test PRIVATE -mavx512f -mavx512bw)
endif()

add_test(NAME simd_test COMMAND fb_utils_simd_test WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
