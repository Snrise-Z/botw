#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiSimpleEscapeFromTarget.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinBossEscapeFromTarget : public SimpleEscapeFromTarget {
    SEAD_RTTI_OVERRIDE(AssassinBossEscapeFromTarget, SimpleEscapeFromTarget)
public:
    explicit AssassinBossEscapeFromTarget(const InitArg& arg);
    ~AssassinBossEscapeFromTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    bool onEscapeDestNotFound() override;
    void finishWithResult(bool finished) override;
    void calcEscapeDir(sead::Vector3f* dir) override;
    void updateEscapeTargetPos() override;
    void rotateEscapeDir(sead::Vector3f* dir, s32 step) override;
    bool isEscapeDirReachable(const sead::Vector3f& dir) override;

    /// Resolves the position of the anchor named by AnchorName, or the actor's home position if
    /// there is no such anchor.
    void resolveAnchorPos();

    // static_param at offset 0x68
    const float* mCheckDist_s{};
    // static_param at offset 0x70
    sead::SafeString mAnchorName_s{};
    // 0x80
    sead::Vector3f mAnchorPos{};
};

KSYS_CHECK_SIZE_NX150(AssassinBossEscapeFromTarget, 0x90);

}  // namespace uking::ai
