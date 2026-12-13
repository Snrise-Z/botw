#pragma once

#include "Game/Actor/Damage/actAllNoDamageDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class StoneOctarockWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(StoneOctarockWait, ksys::act::ai::Ai)
public:
    explicit StoneOctarockWait(const InitArg& arg);
    ~StoneOctarockWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool isChangeable() const override;
    void loadParams_() override;

protected:
    /// Adds the no-damage callback to the actor's damage manager if it is not already installed.
    void addNoDamageCallback();
    /// Removes the no-damage callback from the actor's damage manager.
    void removeNoDamageCallback();

    /// @returns whether the actor is aware of a target whose terror level reaches
    /// NoticeTerrorLevel.
    bool isTerrorOverNoticeLevel() const;

    // static_param at offset 0x38
    const int* mGuardEndTime_s{};
    // static_param at offset 0x40
    const int* mNoticeTerrorLevel_s{};
    // 0x48
    uking::act::AllNoDamageDamageCallback mDamageCallback;
    // 0x70
    f32 mGuardEndTimer{};
    // 0x74
    s32 mGuardEndTimerMin{};
    // 0x78
    s32 mGuardEndTimerMax{};
};
KSYS_CHECK_SIZE_NX150(StoneOctarockWait, 0x80);

}  // namespace uking::ai
