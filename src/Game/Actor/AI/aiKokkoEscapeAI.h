#pragma once

#include "Game/Actor/AI/aiAnimalEscapeAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KokkoEscapeAI : public AnimalEscapeAI {
    SEAD_RTTI_OVERRIDE(KokkoEscapeAI, AnimalEscapeAI)
public:
    explicit KokkoEscapeAI(const InitArg& arg);
    ~KokkoEscapeAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void addEscapeChildParams(ksys::act::ai::InlineParamPack* params) override;

    /// Whether the escape child should be told that the Kokko jumps.
    bool mIsJump{true};  // 0x151
};
KSYS_CHECK_SIZE_NX150(KokkoEscapeAI, 0x158);

}  // namespace uking::ai
