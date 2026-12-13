#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

class LocationalLight;
class LocationalLightRig;

/// A light that is attached to a LocationalLightRig.
class LocationalLightRigNode {
public:
    LocationalLightRigNode();

    /// Offset of the node in the rig's node list.
    static constexpr size_t getListNodeOffset() {
        return offsetof(LocationalLightRigNode, mRigListNode);
    }

    // The two class-specific virtuals are not decompiled yet; they are only declared so that the
    // emitted vtable has the same layout as the original (which has a virtual before as well as
    // after the destructor). The unknown object argument is a light type descriptor.
    virtual void update(f32 intensity, void* lightType, u32 mask);
    virtual ~LocationalLightRigNode();
    virtual void notify(const void* a, const void* b, const void* c, u32 flag);

private:
    sead::ListNode mListNode;        // 0x08 (list not yet identified)
    sead::ListNode mRigListNode;     // 0x18
    sead::ListNode mUpdateListNode;  // 0x28

    bool mEnabled;             // 0x38
    LocationalLightRig* mRig;  // 0x40
    void* mNodeData;           // 0x48 (never read by decompiled code)
    s16 mNodeIndex;            // 0x50
    s16 mEndNodeIndex;         // 0x52
    u16 mFlags;                // 0x54
    sead::Vector3f mStartPos;  // 0x58
    sead::Vector3f mEndPos;    // 0x64
    s32 mLightType;            // 0x70
    LocationalLight* mLight;   // 0x78
    f32 mFlickerPhase;         // 0x80
    f32 mFlickerAmount;        // 0x84
};
KSYS_CHECK_SIZE_NX150(LocationalLightRigNode, 0x88);

}  // namespace ksys::gfx
