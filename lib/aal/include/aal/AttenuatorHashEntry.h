#pragma once

#include <basis/seadTypes.h>

namespace aal {

class Attenuator;

/// A sorted lookup entry of the attenuation manager's attenuator hash table.
struct AttenuatorHashEntry {
    u32 nameHash;            // 0x00
    Attenuator* attenuator;  // 0x08
};

}  // namespace aal
