#include "Game/Actor/AI/aiKokkoRoot.h"

#include <basis/seadRawPrint.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Damage/actStruct20.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actBullet.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/World/worldActorWorldInfo.h"
#include "KingSystem/World/worldManager.h"

namespace uking::ai {

KokkoRoot::KokkoRoot(const InitArg& arg) : PreyRoot(arg) {}

KokkoRoot::~KokkoRoot() = default;

bool KokkoRoot::init_(sead::Heap* heap) {
    return PreyRoot::init_(heap);
}

void KokkoRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    PreyRoot::enter_(params);

    mSpecialAttackCount = 0;
    mAttackerLink.reset();
    mSpecialAttackTimer.reset(-1.0f, 0.0f);

    // Remember the name of the actor whose hits must be ignored.
    mDamageCallback.mAvoidCountActorName.copy(mAvoidCountActorName_s);
    uking::ai::addDamageCallback(mActor, 0, &mDamageCallback);
}

void KokkoRoot::leave_() {
    uking::ai::removeDamageCallbackTiming(mActor, &mDamageCallback);
    PreyRoot::leave_();
}

void KokkoRoot::loadParams_() {
    PreyRoot::loadParams_();
    getStaticParam(&mStartSpecialAttackCount_s, "StartSpecialAttackCount");
    getStaticParam(&mAvoidCountActorName_s, "AvoidCountActorName");
}

// NON_MATCHING: pure codegen differences. The compiler keeps the actor pointer in a different
// callee-saved slot and re-reads it from the member at different points, schedules the
// initialisation of the actor accessor before the damage source query instead of after it,
// destroys the accessor at a different point on the failure path, and materialises the "all flags"
// mask as a narrow constant instead of -1. Every call, branch and stored value is identical.
void KokkoRoot::calc_() {
    PreyRoot::calc_();

    auto* actor = mActor;
    if (mShowIndoorStateDebug) {
        const char* self_indoor =
            (actor->getWorldInfo()->getStateFlags().getDirect() & 0x6) != 0 ? "●" : "×";
        const char* player_indoor = ksys::world::Manager::instance()->isPlayerIndoors() ? "●" : "×";
        sead::FormatFixedSafeString<64> msg("屋内判定: 自分 %s、プレイヤー %s", self_indoor,
                                            player_indoor);
        SEAD_DEBUG_PRINT("%s", msg.cstr());
    }

    if (auto* mgr = static_cast<uking::act::DamageMgr*>(uking::act::getDamageMgrDerived(actor))) {
        // Count the hits that the Kokko received this frame. The damage is never applied while
        // the Kokko is indoors, so hits are only counted outside.
        if (mgr->isCounterState() || static_cast<s32>(mgr->getDamage()) > 0) {
            if ((actor->getWorldInfo()->getStateFlags().getDirect() & 0x6) != 0)
                return;

            // Resolve the actor that the Kokko should get angry at: the attacker of the hit, the
            // owner of the bullet that hit it, or the player.
            ksys::act::BaseProcLink link;
            auto* attacker = mgr->getAttacker();
            if (ksys::act::isEnemyProfile(attacker)) {
                link = *attacker;
            } else {
                ksys::act::ActorLinkConstDataAccess accessor;
                if (ksys::act::acquireActor(mgr->getDamageSourceProcLink(), &accessor) &&
                    ksys::act::isEnemyProfile(uking::act::getBulletOwnerLink(&accessor))) {
                    link = *uking::act::getBulletOwnerLink(&accessor);
                } else {
                    link = uking::act::PlayerInfo::getSomeProcLink();
                    if (ksys::world::Manager::instance()->isPlayerIndoors())
                        return;
                }
            }

            if (++mSpecialAttackCount >= *mStartSpecialAttackCount_s) {
                mAttackerLink = link;
                mSpecialAttackTimer.reset(30.0f);
            }
        }
    }

    if (mSpecialAttackTimer.value <= sead::Mathf::epsilon())
        return;

    auto* cc = actor->getCharacterController();
    if (isInDeepWater()) {
        mAttackerLink.reset();
        mSpecialAttackTimer.reset(-1.0f, 0.0f);
    } else if (cc && cc->isOnGround()) {
        // The special attack only starts while the Kokko has a target and no Kokko event is
        // already running.
        if (!mAttackerLink.hasProc() || testStateFlags(0x40) ||
            ksys::gdt::getBoolByKey("Kokko_Event_Running", false)) {
            mAttackerLink.reset();
            mSpecialAttackTimer.reset(-1.0f, 0.0f);
        } else {
            if (ksys::act::isEnemyProfile(&mAttackerLink)) {
                startKokkoEvent(this, &mAttackerLink);
            } else {
                if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(actor)) {
                    auto* links = &enemy->mNoticedActorLinks;
                    if (!uking::act::noNoticedActorLinkHasFlags(links, 0xffff))
                        uking::act::clearNoticedActorLinks(links);
                    uking::act::addNoticedActorLink(links, &mAttackerLink, 1);
                }
                startDemo013Event();
            }
            mAttackerLink.reset();
            mSpecialAttackTimer.reset(-1.0f, 0.0f);
        }
    }

    mSpecialAttackTimer.update();
}

