#pragma once

#include "KingSystem/Terrain/teraSystem.h"

namespace ksys::tera {

/// The grass renderer owned by ksys::tera::Core. Not decompiled yet; only the interface used by
/// the event actions is declared here.
class Core::Grass {
public:
    /// Enables or disables the grass and resets the state of every grass cell.
    void setEnabled(bool enabled);
};

}  // namespace ksys::tera
