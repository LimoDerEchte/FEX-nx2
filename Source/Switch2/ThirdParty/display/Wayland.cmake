# SPDX-License-Identifier: MIT
set(DISPLAY_DEPS "${CMAKE_CURRENT_SOURCE_DIR}/build/deps")
set(LUNASVG_SOURCE "${DISPLAY_DEPS}/src/lunasvg-3.5.0")
set(WAYLAND_SOURCE "${DISPLAY_DEPS}/src/wayland-1.26.0")
set(WAYLAND_FFI "${DISPLAY_DEPS}/ounce")
if(NOT EXISTS "${WAYLAND_FFI}/lib/libffi.a" OR NOT EXISTS "${WAYLAND_SOURCE}/src/wayland-server.c"
    OR NOT EXISTS "${LUNASVG_SOURCE}/CMakeLists.txt")
  message(FATAL_ERROR "Run make -C Source/Switch2 display-deps before configuring Wayland")
endif()
find_program(WAYLAND_SCANNER wayland-scanner REQUIRED)
set(WAYLAND_GEN "${CMAKE_CURRENT_BINARY_DIR}/wayland")
file(MAKE_DIRECTORY "${WAYLAND_GEN}")
file(WRITE "${WAYLAND_GEN}/config.h" "#pragma once\n#define PACKAGE \"wayland\"\n#define PACKAGE_VERSION \"1.26.0\"\n")
configure_file(desktop/wayland/WaylandVersion.h "${WAYLAND_GEN}/wayland-version.h" COPYONLY)
function(FexWaylandProtocol Name Xml)
  add_custom_command(OUTPUT "${WAYLAND_GEN}/${Name}-server-protocol.h" "${WAYLAND_GEN}/${Name}-protocol.c"
    COMMAND "${WAYLAND_SCANNER}" server-header "${Xml}" "${WAYLAND_GEN}/${Name}-server-protocol.h"
    COMMAND "${WAYLAND_SCANNER}" private-code "${Xml}" "${WAYLAND_GEN}/${Name}-protocol.c"
    DEPENDS "${Xml}" VERBATIM)
endfunction()
FexWaylandProtocol(wayland "${WAYLAND_SOURCE}/protocol/wayland.xml")
add_library(fex-wayland-server STATIC
  "${WAYLAND_SOURCE}/src/wayland-server.c" "${WAYLAND_SOURCE}/src/connection.c" "${WAYLAND_SOURCE}/src/wayland-util.c"
  "${WAYLAND_GEN}/wayland-protocol.c" "${WAYLAND_GEN}/wayland-server-protocol.h"
  desktop/wayland/OunceWaylandLoop.c desktop/wayland/OunceWaylandOS.c)
target_include_directories(fex-wayland-server PUBLIC "${WAYLAND_SOURCE}/src" "${WAYLAND_GEN}" desktop/wayland
  PRIVATE "${WAYLAND_FFI}/include")
target_link_libraries(fex-wayland-server PUBLIC "${WAYLAND_FFI}/lib/libffi.a")
include(ThirdParty/display/Wlroots.cmake)
include(ThirdParty/display/Xcb.cmake)
target_include_directories(fex-switch2-guest PRIVATE runtime/display)
target_sources(fex-switch2-guest PRIVATE desktop/wayland/WaylandWindow.c runtime/display/OunceShm.cpp)
target_link_libraries(fex-switch2-guest PRIVATE fex-wlroots)
if(TARGET fex-xwm)
  target_link_libraries(fex-switch2-guest PRIVATE fex-xwm)
  target_compile_definitions(fex-switch2-guest PRIVATE FEX_OUNCE_XWM=1)
  target_compile_definitions(fex-wayland-server PRIVATE FEX_OUNCE_XWM=1)
endif()
function(FexDesktopSvg)
  # The dependency generates pkg-config files using an absolute install path.
  set(CMAKE_INSTALL_PREFIX "${CMAKE_CURRENT_BINARY_DIR}/lunasvg-install")
  set(LUNASVG_BUILD_EXAMPLES OFF)
  set(LUNASVG_DISABLE_LOAD_SYSTEM_FONTS ON)
  set(PLUTOVG_DISABLE_FONT_FACE_CACHE_LOAD ON)
  set(HAVE_THREADS_H OFF)
  add_subdirectory("${LUNASVG_SOURCE}" "${CMAKE_CURRENT_BINARY_DIR}/lunasvg" EXCLUDE_FROM_ALL)
  target_compile_options(plutovg PRIVATE -include stdint.h)
endfunction()
FexDesktopSvg()
target_link_libraries(fex-switch2-guest PRIVATE lunasvg)
target_compile_definitions(fex-switch2-guest PRIVATE FEX_OUNCE_WAYLAND=1 FEX_DESKTOP_SVG=1)