void KokkoRoot::startDemo013Event() {
    auto* evt_mgr = ksys::evt::Manager::instance();
    if (!evt_mgr)
        return;

    ksys::evt::Metadata metadata("Demo013_0");
    if (!evt_mgr->callEvent(metadata, mActor, nullptr))
        return;

    // The demo takes over the Kokko's movement, so stop its own movement.
    if (auto* cc = mActor->getCharacterController()) {
        cc->setSpeed(0.0f);
        cc->setAngularVelocity(sead::Vector3f::zero);
    }
}

void KokkoRoot::updateGrabAttClient() {
    if (!isCurrentChild("怒り"))
        PreyRoot::updateGrabAttClient();
}

void KokkoRoot::updateStateTransition() {
    if (!isCurrentChild("怒り"))
        PreyRoot::updateStateTransition();
}

void KokkoRoot::onChildFinished() {
    auto* child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("怒り")) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
            uking::act::clearNoticedActorLinks(&enemy->mNoticedActorLinks);

        mSpecialAttackCount = 0;
        ksys::act::enableAttClient(mActor, "Grab");
        PreyRoot::changeToNormalAction();
    } else {
        PreyRoot::onChildFinished();
    }
}

void KokkoRoot::changeToInitialState() {
    if (testStateFlags(0x40))
        changeToAngry();
    else
        PreyRoot::changeToNormalAction();
}

void KokkoRoot::changeToAngry() {
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsInSandstorm);
    ksys::act::disableAttClient(mActor, "Grab");

    ksys::act::ai::InlineParamPack params;
    params.addVec3(uking::act::getPlayerPosition(), "TargetPos", -1);
    changeChild("怒り", &params);
}

void KokkoRoot::changeToFall() {
    ksys::act::ai::InlineParamPack params;
    params.addFloat(1.0f, "Power", -1);
    params.addVec3(mActor->getMtx().getBase(2), "TargetDir", -1);
    params.addBool(false, "IsShootByPlayer", -1);
    changeChild("落下", &params);
}

void KokkoRoot::DamageCallback::call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type,
                                     u32* damage_type, u64 damage_info) {
    // -1 means the damage type was cleared, i.e. the hit is already being ignored.
    if (static_cast<s32>(*damage_type) == -1)
        return;

    auto* mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mDamageManager);
    if (!mgr)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mgr->getAttacker(), &accessor);

    // Only hits from the actor named by the "AvoidCountActorName" parameter are cancelled.
    if (accessor.getName() != mAvoidCountActorName)
        return;

    // Clear the damage and the damage type so that the hit is ignored.
    *damage = 0;
    *damage_type = -1;

    auto* struct20 = sead::DynamicCast<uking::act::Struct20>(
        reinterpret_cast<ksys::act::Struct20Base*>(damage_info));
    if (struct20)
        struct20->mField_8 = 0;
}

}  // namespace uking::ai
