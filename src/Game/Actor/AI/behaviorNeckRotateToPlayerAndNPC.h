#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class AwarenessInstance;
class AwarenessSourcePool;
}  // namespace ksys::act

namespace uking::behavior {

class NeckRotateToPlayerAndNPC : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(NeckRotateToPlayerAndNPC, ksys::act::ai::Behavior)
public:
    explicit NeckRotateToPlayerAndNPC(const InitArg& arg);
    ~NeckRotateToPlayerAndNPC() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /// Searches the actor's awareness sources for a player or NPC inside the view cone and
    /// stores it in mLink. Resets mLink if no suitable actor was found.
    void findPlayerOrNpcInViewCone();

    /// Returns the source pool that should be searched. Sight sources are used when the
    /// IsUseAwnSight parameter is set and the actor has a sight sensor.
    ksys::act::AwarenessSourcePool* getSourcePool(ksys::act::AwarenessInstance* awareness) const;

    /* 0x28 */ const s32* mUpdateInterval_s{};
    /* 0x30 */ const f32* mLimitDistance_s{};
    /* 0x38 */ const f32* mLimitAngle_s{};
    /* 0x40 */ const bool* mIsUseAwnSight_s{};
    /* 0x48 */ ksys::act::BaseProcLink mLink;
    /* 0x58 */ ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(NeckRotateToPlayerAndNPC, 0x68);

}  // namespace uking::behavior
