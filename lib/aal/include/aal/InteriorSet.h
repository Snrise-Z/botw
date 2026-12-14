#pragma once

#include <basis/seadTypes.h>

namespace aal {

class Interior;

/// A set of interiors that can be selected for an output device.
class InteriorSet {
public:
    /// Number of interiors in the set.
    s32 getNumOfInterior() const;
    /// Returns the interior at @p index (clamped to the valid range).
    Interior* getInterior(s32 index) const;
};

}  // namespace aal
