#pragma once

#include <basis/seadTypes.h>

namespace ksys::snd {

/// Manages the BGM instances that belong to one BGM group.
// FIXME: incomplete. Only the parts needed by the Kokko event BGM are modelled.
class BgmGroup {
public:
    /// Enables or disables the group's BGM instance.
    /// The body (0x7100ffbea8) has not been decompiled yet; only its signature is known.
    void setBgmEnabled(bool enabled);
};

}  // namespace ksys::snd
