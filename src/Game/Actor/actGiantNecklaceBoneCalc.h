#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Computes the necklace part bone matrices from the giant's model.
///
/// The calculator is registered in the giant's list of necklace calculators, so the members at
/// 0x08..0x20 are the bookkeeping of the intrusive list node (previous, next and list owner). In
/// the original they belong to a base class that has not been decompiled yet.
class GiantNecklaceBoneCalc {
public:
    SEAD_RTTI_BASE(GiantNecklaceBoneCalc)
    GiantNecklaceBoneCalc() = default;
    virtual ~GiantNecklaceBoneCalc();

    /// Updates the transforms of the necklace part bones of @a actor's model.
    virtual void calc(ksys::act::Actor* actor);

    // 0x08
    GiantNecklaceBoneCalc* mPrev{};
    // 0x10
    GiantNecklaceBoneCalc* mNext{};
    // 0x18
    void* mList{};
    // 0x20
    gsys::BoneAccessKeyEx mBoneHandles[3][2];
};
KSYS_CHECK_SIZE_NX150(GiantNecklaceBoneCalc, 0x170);

/// Sets up the bone access handles of @a bone_calc for the three necklace parts of @a actor.
/// @a grab_node_idx0, @a grab_node_idx1 and @a grab_node_idx2 are the indexes of the grab nodes
/// that hold the weapons of the parts.
void initGiantNecklaceGrabSlotNodeHandles(GiantNecklaceBoneCalc* bone_calc, ksys::act::Actor* actor,
                                          s32 grab_node_idx0, s32 grab_node_idx1,
                                          s32 grab_node_idx2);

}  // namespace uking::act
