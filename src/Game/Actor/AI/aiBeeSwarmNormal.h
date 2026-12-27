#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "Game/Actor/AI/aiMessageReceiverNestSwarmMaybe.h"

namespace uking::act {
class Swarm;
}

namespace uking::ai {

/// True for the player and actors with the BeeTarget tag.
bool isBeeTarget(ksys::act::BaseProcLink* link);

class BeeSwarmNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(BeeSwarmNormal, EnemyNormal)
public:
    explicit BeeSwarmNormal(const InitArg& arg);
    ~BeeSwarmNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

    void changeToWait() override;
    void changeToGiveUp() override;
    ksys::act::AwarenessSource*
    findAwarenessEntryInTerritory(ksys::act::AwarenessInstance* awareness,
                                  ksys::act::AwarenessFilter* filter) override;
    void getTerritoryCenterPos(sead::Vector3f* pos) override;
    void getNoticeResponse(NextState& out, s32 notice_type) override;
    void getNoticeResponseOnChildEnd(NextState& out, s32 notice_type) override;
    s32 getNoticeType(s32 index) override;
    s32 getNumNoticeTypes() override;
    bool shouldIgnoreNoticeMessagesMaybe() override;

private:
    inline void changeToDeath();

    /* 0x3d0 */ act::Swarm* mSwarm{};
    /* 0x3d8 */ MessageReceiverNestSwarmMaybe mNestMessage;
    /* 0x450 */ sead::Vector3f mTerritoryCenterPos;
};
KSYS_CHECK_SIZE_NX150(BeeSwarmNormal, 0x460);

}  // namespace uking::ai
