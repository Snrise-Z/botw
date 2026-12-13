#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// One bone binding slot used by a MultiBoneActorBind.
class MultiBoneActorBindEntry {
public:
    MultiBoneActorBindEntry();

    /* 0x00 */ BaseProcLink mLink;
    /* 0x10 */ gsys::BoneAccessKeyEx mBoneAccessKey;
    /* 0x48 */ gsys::BoneAccessKeyEx mOffsetBoneAccessKey;
    /* 0x80 */ sead::Matrix34f mMtx;
    /* 0xb0 */ bool mField_b0;
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBindEntry, 0xb8);

/// Binds an actor to several bones.
class MultiBoneActorBind : public ActorBind {
    SEAD_RTTI_OVERRIDE(MultiBoneActorBind, ActorBind)

public:
    MultiBoneActorBind(s32 count, MultiBoneActorBindEntry* entries);
    ~MultiBoneActorBind() override;

private:
    /* 0x28 */ s32 mCount;
    /* 0x30 */ MultiBoneActorBindEntry* mEntries;
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBind, 0x38);

}  // namespace ksys::act
