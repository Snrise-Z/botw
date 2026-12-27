#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class EyeBlink : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(EyeBlink, ksys::act::ai::Behavior)
public:
    explicit EyeBlink(const InitArg& arg);
    ~EyeBlink() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const s32* mTimerMin{};
    /* 0x30 */ const s32* mTimerMax{};
    /* 0x38 */ const s32* mBlinkCount{};
    /* 0x40 */ sead::SafeString mLeftEyeLidName;
    /* 0x50 */ sead::SafeString mRightEyeLidName;
    /* 0x60 */ const sead::Vector3f* mCloseOffset{};
    /* 0x68 */ f32 mTimer = 0.0f;
};
KSYS_CHECK_SIZE_NX150(EyeBlink, 0x70);

}  // namespace uking::behavior
