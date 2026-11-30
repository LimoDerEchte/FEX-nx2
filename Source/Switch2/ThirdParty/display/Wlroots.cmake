# SPDX-License-Identifier: MIT
set(WLR_SOURCE "${DISPLAY_DEPS}/src/wlroots-0.20.2")
set(WLR_PROTOCOLS "${DISPLAY_DEPS}/src/wayland-protocols-1.48")
if(NOT EXISTS "${WLR_SOURCE}/types/wlr_compositor.c" OR NOT EXISTS "${WAYLAND_FFI}/lib/libxkbcommon.a")
  message(FATAL_ERROR "Run make -C Source/Switch2 display-deps to prepare wlroots")
endif()

# Build the protocol core. FEX owns presentation and exports no Linux GPU backend.
file(MAKE_DIRECTORY "${WAYLAND_GEN}/wlr")
file(MAKE_DIRECTORY "${WAYLAND_GEN}/wayland-protocols")
file(WRITE "${WAYLAND_GEN}/wlr/config.h" "#pragma once\n")
set(WLR_XML
  "${WLR_PROTOCOLS}/stable/xdg-shell/xdg-shell.xml"
  "${WLR_PROTOCOLS}/stable/viewporter/viewporter.xml"
  "${WLR_PROTOCOLS}/staging/fractional-scale/fractional-scale-v1.xml"
  "${WLR_PROTOCOLS}/staging/xdg-activation/xdg-activation-v1.xml"
  "${WLR_PROTOCOLS}/staging/xdg-toplevel-icon/xdg-toplevel-icon-v1.xml"
  "${WLR_PROTOCOLS}/staging/xwayland-shell/xwayland-shell-v1.xml"
  "${WLR_PROTOCOLS}/unstable/xdg-decoration/xdg-decoration-unstable-v1.xml"
  "${WLR_PROTOCOLS}/unstable/text-input/text-input-unstable-v3.xml")
foreach(Xml IN LISTS WLR_XML)
  get_filename_component(Name "${Xml}" NAME_WE)
  set(Header "${WAYLAND_GEN}/${Name}-protocol.h")
  set(Code "${WAYLAND_GEN}/wlr-${Name}-protocol.c")
  set(Enum "${WAYLAND_GEN}/wayland-protocols/${Name}-enum.h")
  add_custom_command(OUTPUT "${Header}" "${Code}" "${Enum}"
    COMMAND "${WAYLAND_SCANNER}" server-header "${Xml}" "${Header}"
    COMMAND "${WAYLAND_SCANNER}" private-code "${Xml}" "${Code}"
    COMMAND "${WAYLAND_SCANNER}" enum-header "${Xml}" "${Enum}"
    DEPENDS "${Xml}" VERBATIM)
  list(APPEND WLR_GENERATED "${Header}" "${Code}" "${Enum}")
endforeach()

file(READ "${CMAKE_CURRENT_LIST_DIR}/WlrootsSources.txt" WLR_FILE_LIST)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/WlrootsSources.txt")
separate_arguments(WLR_FILES UNIX_COMMAND "${WLR_FILE_LIST}")
list(TRANSFORM WLR_FILES PREPEND "${WLR_SOURCE}/")
add_library(fex-wlroots STATIC ${WLR_FILES} ${WLR_GENERATED})
target_compile_definitions(fex-wlroots PUBLIC WLR_USE_UNSTABLE WLR_PRIVATE= PRIVATE _POSIX_C_SOURCE=200809L)
target_include_directories(fex-wlroots PUBLIC "${WLR_SOURCE}/include" "${WAYLAND_FFI}/include/pixman-1" "${WAYLAND_FFI}/include"
  "${DISPLAY_DEPS}/src/libdrm-2.4.131/include/drm" PRIVATE runtime/display)
target_link_libraries(fex-wlroots PUBLIC fex-wayland-server "${WAYLAND_FFI}/lib/libpixman-1.a" "${WAYLAND_FFI}/lib/libxkbcommon.a")
