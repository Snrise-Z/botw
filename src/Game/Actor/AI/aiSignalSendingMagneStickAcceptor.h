#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::ai {

class SignalSendingMagneStickAcceptor : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SignalSendingMagneStickAcceptor, ksys::act::ai::Ai)
public:
    explicit SignalSendingMagneStickAcceptor(const InitArg& arg);
    ~SignalSendingMagneStickAcceptor() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Finds the nearest linked actor within #mMagneStickMaxSearchDistance_m and stores it in
    /// @a out. @a out is left empty when no actor is in range.
    void findNearestActorInRange(ksys::act::ActorLinkConstDataAccess* out);

    // map_unit_param at offset 0x38
    const float* mMagneStickMaxSearchDistance_m{};
};

}  // namespace uking::ai
