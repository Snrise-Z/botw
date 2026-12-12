#pragma once

#include <container/seadBuffer.h>
#include "Game/Actor/Horse/actHorseBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

/// Spawns a group of wild horses around the player and despawns them once the player
/// moves away.
class WildHorseCreate : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WildHorseCreate, ksys::act::ai::Action)
public:
    explicit WildHorseCreate(const InitArg& arg);
    ~WildHorseCreate() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    enum class State {
        WaitForPlayer = 0,
        WaitForProcs = 1,
        WaitForPlayerToLeave = 2,
        WaitForDespawn = 3,
        Failed = 4,
    };

    /// Spawns one horse per proc handle. Returns true if there was at least one horse name.
    bool requestCreateHorses();
    /// Finishes initialising the horses that were spawned.
    bool initCreatedHorse();

    // static_param at offset 0x20
    const int* mMinCreateNum_s{};
    // static_param at offset 0x28
    const int* mMaxCreateNum_s{};
    // map_unit_param at offset 0x30
    const int* mWildHorseCreateNum_m{};

    // 0x38: links to the horses that were created.
    sead::Buffer<ksys::act::BaseProcLink> mProcLinks;
    // 0x48: handles used to create the horses.
    sead::Buffer<ksys::act::BaseProcHandle> mProcHandles;
    // 0x58: squared traverse distance of the horse; the horses are created when the player
    // is closer than this.
    f32 mDistanceSq = 40000.0f;
    // 0x5c
    State mState = State::Failed;
};
KSYS_CHECK_SIZE_NX150(WildHorseCreate, 0x60);

}  // namespace uking::action
