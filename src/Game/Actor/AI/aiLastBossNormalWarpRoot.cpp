#include "Game/Actor/AI/aiLastBossNormalWarpRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

LastBossNormalWarpRoot::LastBossNormalWarpRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LastBossNormalWarpRoot::~LastBossNormalWarpRoot() {
    // The explicit member destruction makes this destructor user-provided, which forces the
    // compiler to emit the vtable pointer update that the original destructor performs; the
    // member destruction itself is elided because sead::SafeString is trivial.
    mSleepPartsActorName_s.~SafeStringBase();
}

bool LastBossNormalWarpRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LastBossNormalWarpRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToPreWarpAction();

    if (auto* boss = sead::DynamicCast<uking::act::SiteBoss>(mActor))
        boss->disableElectricShockDamage();
}

void LastBossNormalWarpRoot::leave_() {
    if (*mIsReturnHome_d && !*mIsKeepDisableDraw_s) {
        uking::act::setWarpEffectValueWithLinkedEnemies(mActor, 0.0f, *mIsPartsWarpEffectSync_d);
        uking::act::setSiteBossPartsActivation(mActor, false, *mIsPartsWarpEffectSync_d);
        restoreAfterWarp();
        return;
    }

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        for (auto& entry : *enemy->getPartsActorList()) {
            auto& link = entry->mLink;
            if (!link.hasProc())
                continue;

            // The parts actor is only acquired and released again; the accessor is not used.
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&link, &accessor);
        }
    }

    if (auto* boss = sead::DynamicCast<uking::act::SiteBoss>(mActor)) {
        boss->mWeakPointHitCount = 0;
        boss->enableElectricShockDamage();
    }
}

void LastBossNormalWarpRoot::loadParams_() {
    getStaticParam(&mIsKeepDisableDraw_s, "IsKeepDisableDraw");
    getStaticParam(&mSleepPartsActorName_s, "SleepPartsActorName");
    getDynamicParam(&mIsReturnHome_d, "IsReturnHome");
    getDynamicParam(&mIsForceWarp_d, "IsForceWarp");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LastBossNormalWarpRoot::isChangeable() const {
    return false;
}

void LastBossNormalWarpRoot::calc_() {
    auto* child = getCurrentChild();
    if (!child)
        return;

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ワープ前行動"))
            changeToWarp();
        else if (isCurrentChild("ワープ"))
            changeToPostWarpAction();
        else if (isCurrentChild("ワープ後行動")) {
            if (child->isFinished() && !*mIsReturnHome_d)
                setFinished();
            else
                setFailed();
        }
    }
}

void LastBossNormalWarpRoot::changeToPreWarpAction() {
    ksys::act::ai::InlineParamPack params;
    params.addBool(*mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync", -1);
    changeChild("ワープ前行動", &params);
}

void LastBossNormalWarpRoot::addWarpParams(ksys::act::ai::InlineParamPack* pack) {
    pack->addBool(*mIsReturnHome_d, "IsReturnHome", -1);
    pack->addBool(*mIsForceWarp_d, "IsForceWarp", -1);
}

void LastBossNormalWarpRoot::changeToWarp() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addBool(*mIsPartsActorTgOn_d, "IsPartsActorTgOn", -1);
    params.addBool(*mIsReturnHome_d && *mIsKeepDisableDraw_s, "IsKeepDisableDraw", -1);
    addWarpParams(&params);
    changeChild("ワープ", &params);
}

void LastBossNormalWarpRoot::changeToPostWarpAction() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addBool(*mIsReturnHome_d && *mIsKeepDisableDraw_s, "IsKeepDisableDraw", -1);
    params.addBool(*mIsPartsActorTgOn_d, "IsPartsActorTgOn", -1);
    params.addBool(*mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync", -1);
    changeChild("ワープ後行動", &params);
}

// NON_MATCHING: the message type temporary is assigned a different stack slot; the logic and
// every call are identical.
void LastBossNormalWarpRoot::restoreAfterWarp() {
    uking::act::addTgtRigidBodiesToWorld(mActor);

    if (*mIsPartsActorTgOn_d) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
            for (auto& entry : *enemy->getPartsActorList()) {
                auto& link = entry->mLink;
                if (!link.hasProc())
                    continue;

                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&link, &accessor);
                if (!accessor.isStateCalc())
                    continue;

                mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                         ksys::MessageType(0x08000030), nullptr, true);

                if (auto* boss = sead::DynamicCast<uking::act::SiteBoss>(mActor))
                    boss->mWeakPointHitCount = 0;
            }
        }
    }

    if (auto* boss = sead::DynamicCast<uking::act::SiteBoss>(mActor))
        boss->enableElectricShockDamage();
}

}  // namespace uking::ai
