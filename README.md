# thirdparty-libsdl

This repo contains the build tools to build [libsdl](https://github.com/libsdl-org/SDL). 3 different versions are built. Shared and Static are built, with a shared CRT on Windows.
And then a SharedStaticCRT variant is built for standalone use on Windows.

### Building Instructions

`./gradlew build` will initiate the build for your platform. The built headers, sources, and libraries will be placed in `build/allOutputs`. Note that you **must** use a VS Developer Prompt on Windows.

When linking SDL 3.5.2 statically on macOS, add `-framework UserNotifications -framework Security` to the existing linker flags.

### Package versions

Set `ext.pub_version` in `build.gradle` and use the matching Git tag with a `v` prefix for releases. Both NuGet packages convert a stable build revision such as `3.4.22-1` to `3.4.22.1`. For a beta, use a version such as `3.5.2-beta.1` and tag `v3.5.2-beta.1`. Maven and NuGet both keep the beta suffix.
