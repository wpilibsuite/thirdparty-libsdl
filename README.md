# thirdparty-libsdl

This repo contains the build tools to build [libsdl](https://github.com/libsdl-org/SDL). 3 different versions are built. Shared and Static are built, with a shared CRT on Windows.
And then a SharedStaticCRT variant is built for standalone use on Windows.

### Building Instructions

`./gradlew build` will initiate the build for your platform. The built headers, sources, and libraries will be placed in `build/allOutputs`. Note that you **must** use a VS Developer Prompt on Windows.

### SDL forwarder

Run `./gradlew build -PlibsdlForwarder` to build the static
`org.wpilib.thirdparty:libsdl-forwarder` artifact. Link the forwarder into a
plugin that uses an SDL runtime supplied by its host. The archive contains
SDL's dynapi wrappers and carries no SDL backend or platform classes.

Include `<WPI_SDL_dynapi.h>` and call `WPI_SDL_BindDynAPI(entry)` with the
host's `SDL_DYNAPI_entry` function pointer during plugin initialization.
After it returns true, use the ordinary `<SDL3/...>` APIs. If it returns
false, skip the plugin's SDL features. Calling SDL before a successful bind
aborts. Keep the host loaded while the plugin uses SDL.
