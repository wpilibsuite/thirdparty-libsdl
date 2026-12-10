cmake_minimum_required(VERSION 3.16)
project(SDL3-forwarder LANGUAGES C)

set(sdl "${CMAKE_CURRENT_SOURCE_DIR}/../SDL")
set(dynapi "${sdl}/src/dynapi")

# SDL emits its public wrappers (including varargs) before the provider code.
# Compile that portion unchanged so we use the pinned SDL's ABI and wrappers.
set(source "${dynapi}/SDL_dynapi.c")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${source}")
file(READ "${source}" dynapi_source)
string(FIND "${dynapi_source}" "\n#define ENABLE_SDL_CALL_LOGGING " provider_start)
if(provider_start EQUAL -1)
    message(FATAL_ERROR "SDL_dynapi.c changed: check where the public wrappers end")
endif()
string(SUBSTRING "${dynapi_source}" 0 ${provider_start} SDL_DYNAPI_WRAPPERS)
configure_file(SDL_forwarder.c.in SDL_forwarder.c @ONLY)

add_library(SDL3-forwarder STATIC "${CMAKE_CURRENT_BINARY_DIR}/SDL_forwarder.c")
target_include_directories(SDL3-forwarder PRIVATE
    "${sdl}/include/build_config" "${dynapi}"
)
target_include_directories(SDL3-forwarder PUBLIC "${sdl}/include" "${CMAKE_CURRENT_SOURCE_DIR}/include")
# Keep each plugin's wrappers and binding private even when a host exports SDL.
target_compile_definitions(SDL3-forwarder PRIVATE SDL_DECLSPEC=)
set_target_properties(SDL3-forwarder PROPERTIES
    COMPILE_PDB_NAME SDL3-forwarder
    C_VISIBILITY_PRESET hidden
    POSITION_INDEPENDENT_CODE ON
)
