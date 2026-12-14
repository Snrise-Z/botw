#pragma once

#include <prim/seadSafeString.h>

namespace aal {

/// A source that can duck other sound groups. A GroupDucker observes the source through this
/// interface.
class IDuckingSource {
public:
    virtual ~IDuckingSource() = default;

    /// Returns true if the source is currently ducking other groups.
    virtual bool isOnDucking() const = 0;
    /// Invalidates the ducking graph node, forcing it to be recalculated.
    virtual void invalidateORNode() = 0;
    /// Returns the name identifying the source in the ducking graph.
    virtual const sead::SafeStringBase<char>& getDuckingSourceName() const = 0;
};

}  // namespace aal
