#pragma once

#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::phys {
class ClothResource;
}

namespace uking {

/// Applies actor-specific "cloth stiffness" values to Havok cloths and scales them with the
/// frame delta. Embedded in uking::act::DamageInfoMgr at offset 0xE98.
class ClothStiffnessMgr {
public:
    /// Registers `actor`'s cloth and returns whether a free slot could be found.
    bool addActorCloth(ksys::act::Actor* actor, f32 stiffness30, f32 stiffness20);
    /// Releases the slot that was taken by addActorCloth for `actor`.
    void removeActorCloth(ksys::act::Actor* actor);
    /// Clears every slot without unloading the cloth resources.
    void clearSlots();
    /// Re-applies the stiffness values of every registered cloth for the current frame delta.
    void updateStiffnessForDeltaTime();

private:
    struct Slot {
        /* 0x00 */ sead::FixedSafeString<128> mClothName;
        /* 0x98 */ f32 mStiffness30;
        /* 0x9c */ f32 mStiffness20;
        /* 0xa0 */ s32 mRefCount;
        /* 0xa8 */ ksys::phys::ClothResource* mClothResource;
        /* 0xb0 */ ksys::res::Handle mHandle;
    };
    KSYS_CHECK_SIZE_NX150(Slot, 0x100);

    Slot* findSlotByClothName(const sead::SafeString& cloth_name);

    /* 0x000 */ Slot mSlots[3];
    /* 0x300 */ f32 mLastDeltaFrame{};
    /* 0x308 */ sead::CriticalSection mCS;
};

}  // namespace uking
