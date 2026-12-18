# The PC executable (Windows, Linux): the SDL3 front end (app/win_main.c)
# on the core, with the presentation and the frame pacing of the Android
# app's (app/present.c, app/vsync.c), and the dashboard (app/ui/).
set(NC_APP_SOURCES
  "${CMAKE_CURRENT_SOURCE_DIR}/app/win_main.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/texauto.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/soundtrack.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/texscan.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/win_mods.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/mod_fit.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/win_auto.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/win_aslr.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/present.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/vsync.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/ui.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/i18n.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/config.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/console_cfg.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/xbox_data.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/library.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/input_map.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/sbc_map.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/sound.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/dash.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/hwtune.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/texshare.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/dash_settings.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/dash_kind.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/dash_memory.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/dash_browse.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/dash_find.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/xemu_import.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/update.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/shortcut.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/steam.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/skin.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/insignia.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/chat.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/chat_tls.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/ogdash.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/homebrew.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/homebrew_ui.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/xiso_build.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/playtime.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/compat_scan.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/autofix.c"
)
if(WIN32)
  enable_language(RC)
  add_executable(xbased WIN32 ${NC_APP_SOURCES} "${CMAKE_CURRENT_SOURCE_DIR}/app/win/xbased.rc")
  # the linker's map: the profile's offsets resolved where there is no debug info (XBASED_PROF)
  target_link_options(xbased PRIVATE "-Wl,-Map=$<TARGET_FILE_DIR:xbased>/xbased.map")
  target_link_libraries(xbased PRIVATE ole32 uuid shell32 mpr ws2_32 advapi32 secur32)   # the desktop shortcuts (app/ui/shortcut.c); mpr: a network drive's share (dash_browse.c)
else()
  add_executable(xbased ${NC_APP_SOURCES})
endif()
# xbased (.exe), with its icon and version on Windows (app/win/xbased.rc)
set_target_properties(xbased PROPERTIES OUTPUT_NAME xbased)
target_link_libraries(xbased PRIVATE xbased_native xbased_hle SDL3::SDL3)
target_include_directories(xbased PRIVATE "${CMAKE_CURRENT_LIST_DIR}/../third_party/stb")  # public domain, vendored
target_compile_options(xbased PRIVATE -Wall -Wno-unused-parameter -Wno-unused-function)
# the mods and cheats the game folders hold (mods/README.md), and the
# dashboard's fonts, beside the executable
add_custom_command(TARGET xbased POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory "${NC_REPO}/mods" "$<TARGET_FILE_DIR:xbased>/mods"
  COMMAND ${CMAKE_COMMAND} -E copy_directory "${NC_REPO}/cheats" "$<TARGET_FILE_DIR:xbased>/cheats"
  COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/app/ui/fonts" "$<TARGET_FILE_DIR:xbased>/fonts")
