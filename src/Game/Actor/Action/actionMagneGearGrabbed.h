#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class MagneGearGrabbed : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(MagneGearGrabbed, ksys::act::ai::Action)
public:
    explicit MagneGearGrabbed(const InitArg& arg);
    ~MagneGearGrabbed() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;

protected:
    void calc_() override;

private:
    void restoreDynamicMotion();
    void findNearestMagneGearAcceptor();

    enum class State {
        Free,
        Aligning,
    };

    State mState = State::Free;
    const float* mConnectDistance_s{};
    ksys::Timer mConnectDelay;
    bool mHasAcceptor = false;
    sead::Matrix34f mAcceptorMtx;
};
KSYS_CHECK_SIZE_NX150(MagneGearGrabbed, 0x68);

}  // namespace uking::action
