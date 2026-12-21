#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysAnimationAccessKey.h"
#include "gsys/gsysG3dResAnimationEx.h"
#include "gsys/gsysIModelAnimationCallback.h"
#include "gsys/gsysMaterialAnmSlot.h"
#include "gsys/gsysModelAnimationDebugInfo.h"
#include "gsys/gsysSkeletalAnm.h"
#include "gsys/gsysSkeletalAnmSlot.h"

namespace nn::g3d {
struct SkeletonData;
}

namespace gsys {

class PartialSkeletalAnmBase;

class ModelAnimation {
public:
    struct CreateArg {
        CreateArg();

        u32 mSkeletalAnimNum;  // 0x0
        u32 mMaterialAnimNum;  // 0x4
        /// The skeleton each animation resource is retargeted to, or null when it is not
        /// retargeted (in which case the whole array is null).
        nn::g3d::SkeletonData** mSkeletons;  // 0x8
    };

    /// Returns the number of skeletal animations held by the model resource.
    s32 getSkeletalAnmNum() const { return mSkeletalAnms.size(); }

    s32 getMaterialAnmNum(MaterialAnmType type) const;
    void setSkeletalAnmByKey(s32 index, AnimationAccessKey<SkeletalAnmType> key,
                             const PartialSkeletalAnmBase* partial);
    void setMaterialAnmByKey(s32 index, AnimationAccessKey<MaterialAnmType> key, f32 frame);
    void setMaterialAnmFrame(s32 index, f32 frame);

    sead::Buffer<SkeletalAnmSlot>& getSkeletalAnmSlots() { return mSkeletalAnmSlots; }
    sead::Buffer<MaterialAnmSlot>& getMaterialAnmSlots() { return mMaterialAnmSlots; }

    void setAnimationDebugInfo(ModelAnimationDebugInfo* info) { mAnimationDebugInfo = info; }

    /// Rebinds the skeletal animations of the model units.
    void forceRebindSkeletalAnm();
    /// Rebinds the material animations of the model units.
    void forceRebindMaterialAnm();

private:
    u8 _00[0x10];                                     // 0x00
    sead::Buffer<void*> _10;                          // 0x10
    u8 _20[0x20];                                     // 0x20
    sead::Buffer<SkeletalAnmSlot> mSkeletalAnmSlots;  // 0x40
    sead::Buffer<MaterialAnmSlot> mMaterialAnmSlots;  // 0x50
    sead::Buffer<SkeletalAnm> mSkeletalAnms;          // 0x60
    sead::Buffer<void*> _70;                          // 0x70
    // mCallback is set by the actor that owns the model; it is notified while the animations of
    // the model are applied.
    u8 _80[0x10];                                  // 0x80
    IModelAnimationCallback* mCallback;            // 0x90
    u8 _98[0xc0 - 0x98];                           // 0x98
    ModelAnimationDebugInfo* mAnimationDebugInfo;  // 0xc0
};
KSYS_CHECK_SIZE_NX150(ModelAnimation, 0xc8);

}  // namespace gsys
