#pragma once

#include <aal/IAssetInfoReadable.h>
#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::res {
class Handle;
}

namespace ksys::snd {

/// Holds the list of audio resources loaded from a sound "bars" file.
class ResourceList : public aal::IAssetInfoReadable {
public:
    virtual ~ResourceList();

    bool readAssetInfo(aal::AssetInfo* info, const sead::SafeString& name) override;
    bool loadBars(const sead::SafeString& name, res::Handle* pack);

    bool isReady() const { return mFlag; }

private:
    /* 0x08 */ s32 mNumHandles = 0;
    /* 0x10 */ res::Handle* mHandles = nullptr;
    /* 0x18 */ bool mFlag = false;
};
KSYS_CHECK_SIZE_NX150(ResourceList, 0x20);

}  // namespace ksys::snd
