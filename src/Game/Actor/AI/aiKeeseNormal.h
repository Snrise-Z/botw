#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KeeseNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(KeeseNormal, EnemyNormal)
public:
    explicit KeeseNormal(const InitArg& arg);
    ~KeeseNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool handleMessage_(const ksys::Message& message) override;
    void calc_() override;
    void changeToInitialState() override;
    void changeToWait() override;
    void changeToGiveUp() override;
    void getTerritoryCenterPos(sead::Vector3f* pos) override;
    void getNoticeResponse(NextState& out, s32 notice_type) override;
    void getNoticeResponseOnChildEnd(NextState& out, s32 notice_type) override;
    bool findTerrorSource(TargetInfo* target, NextState& next) override;

protected:
    void changeToCoordinateChild(const ksys::act::BaseProcLink& target);

    // static_param at offset 0x3d0
    const float* mRoamHeightFromGlowObj_s{};
    // map_unit_param at offset 0x3d8
    const bool* mIsCreateOnFace_m{};
};

}  // namespace uking::ai
