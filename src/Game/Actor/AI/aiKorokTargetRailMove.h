#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/AI/aiKorokRailMove.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::ai {

class KorokTargetRailMove : public KorokRailMove {
    SEAD_RTTI_OVERRIDE(KorokTargetRailMove, KorokRailMove)
public:
    explicit KorokTargetRailMove(const InitArg& arg);
    ~KorokTargetRailMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    enum class State { Appearing, Visible, Hidden };

    void calc_() override;
    void calcFacePlayerAndRailMove();
    void updateAppearVanish();
    void hideTarget(bool stop);
    void enableTargetContacts();

    const float* mRotSpd_s{};
    const int* mKorokTargetAppearFrame_m{};
    const int* mKorokTargetVanishFrame_m{};
    const bool* mIsNoAppearEffect_m{};
    bool mIsHit = false;
    State mState = State::Hidden;
    eft::Effect mEffect{};
    bool mHasRail = false;
    ksys::VFRValue mRotSpd;
    sead::Matrix33f mRotationMtx;
    bool mHasAppeared = false;
    s32 mStateFrame = 0;
    bool mIsActive = true;
    f32 mStopFrame = -1.0f;
};
KSYS_CHECK_SIZE_NX150(KorokTargetRailMove, 0x150);

}  // namespace uking::ai
