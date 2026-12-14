#pragma once

// nnware still ships the old-style nn/vfx/vfx_System.h with an opaque nn::vfx::System, while the
// declarations the decompiled game uses (including SearchEmitterSetId) live in the NintendoSDK
// headers.  Forward the old-style include to the complete definition so sead::ptcl::PtclSystem and
// the libraries built on top of it see the real class.
#include <nn/vfx/System.h>
