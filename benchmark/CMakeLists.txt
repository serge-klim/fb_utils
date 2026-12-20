#find_package(Boost REQUIRED CONFIG)


add_executable (benchmark
        map_bm.cpp
        avx256.cpp
        )

target_link_libraries(benchmark
        benchmark::benchmark
        fb::utils::simd
        #Boost::boost
        #Boost::disable_autolinking
        )

if (MSVC)
    target_compile_options(benchmark PRIVATE /arch:AVX512)
else()
    target_compile_options(benchmark PRIVATE -mavx512f -mavx512bw)
endif()
