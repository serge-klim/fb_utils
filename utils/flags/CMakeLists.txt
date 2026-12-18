find_package( Boost REQUIRED )

add_library (fbu_flags INTERFACE)

target_sources(fbu_flags PUBLIC FILE_SET HEADERS
                BASE_DIRS ${PROJECT_SOURCE_DIR}
                 FILES
                 parser/flags.hpp
                 flags.hpp
              )

add_library(fb::utils::flags ALIAS fbu_flags)

target_link_libraries(fbu_flags 
                        INTERFACE 
                        Boost::boost
                        )
                        
set_target_properties(fbu_flags PROPERTIES EXPORT_NAME flags)

include(GNUInstallDirs)

install(TARGETS fbu_flags
        EXPORT fb_utils_flags-targets
        COMPONENT flags
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT fb_utils_flags-targets
		FILE fb_utils-flags-targets.cmake
		NAMESPACE fb::utils::
        DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME}
        COMPONENT flags
)
