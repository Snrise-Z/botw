#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class LOSFurthestHitPointFinder : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LOSFurthestHitPointFinder, ksys::act::ai::Ai)
public:
    explicit LOSFurthestHitPointFinder(const InitArg& arg);
    ~LOSFurthestHitPointFinder() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Searches for the furthest point the actor can see and writes it to @a out. Marks the
    /// action as failed when the actor is not on the nav mesh and no position could be found.
    void calcFurthestHitPoint(sead::Vector3f* out);

    /// Returns whether mTargetPos is unusable: it is NaN or it lies on the actor's own position.
    bool isTargetPosInvalid() const {
        if (mTargetPos.isNan())
            return true;
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        return sead::Mathf::equalsEpsilon(mTargetPos.x, actor_pos.x, cTargetPosTolerance) &&
               sead::Mathf::equalsEpsilon(mTargetPos.z, actor_pos.z, cTargetPosTolerance);
    }

    /// Hands mTargetPos to the child @a name as its "TargetPos" parameter.
    void changeChildWithTargetPos(const char* name) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(mTargetPos, "TargetPos", -1);
        changeChild(name, &pack);
    }

    /// Maximum distance between the actor and the found position for the two to be considered
    /// equal; positions closer than this are treated as "no point found".
    static constexpr f32 cTargetPosTolerance = 0.01f;

    /// The position handed to the child actions through the "TargetPos" parameter.
    sead::Vector3f mTargetPos;  // 0x38
    // static_param at offset 0x48
    const int* mMaxNumCheck_s{};
    // static_param at offset 0x50
    const float* mCheckDistance_s{};
    // static_param at offset 0x58
    const bool* mOnlyCheckBehind_s{};
    // static_param at offset 0x60
    const bool* mUseActionB_s{};
    /// The number of times the search for the target position was retried.
    u8 mRetryCount{};  // 0x68
    /// Whether a valid target position was found and handed to the "行動A" child.
    bool mIsTargetPosFound{};  // 0x69
};
KSYS_CHECK_SIZE_NX150(LOSFurthestHitPointFinder, 0x70);

}  // namespace uking::ai
