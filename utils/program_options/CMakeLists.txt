find_package( Boost COMPONENTS program_options url log log_setup REQUIRED )

add_library (fbu_program_options STATIC
                ini_parser.cpp
)

target_sources(fbu_program_options PUBLIC FILE_SET HEADERS
                BASE_DIRS ${PROJECT_SOURCE_DIR}
                FILES
                 validators/chrono.hpp
                 validators/net.hpp
                 net.hpp
                 chrono.hpp
                 ini_parser.hpp
              )
          
add_library(fb::utils::program_options ALIAS fbu_program_options)

target_link_libraries(fbu_program_options 
                        PRIVATE
                        fb::utils::ini_parser
                        PUBLIC 
                        Boost::boost
                        Boost::program_options
                        Boost::url
                        Boost::disable_autolinking
                        )

set_target_properties(fbu_program_options PROPERTIES EXPORT_NAME program_options)

#target_compile_options(fbu_program_options INTERFACE
#     $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX>
#     $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic -Werror>
#)

include(GNUInstallDirs)

install(TARGETS fbu_program_options
        EXPORT fb_utils_program_options-targets
        COMPONENT program_options
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT fb_utils_program_options-targets
		FILE fb_utils-program_options-targets.cmake
		NAMESPACE fb::utils::
        DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME}
        COMPONENT program_options
)



add_library (fbu_program_options_log
             log.cpp
             console_sink.cpp
)

target_sources(fbu_program_options_log PUBLIC FILE_SET HEADERS
                BASE_DIRS ${PROJECT_SOURCE_DIR}
                FILES
                log.hpp
                console_sink.hpp
              )            

add_library(fb::utils::program_options::log ALIAS fbu_program_options_log)

target_compile_definitions(fbu_program_options_log PUBLIC _WIN32_WINNT=0x0602)


target_link_libraries(fbu_program_options_log 
                        PUBLIC 
                        Boost::boost
                        Boost::program_options
                        Boost::log
                        Boost::log_setup
                        Boost::disable_autolinking
                        )

set_target_properties(fbu_program_options_log PROPERTIES EXPORT_NAME program_options_log)

target_compile_options(fbu_program_options_log PRIVATE
     $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX>
#     $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wpedantic -Werror -Wextra -Wno-c++98-compat -Wno-c++98-compat-pedantic -Wno-exit-time-destructors>
)

include(GNUInstallDirs)

install(TARGETS fbu_program_options_log
        EXPORT fb_utils_program_options_log-targets
        COMPONENT program_options_log
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT fb_utils_program_options_log-targets
		FILE fb_utils-program_options_log-targets.cmake
		NAMESPACE fb::utils::
        DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME}
        COMPONENT program_options_log
)
