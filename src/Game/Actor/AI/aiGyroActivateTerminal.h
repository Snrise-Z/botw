#pragma once

#include "Game/Actor/System/actAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GyroActivateTerminal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GyroActivateTerminal, ksys::act::ai::Ai)
public:
    /// Binder for the "BootPStop" attention client of the terminal.
    class AttentionBinder : public uking::act::AttentionBinder {
    public:
        AttentionBinder() : uking::act::AttentionBinder(ksys::act::AttActionCode::BootPStop) {}
        ~AttentionBinder() override;
    };

    explicit GyroActivateTerminal(const InitArg& arg);
    ~GyroActivateTerminal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /* 0x38 */ AttentionBinder mAttentionBinder;
    /// Set while the player is operating the terminal; the terminal returns to "待機" once the
    /// player stops.
    /* 0x78 */ bool mIsPlayerOperating{};
};
KSYS_CHECK_SIZE_NX150(GyroActivateTerminal, 0x80);

}  // namespace uking::ai
