#pragma once

namespace aal {

/// Interface for asset lists that keep track of whether they have been modified.
class IAssetList {
public:
    /// Returns whether the list has been modified since it was last cleared.
    virtual bool isDirty() const;

    /// Marks the list as unmodified.
    virtual void clearDirty();
};

}  // namespace aal
