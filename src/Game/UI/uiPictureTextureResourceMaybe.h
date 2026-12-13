#pragma once

#include "KingSystem/Resource/resResource.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// A texture resource used by the picture loader. Only the parts needed by
/// ksys::res::EntryFactory have been decompiled so far, so the members are still unnamed.
class PictureTextureResourceMaybe : public ksys::res::Resource {
    SEAD_RTTI_OVERRIDE(PictureTextureResourceMaybe, ksys::res::Resource)

public:
    PictureTextureResourceMaybe();
    ~PictureTextureResourceMaybe() override;

    s32 getLoadDataAlignment() const override { return 0x2000; }

private:
    u8 _38[0x28];  // 0x38
};
KSYS_CHECK_SIZE_NX150(PictureTextureResourceMaybe, 0x60);

}  // namespace uking::ui
