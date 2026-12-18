find_package(Boost REQUIRED )

add_library (fbu_utils
             $<$<BOOL:${WIN32}>:win/thread.cpp>
             $<$<NOT:$<BOOL:${WIN32}>>:posix/thread.cpp>
             $<$<BOOL:${WIN32}>:win/sysinfo.cpp>
             $<$<NOT:$<BOOL:${WIN32}>>:posix/sysinfo.cpp>
             $<$<BOOL:${WIN32}>:win/memory.cpp>
             $<$<NOT:$<BOOL:${WIN32}>>:posix/memory.cpp>
             $<$<BOOL:${WIN32}>:win/huge_pages.cpp>
             $<$<NOT:$<BOOL:${WIN32}>>:posix/huge_pages.cpp>
)

target_sources(fbu_utils PUBLIC FILE_SET HEADERS
                BASE_DIRS ${PROJECT_SOURCE_DIR}
                FILES
                 thread.hpp
                 sysinfo.hpp
                 memory.hpp
                 buffer.hpp
                 huge_pages.hpp
                 workarounds.hpp
                 histogram/chrono_axes.hpp
                 $<$<BOOL:${WIN32}>:win/experimental/sysinfo.hpp>
              )          

add_library(fb::utils::utils ALIAS fbu_utils)

target_compile_options(fbu_utils PRIVATE
     $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX /EHsc>
 #    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic -Werror -Wno-c++98-compat>
)

target_compile_definitions(fbu_utils PRIVATE
      $<$<CXX_COMPILER_ID:MSVC>:WIN32_LEAN_AND_MEAN _WIN32_WINNT=0x0A00> # Don't include most of Windows.h
)


target_link_libraries(fbu_utils PUBLIC 
                        Boost::boost
                        Boost::disable_autolinking
                        )
set_target_properties(fbu_utils PROPERTIES EXPORT_NAME utils)
include(GNUInstallDirs)

install(TARGETS fbu_utils
        EXPORT fb_utils_utils-targets
        COMPONENT utils
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT fb_utils_utils-targets
		FILE fb_utils-utils-targets.cmake
		NAMESPACE fb::utils::
          DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME}
        COMPONENT utils
)


add_library (fbu_nic_addresses 
                 $<$<PLATFORM_ID:Windows>:
                        win/nic_addresses.cpp
                 >
                 $<$<NOT:$<PLATFORM_ID:Windows>>:
                        posix/nic_addresses.cpp
                 >
             )

target_sources(fbu_nic_addresses PUBLIC FILE_SET HEADERS
                BASE_DIRS ${PROJECT_SOURCE_DIR}
                FILES
                detail/nic_addresses.hpp
                nic_addresses.hpp
                 $<$<PLATFORM_ID:Windows>:win/nic_addresses.hpp>
              )
        

add_library(fb::utils::nic_addresses ALIAS fbu_nic_addresses)

target_link_libraries(fbu_nic_addresses
             PUBLIC
                $<$<PLATFORM_ID:Windows>:Ws2_32.lib>
                Boost::boost
                Boost::disable_autolinking
            )
set_target_properties(fbu_nic_addresses PROPERTIES EXPORT_NAME nic_addresses)

include(GNUInstallDirs)

install(TARGETS fbu_nic_addresses
        EXPORT fb_utils_nic_addresses-targets
        COMPONENT nic_addresses
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT fb_utils_nic_addresses-targets
		FILE fb_utils-nic_addresses-targets.cmake
		NAMESPACE fb::utils::
          DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME}
          COMPONENT nic_addresses
)


