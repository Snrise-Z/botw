#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::act {
class AwarenessSource;
}

namespace uking::ai {

class HorseRiddenByNPCBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseRiddenByNPCBase, ksys::act::ai::Ai)
public:
    explicit HorseRiddenByNPCBase(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Changes the current child based on the state of an actor detected by awareness.
    virtual void updateStateForDetectedActor(u32 state, const sead::Vector3f& pos,
                                             ksys::act::BaseProcLink* link);
    /// Returns whether an awareness source should be skipped.
    virtual bool shouldIgnoreAwarenessSource(ksys::act::AwarenessSource* source,
                                             s32 sensorIndex) const;

    // static_param at offset 0x38
    const bool* mIsEscapeFromSameActorType_s{};
    // 0x40: whether the actor's awareness was already enabled before enter_
    bool mWasAwarenessEnabled = false;
};
KSYS_CHECK_SIZE_NX150(HorseRiddenByNPCBase, 0x48);

}  // namespace uking::ai
