add_library (fbu_ini_parser
             ini_parser.cpp
)

target_sources(fbu_ini_parser PUBLIC FILE_SET HEADERS
               BASE_DIRS ${PROJECT_SOURCE_DIR}
               FILES
                 ini_parser.hpp
              )


add_library(fb::utils::ini_parser ALIAS fbu_ini_parser)

set_target_properties(fbu_ini_parser PROPERTIES EXPORT_NAME ini_parser)

include(GNUInstallDirs)

install(TARGETS fbu_ini_parser
        EXPORT fb_utils_ini_parser-targets
        COMPONENT ini_parser
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT fb_utils_ini_parser-targets
		FILE fb_utils-ini_parser-targets.cmake
		NAMESPACE fb::utils::
        DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME}
        COMPONENT ini_parser
)
