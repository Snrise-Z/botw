#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class NPCTurnToObject : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCTurnToObject, ksys::act::ai::Action)
public:
    explicit NPCTurnToObject(const InitArg& arg);
    ~NPCTurnToObject() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual const char* getASName();

    // dynamic_param at offset 0x20
    int* mObjectId_d{};
    // dynamic_param at offset 0x28
    float* mTurnDirection_d{};
    // dynamic_param at offset 0x30
    sead::SafeString mActorName_d{};

    enum class Target : s32 {
        Schedule,
        Player,
        LookAtPlayer,
        Direction,
        LinkedActor,
        NoTurn,
        PlayerWithAngleOffset,
    };
    /* 0x40 */ Target mTarget = Target::Schedule;

private:
    /* 0x44 */ sead::Vector3f mTargetDir;
    /* 0x50 */ ksys::act::BaseProcLink mTargetLink;
    /* 0x60 */ bool mUsingMapPosition = false;
    /* 0x61 */ bool mLookAtUpdated = false;
};
KSYS_CHECK_SIZE_NX150(NPCTurnToObject, 0x68);

}  // namespace uking::action
