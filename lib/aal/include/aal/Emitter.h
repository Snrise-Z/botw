#pragma once

#include <prim/seadSafeString.h>

namespace aal {

class AssetInfo;
class IAssetInfoReadable;

class Emitter {
public:
    static bool searchAssetInfo(AssetInfo* info, IAssetInfoReadable* reader,
                                const sead::SafeStringBase<char>& name, bool flag);
};

}  // namespace aal
