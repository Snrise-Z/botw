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
    struct MessageData {
        sead::Vector3f vec;
    };

    /// Data shared between the actor and its AI tree nodes.
    struct AirOctaData {
        AirOctaData& operator=(const AirOctaData& other);

        /* 0x00 */ u32 _00{};
        /* 0x04 */ u32 _04{};
        /* 0x08 */ u32 _08{};
        /* 0x0C */ sead::Vector3f vec_0C{sead::Vector3f::zero};
        /* 0x18 */ u32 _18{};
        /* 0x1C */ u32 _1c{};
        /* 0x20 */ u32 _20{};
        /* 0x24 */ sead::Vector3f vec_24{sead::Vector3f::zero};
        /* 0x30 */ sead::FixedObjArray<MessageData, 4> obj_arr;
        /* 0xB0 */ u8 _b0{};
        /* 0xB1 */ u8 _b1{};
        /* 0xB2 */ u8 _b2{};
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
    /* 0xE0 */ sead::Vector3f vec_E0{sead::Vector3f::zero};
    /* 0xEC */ sead::Vector3f vec_EC{sead::Vector3f::zero};
    /* 0xF8 */ sead::Vector3f vec_F8{sead::Vector3f::zero};
    /*0x104 */ sead::Vector3f vec_104{sead::Vector3f::zero};
    /*0x110 */ float unk_110;
    /*0x114 */ float unk_114;
    /*0x118 */ float unk_118;
    /*0x11c */ float unk_11c;
    /*0x120 */ u32 mFlags;
};
KSYS_CHECK_SIZE_NX150(AirOctaDataMgr, 0x128);

}  // namespace uking
