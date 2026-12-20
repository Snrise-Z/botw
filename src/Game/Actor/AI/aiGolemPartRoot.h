#pragma once

#include "Game/Actor/AI/aiReuseBulletPartsRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

#include <math/seadVector.h>

namespace uking::ai {

class GolemPartRoot : public ReuseBulletPartsRoot {
    SEAD_RTTI_OVERRIDE(GolemPartRoot, ReuseBulletPartsRoot)
public:
    explicit GolemPartRoot(const InitArg& arg);
    ~GolemPartRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Reports whether the part is touching the ground; when it is, the linked actor is warped to
    /// the contact position if the part's element is active.
    bool checkGroundContact() override;

protected:
    void calc_() override;

    /// Warps the linked actor, if it is asleep, to @a pos.
    void warpSleepingLinkedActorToPos(const sead::Vector3f& pos);

    // static_param at offset 0x90
    const float* mChemFieldScale_s{};
    // static_param at offset 0x98
    sead::SafeString mNormalAS_s{};
    // static_param at offset 0xa8
    sead::SafeString mActiveAS_s{};
    // aitree_variable at offset 0xb8
    bool* mGolemPartInitialIceMagic_a{};
    // aitree_variable at offset 0xc0
    bool* mGolemPartInitialBurn_a{};

    /// The chemical actor created in init_ that this part drives.
    /* 0xc8 */ ksys::act::BaseProcLink mLinkedActor;
};
KSYS_CHECK_SIZE_NX150(GolemPartRoot, 0xd8);

}  // namespace uking::ai
