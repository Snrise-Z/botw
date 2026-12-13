#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::act {
class PriestBossMetaAIUnit;
}

namespace uking::action {

class PriestBossClonesSpawnForDemo : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(PriestBossClonesSpawnForDemo, ksys::act::ai::Action)
public:
    explicit PriestBossClonesSpawnForDemo(const InitArg& arg);
    ~PriestBossClonesSpawnForDemo() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    virtual bool canFinish();

    uking::act::PriestBossMetaAIUnit* getPriestBossMetaAIUnit();
    bool isMoveFinished();
    void setDelayFrame(int frame);

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mDurationFrame_d{};
    // dynamic_param at offset 0x28
    int* mDecelerationFrame_d{};
    // dynamic_param at offset 0x30
    sead::SafeString mASName_d{};
    // dynamic_param at offset 0x40
    sead::Vector3f* mOffset_d{};
    // aitree_variable at offset 0x48
    void* mPriestBossMetaAIUnit_a{};

    // The remaining members are not used by the clone spawn actions yet; they are only modelled
    // here so that the derived class's members land at the offsets the original code expects.
    // 0x50
    s32 _50{-1};
    // 0x54
    s32 _54{};
    // 0x58
    f32 _58{};
    // 0x5c: number of frames elapsed since the action started moving.
    f32 mElapsedFrames{};
    // 0x60
    sead::Vector3f _60 = sead::Vector3f::zero;
    // 0x6c
    f32 _6c{};
    // 0x70
    void* _70{};
    // 0x78
    s32 _78{1};
    // 0x7c
    s32 _7c{};
    // 0x80
    u16 _80{0x100};
    // 0x82
    u8 _82{1};
    // 0x83
    u8 _83{};
    // 0x84
    u8 _84{};
};
KSYS_CHECK_SIZE_NX150(PriestBossClonesSpawnForDemo, 0x88);

}  // namespace uking::action
