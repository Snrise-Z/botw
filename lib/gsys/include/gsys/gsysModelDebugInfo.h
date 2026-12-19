#pragma once

#include <basis/seadTypes.h>

#include <nn/g3d/g3d_SkeletalAnimObj.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelAccessKey.h"
#include "gsys/gsysModelAnimationDebugInfo.h"

namespace sead {
class Heap;
}

namespace gsys {

class Model;

/// The debug state of a model that the resource editor uses to edit a single model unit.
class ModelDebugInfo {
    friend class ModelMgr;

public:
    ~ModelDebugInfo();

    /// Sets up the debug animation objects of the model.
    void initializeAnimation(const nn::g3d::SkeletalAnimObj::Builder& builder, sead::Heap* heap);

    /// Selects the first model unit that the editor can edit.
    void resetEditModelIndex();

private:
    Model* mModel;        // 0x00
    u8 _08[0x14 - 0x08];  // 0x08
    s32 mEditModelIndex;  // 0x14
    u8 _18[0x38 - 0x18];  // 0x18
    /// Hash of the model's object-renderer name node.
    u16 mORNameHash;                              // 0x38
    u8 _3a[0x98 - 0x3a];                          // 0x3a
    BoneAccessKeyEx mBoneAccessKey;               // 0x98
    ModelAnimationDebugInfo mAnimationDebugInfo;  // 0xd0
};
KSYS_CHECK_SIZE_NX150(ModelDebugInfo, 0x220);

}  // namespace gsys
