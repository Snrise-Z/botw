#pragma once

#include "Game/Actor/AI/aiRemainsRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

/// Root AI of Windblight Ganon. While the battle has not started the remains stay on their
/// BGCamera rail; once it has, the root switches between the normal child and the challenge
/// child ("遺物チャレンジ中").
class RemainsWindRoot : public RemainsRoot {
    SEAD_RTTI_OVERRIDE(RemainsWindRoot, RemainsRoot)
public:
    explicit RemainsWindRoot(const InitArg& arg);
    ~RemainsWindRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    bool reenter_(ksys::act::ai::ActionBase* other, bool x) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    void setupRailMove() override;
    void updateChildAction(bool onEnter) override;
    void changeToNormalAction() override;
    virtual void changeToChallenge();

protected:
    // 0x50: only constructed and destroyed together with the AI; no other code in the binary
    // reads or writes it, so its purpose is unknown.
    ksys::act::BaseProcLink _50{};
    // 0x60: zero-initialised by the constructor; no other code in the binary reads or writes it,
    // so its layout is unknown. Kept only to preserve the original layout.
    u8 _60[0x10]{};
    // 0x70: whether the challenge child was selected. Kept up to date by changeToChallenge()
    // and changeToNormalAction() so that updateChildAction() only changes the child when the
    // battle state actually changed.
    bool mIsChallengeChild{};
};

KSYS_CHECK_SIZE_NX150(RemainsWindRoot, 0x78);

}  // namespace uking::ai
