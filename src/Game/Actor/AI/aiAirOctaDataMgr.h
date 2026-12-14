#pragma once

#include <container/seadObjArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

class AirOctaDataMgr : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(AirOctaDataMgr, AITreeVariableBase)
public:
    /// A point where an octa touched the board, in board-local coordinates.
    struct ContactPoint {
        sead::Vector3f pos;
    };

    /// Data shared between the actor and its AI tree nodes.
    struct AirOctaData {
        AirOctaData& operator=(const AirOctaData& other);

        /* 0x00 */ s32 mOctaCount{};       // attached octas remaining
        /* 0x04 */ s32 mTotalOctaCount{};  // octas the board started with
        /* 0x08 */ float mMaxOctaY{};      // highest attached octa
        /* 0x0C */ sead::Vector3f mContactImpulse{sead::Vector3f::zero};
        /* 0x18 */ float mHungActorY{};
        /* 0x1C */ float mHungActorYDelta{};
        /* 0x20 */ float mHungActorYOffset{};
        /* 0x24 */ sead::Vector3f mBoardVelocity{sead::Vector3f::zero};
        /* 0x30 */ sead::FixedObjArray<ContactPoint, 4> mContactPoints;
        /* 0xB0 */ bool mHasHungActor{};
        /* 0xB1 */ bool mIsInWater{};
        /* 0xB2 */ bool mIsUnderwater{};
    };

    ~AirOctaDataMgr() override;

    ksys::act::BaseProcLink& getProc() { return mBaseProcLink; }

    /// Finds the "Manager" and "Board" links of `actor` and records its position relative to the
    /// board. Does nothing if the links have already been initialized.
    void initFromLinks(ksys::act::Actor* actor);
    void setDataFromMessage(const AirOctaData& data);
    void changeOctasYheightMaybe();
    AirOctaData* getAirOctaDataIfEnabled();
    void setPosXZ(float x, float z);

    /* 0x08 */ ksys::act::BaseProcLink mBaseProcLink;
    /* 0x18 */ ksys::act::BaseProcLink mBaseProcLink2;
    /* 0x28 */ AirOctaData mData;
    /* 0xE0 */ sead::Vector3f mBoardLocalPos{sead::Vector3f::zero};
    /* 0xEC */ sead::Vector3f mBasePos{sead::Vector3f::zero};
    /* 0xF8 */ sead::Vector3f mGoalPos{sead::Vector3f::zero};
    /*0x104 */ u8 _104[0xc];  // never referenced by decompiled code
    /*0x110 */ float mBoardYOffset{};
    /*0x114 */ float mFlyUpOffset{};
    /*0x118 */ float mHeightOffset{};
    /*0x11c */ float mContactHeightOffset{};
    /*0x120 */ u32 mFlags{};
};
KSYS_CHECK_SIZE_NX150(AirOctaDataMgr, 0x128);

}  // namespace uking
