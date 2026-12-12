#pragma once

#include <prim/seadSafeString.h>

namespace aal {

class AssetInfo;

/// Interface for objects that can provide asset information on demand.
class IAssetInfoReadable {
public:
    virtual ~IAssetInfoReadable() = default;

    /// Reads asset information into `info`. Returns false if the asset was not found.
    virtual bool readAssetInfo(AssetInfo* info, const sead::SafeString& name) { return false; }
};

}  // namespace aal
