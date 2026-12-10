#pragma once

#include <SDL3/SDL_stdinc.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Signature of the SDL_DYNAPI_entry function provided by the host's SDL. */
typedef Sint32 (SDLCALL *WPI_SDL_DynAPIEntry)(Uint32 version, void *table, Uint32 size);

/**
 * Bind this module's SDL calls to the host. Bind before this module's first SDL
 * call, while no other thread is using the host's SDL. Keep the host loaded
 * while the module uses SDL. An SDL call before binding aborts.
 *
 * @param entry the host's SDL_DYNAPI_entry.
 * @return true on success, including a repeat bind to the same host. A null
 *         entry, an incompatible table, or a different host after binding
 *         returns false and preserves the previous state.
 */
bool SDLCALL WPI_SDL_BindDynAPI(WPI_SDL_DynAPIEntry entry);

#ifdef __cplusplus
}
#endif
