#pragma once

#include <aal/IAssetInfoReadable.h>
#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::res {
class Handle;
}

namespace ksys::snd {

/// Holds the list of audio resources loaded from a sound "bars" file.
class ResourceList : public aal::IAssetInfoReadable {
public:
    ~ResourceList() override;

    bool readAssetInfo(aal::AssetInfo* info, const sead::SafeString& name) override;
    bool loadBars(const sead::SafeString& name, sead::Heap* heap);

    void allocHandles(s32 count, sead::Heap* heap);
    bool isReady() const { return mFlags.isOn(Ready); }
    bool hasFailed() const { return mFlags.isOn(Failed); }
    bool isLoadComplete() const { return mFlags.isOn(Ready | Failed); }

private:
    enum Flag : u8 {
        Ready = 1 << 0,
        Failed = 1 << 1,
    };

    sead::Buffer<res::Handle> mHandles;
    sead::BitFlag8 mFlags;
};
KSYS_CHECK_SIZE_NX150(ResourceList, 0x20);

}  // namespace ksys::snd
