# SDL 3.5.2 drops the framework links when notifications are off, but still
# selects the Cocoa backend. Use SDL's dummy backend after source selection.
function(disable_cocoa_notifications)
  if(SDL_NOTIFICATION_COCOA AND NOT SDL_NOTIFICATION)
    set_source_files_properties(src/notification/cocoa/SDL_cocoanotification.m
      PROPERTIES HEADER_FILE_ONLY ON)
    sdl_sources("${SDL3_SOURCE_DIR}/src/notification/dummy/SDL_dummynotification.c")
  endif()
endfunction()

cmake_language(DEFER CALL disable_cocoa_notifications)
