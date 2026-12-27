#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::act {
class AwarenessSource;
}

namespace uking::act {
class OctarockFormChangeUnit;
}

namespace uking::ai {

class OctarockWaterWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(OctarockWaterWait, ksys::act::ai::Ai)
public:
    explicit OctarockWaterWait(const InitArg& arg);
    ~OctarockWaterWait() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mNoRiseTime_s{};
    // static_param at offset 0x40
    const int* mRiseDelayTimeMin_s{};
    // static_param at offset 0x48
    const int* mRiseDelayTimeMax_s{};
    // static_param at offset 0x50
    const int* mFinishFloatDelayTimeMin_s{};
    // static_param at offset 0x58
    const int* mFinishFloatDelayTimeMax_s{};
    // static_param at offset 0x60
    const float* mMinHeightFromWater_s{};
    // aitree_variable at offset 0x68
    void* mOctarockFormChangeUnit_a{};

private:
    struct RandomDelay {
        void init(s32 min, s32 max);
        void reset();
        void update(bool count_down);

        f32 remaining = 0.0f;
        s32 min_frames = 0;
        s32 max_frames = 0;
    };

    act::OctarockFormChangeUnit* getFormChangeUnit() const;
    ksys::act::AwarenessSource* findSightTarget() const;
    bool findAwarenessSourcePos(sead::Vector3f* out) const;
    bool selectTargetPos(sead::Vector3f* out) const;
    void changeToRise();
    void changeToFall();
    void changeToFinishFloat();
    void changeToNoticePlayer(ksys::act::AwarenessSource* source);
    void changeToNoticeSoundChild(const sead::Vector3f& pos);
    void changeToFloatChild();
    void changeToWigReaction(const sead::Vector3f& pos);

    f32 mWaitTime = 0.0f;
    RandomDelay mRiseDelay;
    RandomDelay mFinishFloatDelay;
    f32 mBaseHeight = -1.0f;
};
KSYS_CHECK_SIZE_NX150(OctarockWaterWait, 0x90);

}  // namespace uking::ai
