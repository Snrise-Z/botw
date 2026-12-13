#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/AI/behaviorSimpleAtvUnitOpenDlgRnd3.h"

namespace uking::behavior {

/// Opens the "last blow off" message of the Beast Ganon fight and suppresses it while the
/// player is out of range or behind the beast.
class BeastGanonLastBlowOffMes : public SimpleAtvUnitOpenDlgRnd3 {
    SEAD_RTTI_OVERRIDE(BeastGanonLastBlowOffMes, SimpleAtvUnitOpenDlgRnd3)
public:
    explicit BeastGanonLastBlowOffMes(const InitArg& arg);
    ~BeastGanonLastBlowOffMes() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    bool shouldSuppressDialog() override;

private:
    /* 0xb0 */ const s32* mDistXZ_s{};
    /* 0xb8 */ const f32* mSubsY_s{};
    /* 0xc0 */ const f32* mFrontAngle_s{};
    /* 0xc8 */ sead::SafeString mXZBaseNode;
    /* 0xd8 */ gsys::BoneAccessKeyEx mBoneHandle;
};
KSYS_CHECK_SIZE_NX150(BeastGanonLastBlowOffMes, 0x110);

}  // namespace uking::behavior
