add_library (fbu_log INTERFACE)

target_sources(fbu_log PUBLIC FILE_SET HEADERS
                BASE_DIRS ${PROJECT_SOURCE_DIR}
                FILES
				log.hpp
                )

add_library(fb::utils::log ALIAS fbu_log)
set_target_properties(fbu_log PROPERTIES EXPORT_NAME log)

find_package( Boost COMPONENTS log log_setup REQUIRED CONFIG)

add_library (fbu_boost_log INTERFACE)

target_sources(fbu_boost_log PUBLIC FILE_SET HEADERS
                BASE_DIRS ${PROJECT_SOURCE_DIR}
                FILES
				boost_log.hpp
                )

add_library(fb::utils::boost_log ALIAS fbu_boost_log)

target_link_libraries(fbu_boost_log 
                        INTERFACE 
                        fb::utils::log
                        Boost::log
                        Boost::log_setup        
                        Boost::disable_autolinking
                        )

set_target_properties(fbu_boost_log PROPERTIES EXPORT_NAME boost_log)

include(GNUInstallDirs)

install(TARGETS fbu_log
        EXPORT fb_utils_log-targets
        COMPONENT log
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT fb_utils_log-targets
		FILE fb_utils-log-targets.cmake
		NAMESPACE fb::utils::
        DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME}
#        EXPORT_PACKAGE_DEPENDENCIES
        COMPONENT log
)

install(TARGETS fbu_boost_log
        EXPORT fb_utils_boost_log-targets
        COMPONENT boost_log
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT fb_utils_boost_log-targets
		FILE fb_utils-boost_log-targets.cmake
		NAMESPACE fb::utils::
        DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME}
        COMPONENT boost_log
)
