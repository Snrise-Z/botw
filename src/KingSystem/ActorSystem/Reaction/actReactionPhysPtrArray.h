#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::reaction {

/// Base class of ReactionPhysPtrArray; it only provides sead RTTI and a virtual destructor.
class ReactionPhysPtrArrayBase {
    SEAD_RTTI_BASE(ReactionPhysPtrArrayBase)
public:
    virtual ~ReactionPhysPtrArrayBase() = default;
};

/// Array of physics pointers that is registered with the physics manager.
class ReactionPhysPtrArray : public ReactionPhysPtrArrayBase {
    SEAD_RTTI_OVERRIDE(ReactionPhysPtrArray, ReactionPhysPtrArrayBase)
public:
    ReactionPhysPtrArray();
    ~ReactionPhysPtrArray() override;

    /// Unregisters the array, frees its buffer and deletes the instance.
    static void destroy(ReactionPhysPtrArray* instance);

private:
    /* 0x08 */ s32 mCapacity = 0;
    /* 0x10 */ void** mBuffer = nullptr;
    /* 0x18 */ s32 mCount = 0;
    /* 0x20 */ sead::ListNode mListNode;
};
KSYS_CHECK_SIZE_NX150(ReactionPhysPtrArray, 0x30);

}  // namespace ksys::reaction
