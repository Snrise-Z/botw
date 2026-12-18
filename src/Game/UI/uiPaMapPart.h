#pragma once

#include <math/seadVector.h>

namespace uking::ui {

/// The map pane part that renders the map tiles and converts between world and screen positions.
/// Not decompiled yet; only the interface needed by map markers is declared here.
class PaMapPart {
public:
    /// Converts the world position @a pos to a map screen position and writes it to @a out.
    void worldPosToScreenPos(const sead::Vector3f& pos, sead::Vector2f* out) const;
};

/// The map pane part that is currently active, or null if the map app is not open.
extern PaMapPart* sPaMapPart __attribute__((visibility("hidden")));

}  // namespace uking::ui
