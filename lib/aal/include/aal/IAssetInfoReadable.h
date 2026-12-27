#pragma once

#include <prim/seadSafeString.h>

namespace aal {

class AssetInfo;

/// Interface for objects that can provide asset information on demand.
class IAssetInfoReadable {
public:
    /// Reads asset information into `info`. Returns false if the asset was not found.
    virtual bool readAssetInfo(AssetInfo* info, const sead::SafeString& name);
    virtual ~IAssetInfoReadable() = default;
};

}  // namespace aal
