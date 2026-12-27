#include "Game/Actor/AI/aiNPCRunaway.h"

#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"

namespace uking::ai {

NPCRunaway::NPCRunaway(const InitArg& arg) : ksys::act::ai::Ai(arg), mEnemies() {}

NPCRunaway::~NPCRunaway() = default;

bool NPCRunaway::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NPCRunaway::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void NPCRunaway::changeToStandby() {
    mStandbyTimer.reset(300.0f);
    act::setTalkAndLockOnEnabled(mActor, true);
    ksys::act::ai::InlineParamPack params;
    params.addBool(false, "TerrorOccurring", -1);
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("待機", &params);
}

bool NPCRunaway::findEnemyThreat(ksys::act::BaseProcLink* out) const {
    const auto* awareness = mActor->getAwareness();
    if (!awareness || !awareness->mSenseSensor)
        return false;
    const s32 count = awareness->mSenseSensor->getSourcePool().getNumSources();
    for (s32 i = 0; i < count; ++i) {
        auto* source = npc_threat::getSenseSource(*awareness, i);
        ksys::act::ActorLinkConstDataAccess accessor;
        if (source && ksys::act::acquireActor(&source->getTargetLink(), &accessor) &&
            act::Enemy::isEnemyTargetActorMaybe(accessor, mActor)) {
            if (out)
                *out = source->getTargetLink();
            return true;
        }
    }
    return false;
}

// NON_MATCHING: The true return value is prepared before the first store of the accumulated normal
// instead of between its two stores.
bool NPCRunaway::checkSteepSlopeBelow(sead::Vector3f* normal) const {
    auto start = mActor->getMtx().getTranslation();
    start.y += 1.0f;
    auto end = start;
    end.y -= 2.0f;
    ksys::phys::RayCastBodyQuery ray(nullptr, ksys::phys::GroundHit::NPC);
    ksys::phys::enableGroundLayersForRayCast(&ray);
    ray.setStartAndEnd(start, end);
    if (!ray.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    sead::Vector3f sum;
    ray.getHitNormal(&sum);
    for (s32 i = 0; i < 8; ++i) {
        const auto front = mActor->getMtx().getBase(2);
        sead::Matrix33f rotation;
        rotation.makeR({0.0f, i * (sead::Mathf::pi() / 4.0f), 0.0f});
        auto sample_start = start;
        sample_start += rotation * front;
        const auto sample_end = sample_start;
        // The original lowers the center endpoint, leaving each peripheral ray at zero length.
        end.y -= 2.0f;
        ksys::phys::RayCastBodyQuery sample(nullptr, ksys::phys::GroundHit::NPC);
        ksys::phys::enableGroundLayersForRayCast(&sample);
        sample.setStartAndEnd(sample_start, sample_end);
        if (sample.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
            sead::Vector3f hit;
            sample.getHitNormal(&hit);
            sum += hit;
        }
    }

    const f32 angle = sead::Mathf::atan2(sum.y, sead::Mathf::sqrt(sum.x * sum.x + sum.z * sum.z));
    f32 limit = 20.0f;
    if (const auto* global = ksys::act::GlobalParameter::instance()) {
        if (const auto* param = global->getGlobalParam())
            limit = param->mNPCDownVerticallyAngle.ref();
    }
    if (angle < sead::Mathf::deg2rad(90.0f - limit)) {
        normal->set(sum);
        return true;
    }
    return false;
}

void NPCRunaway::leave_() {
    ksys::act::ai::Ai::leave_();
}

void NPCRunaway::loadParams_() {
    getStaticParam(&mReleaseDistance_s, "ReleaseDistance");
    getStaticParam(&mCorneredDistance_s, "CorneredDistance");
    getStaticParam(&mStandRateTime_s, "StandRateTime");
    getStaticParam(&mStandingTime_s, "StandingTime");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
}

}  // namespace uking::ai
