#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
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
        return offsetof(LocationalLightRigNode, mListNode);
    }

    // The two class-specific virtuals are not decompiled yet; they are only declared so that the
    // emitted vtable has the same layout as the original (which has a virtual before as well as
    // after the destructor). The unknown object argument is a light type descriptor.
    virtual void update(f32 intensity, void* lightType, u32 mask);
    virtual ~LocationalLightRigNode();
    virtual void notify(const void* a, const void* b, const void* c, u32 flag);

private:
    void* _08;                 // 0x08
    void* _10;                 // 0x10
    sead::ListNode mListNode;  // 0x18
    void* _28;                 // 0x28
    void* _30;                 // 0x30
    bool _38;                  // 0x38
    LocationalLightRig* mRig;  // 0x40
    void* _48;                 // 0x48
    u16 _50;                   // 0x50
    u16 _52;                   // 0x52
    u16 _54;                   // 0x54
    u8 _56[0x1a];              // 0x56
    s32 _70;                   // 0x70
    LocationalLight* mLight;   // 0x78
    void* _80;                 // 0x80
};
KSYS_CHECK_SIZE_NX150(LocationalLightRigNode, 0x88);

}  // namespace ksys::gfx
