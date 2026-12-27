#pragma once

#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class ClothResource;
struct ClothSetParam;

/// Runtime Havok cloth instance created from a phys::ClothResource.
///
/// FIXME: incomplete. Only the members that are currently referenced have been identified.
class ClothSet : public sead::hostio::Node {
public:
    ClothResource* getClothResource() const { return mClothResource; }
    ClothSetParam* getParam() const { return mParam; }

    void enableCollidable(const sead::SafeString& name);
    void disableCollidable(const sead::SafeString& name);

private:
    /* 0x08 */ ClothResource* mClothResource{};
    /* 0x10 */ ClothSetParam* mParam{};
    /* 0x18 */ u8 _18[0x58];

public:
    /// Bit flags of the cloth instance. Bit 15 is set and cleared by a setter that takes a bool,
    /// bit 16 is set by the sand seal AIs and bit 17 is set when the monster shop NPC hides
    /// itself.
    /* 0x70 */ u32 mFlags;

private:
    /* 0x74 */ u8 _74[0x14];
};
KSYS_CHECK_SIZE_NX150(ClothSet, 0x88);

}  // namespace ksys::phys
