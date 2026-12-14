#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EventOffWaitRevivalAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EventOffWaitRevivalAction, ksys::act::ai::Action)
public:
    explicit EventOffWaitRevivalAction(const InitArg& arg);
    ~EventOffWaitRevivalAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    enum class Step : s8 {
        /// Clear the objects that are still waiting to be revived.
        DeleteMarkedActors = 0,
        /// Wait until those objects have actually been deleted.
        WaitForDelete = 1,
        /// Everything is settled; the placement flags may be reset.
        ResetPlacementFlags = 2,
    };

    enum class Flag : u8 {
        ResetRequested = 1 << 0,
        /// Set once the placement manager has been asked to reset its flags.
        ResetDone = 1 << 1,
    };

    static bool deleteMarkedActors();
    static bool hasMarkedActorsPendingDelete();
    static void resetAirOctaPlacementFlags();

    Step mStep = Step::DeleteMarkedActors;  // 0x1c
    sead::TypedBitFlag<Flag, u8> mFlags;    // 0x1d
    u16 mCounter = 0;                       // 0x1e
};

}  // namespace uking::action
