#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Binds a copy of another actor's bones.
class BoneCopyActorBind : public ActorBind {
public:
    BoneCopyActorBind();
    virtual ~BoneCopyActorBind();

    struct Entry {
        /* 0x00 */ gsys::BoneAccessKeyEx mKeyA;
        /* 0x38 */ gsys::BoneAccessKeyEx mKeyB;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x70);

private:
    /* 0x28 */ s32 mCount = 0;
    /* 0x30 */ Entry* mEntries = nullptr;
    /* 0x38 */ s32 _38 = 0;
    /* 0x3c */ u32 mIsAllocated = 0;
    /* 0x40 */ bool _40 = false;
};
KSYS_CHECK_SIZE_NX150(BoneCopyActorBind, 0x48);

}  // namespace ksys::act
