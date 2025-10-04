cmake_minimum_required(VERSION 3.31)

project(fb_utils VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option (BUILD_TESTS "build tests" ON)
option (BUILD_BENCHMARK "build benchmark" OFF)

add_subdirectory(utils)
add_subdirectory(utils/flags)
add_subdirectory(utils/ini_parser)
add_subdirectory(utils/simd)
add_subdirectory(utils/program_options)
add_subdirectory(utils/log)

if(BUILD_TESTS)
  include(CTest)
  enable_testing()
  add_subdirectory(test)
endif ()

if (BUILD_BENCHMARK)
   find_package(benchmark CONFIG)
   if(benchmark_FOUND)
     add_subdirectory(benchmark)
   endif ()
endif ()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

write_basic_package_version_file(
		${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}-config-version.cmake
		VERSION ${PROJECT_VERSION}
		COMPATIBILITY AnyNewerVersion
)

configure_package_config_file(${PROJECT_SOURCE_DIR}/cmake/config.cmake.in
							${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}-config.cmake
							INSTALL_DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME}
							#NO_SET_AND_CHECK_MACRO
)

install(FILES 
			${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}-config.cmake
#			${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}-config-version.cmake
		DESTINATION
            ${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME}
		    #${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

