#pragma once

#include <container/seadBuffer.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// A path through one model unit's skeleton, ordered from the root end to the tip.
class BoneChain {
public:
    struct InitArg {
        gsys::Model* model;
        const char* tip_name;
        bool include_root;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x18);

    static BoneChain* create(sead::Heap* heap, const InitArg& arg);
    ~BoneChain();

    /// Reads the local transforms from the model and accumulates them without the bone scales.
    void updateFromModel();
    /// Rebuilds the chain after local edits. The pose must first be read with updateFromModel().
    void updateAccumulatedMatrices(s32 start_index);
    void setLocalMatrix(s32 index, const sead::Matrix34f& local, bool update_accumulated,
                        bool update_children);

    const sead::SafeString& getBoneName(s32 index) const { return mBones[index].name; }

    const sead::Matrix34f& getAccumulatedMatrix(s32 index) const {
        return index < 0 ? sead::Matrix34f::ident : mBones[index].accumulated;
    }

private:
    BoneChain() = default;
    bool init(sead::Heap* heap, const InitArg& arg);

    struct Bone {
        /* 0x00 */ s32 index;
        /* 0x08 */ sead::SafeString name;
        /* 0x18 */ gsys::BoneAccessKeyEx key;
        /* 0x50 */ sead::Matrix34f local;
        /* 0x80 */ sead::Matrix34f accumulated;
    };
    KSYS_CHECK_SIZE_NX150(Bone, 0xb0);

    /* 0x00 */ gsys::Model* mModel = nullptr;
    /* 0x08 */ sead::Buffer<Bone> mBones;
};
KSYS_CHECK_SIZE_NX150(BoneChain, 0x18);

}  // namespace ksys::phys
