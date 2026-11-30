# SPDX-License-Identifier: MIT
set(XCB_SOURCE "${DISPLAY_DEPS}/src/libxcb-1.17.0/src")
set(XCB_WM "${DISPLAY_DEPS}/src/xcb-util-wm-0.4.2")
set(XCB_GENERATED "${DISPLAY_DEPS}/xcb/xcb")
if(EXISTS "${XCB_GENERATED}/xproto.c")
  # The compositor only attaches to Xwayland's inherited WM stream.
  # The Xauthority and display discovery entry points are unnecessary.
  set(XCB_CORE xcb_conn.c xcb_out.c xcb_in.c xcb_ext.c xcb_xid.c xcb_list.c)
  list(TRANSFORM XCB_CORE PREPEND "${XCB_SOURCE}/")
  set(XCB_PROTOCOLS xproto.c bigreq.c xc_misc.c shape.c render.c xfixes.c composite.c res.c ewmh.c)
  list(TRANSFORM XCB_PROTOCOLS PREPEND "${XCB_GENERATED}/")
  add_library(fex-xcb STATIC EXCLUDE_FROM_ALL
    ${XCB_CORE} ${XCB_PROTOCOLS} "${XCB_WM}/icccm/icccm.c"
    desktop/wayland/XcbTransport.c)
  # Ounce declares byte-order functions in arpa/inet.h. XCB first reads
  # the eight-byte setup prefix and then reallocates for the full reply.
  set_source_files_properties("${XCB_SOURCE}/xcb_conn.c" PROPERTIES
    COMPILE_OPTIONS "-include;arpa/inet.h;-Wno-alloc-size")
  foreach(File IN ITEMS xcb_conn.c xcb_in.c xcb_out.c)
    set_property(SOURCE "${XCB_SOURCE}/${File}" APPEND PROPERTY
      COMPILE_OPTIONS "-include;${CMAKE_CURRENT_LIST_DIR}/xcb-compat/XcbIo.h")
  endforeach()
  target_compile_definitions(fex-xcb PRIVATE HAVE_SENDMSG=0 USE_POLL=1 XCB_QUEUE_BUFFER_SIZE=16384 IOV_MAX=1024)
  target_include_directories(fex-xcb PUBLIC "${DISPLAY_DEPS}/xcb" "${CMAKE_CURRENT_LIST_DIR}/xcb-compat"
    PRIVATE "${XCB_GENERATED}" "${WAYLAND_SOURCE}/src" "${WAYLAND_GEN}")

  set(XWM_SOURCES shell.c xwayland.c xwm.c selection/dnd.c selection/incoming.c
    selection/outgoing.c selection/selection.c)
  list(TRANSFORM XWM_SOURCES PREPEND "${WLR_SOURCE}/xwayland/")
  add_library(fex-xwm STATIC EXCLUDE_FROM_ALL ${XWM_SOURCES})
  target_compile_definitions(fex-xwm PRIVATE FEX_OUNCE_XWM=1)
  target_include_directories(fex-xwm PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/desktop/wayland"
    "${DISPLAY_DEPS}/src/libdrm-2.4.131/include/drm")
  target_link_libraries(fex-xwm PUBLIC fex-wlroots fex-xcb)
endif()
