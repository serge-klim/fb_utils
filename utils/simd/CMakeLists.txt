add_library (fbu_simd INTERFACE)

target_sources(fbu_simd PUBLIC FILE_SET HEADERS
               BASE_DIRS ${PROJECT_SOURCE_DIR}
                FILES
				detail.hpp
				vector.hpp
				x64/vector.hpp
				not_supported/vector.hpp
              )

add_library(fb::utils::simd ALIAS fbu_simd)
set_target_properties(fbu_simd PROPERTIES EXPORT_NAME simd)

include(GNUInstallDirs)

install(TARGETS fbu_simd
        EXPORT fb_utils_simd-targets
        COMPONENT simd
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
              )              

install(EXPORT fb_utils_simd-targets
		FILE fb_utils-simd-targets.cmake
		NAMESPACE fb::utils::
        DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME}
        COMPONENT simd
)


