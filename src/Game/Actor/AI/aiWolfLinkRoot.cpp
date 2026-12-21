#include "Game/Actor/AI/aiWolfLinkRoot.h"

#include <cmath>

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Terrain/teraSystem.h"
#include "KingSystem/Terrain/terrain.h"

namespace uking::ai {

namespace {

/// The havok name of the actor's attack rigid body.
const sead::SafeString cAtkBodyName("AtkBody");

}  // namespace

WolfLinkRoot::WolfLinkRoot(const InitArg& arg) : ksys::act::ai::Ai(arg), mDamageCallbackB(mActor) {}

WolfLinkRoot::~WolfLinkRoot() = default;

bool WolfLinkRoot::init_(sead::Heap* heap) {
    mInitialStateChanged = false;

    auto* wolf_link = sead::DynamicCast<uking::act::WolfLink>(mActor);
    if (!wolf_link) {
        mWolfLink = nullptr;
        return false;
    }

    mWolfLink = wolf_link;

    const auto* param = wolf_link->getParam()->getRes().mGParamList->getWolfLink();
    mWolfLinkParam = param;
    return param != nullptr;
}

// NON_MATCHING: the original pairs the mPrevDir.z store with the mTurnAngle.value reset, while
// here the two VFRValue fields are reset together; instruction selection only.
void WolfLinkRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (!actor) {
        setFailed();
        return;
    }

    auto* dmg_mgr = sead::DynamicCast<uking::act::DamageMgr>(actor->getDamageMgr());
    if (!dmg_mgr) {
        setFailed();
        return;
    }

    auto* awareness = actor->getAwareness();
    if (!awareness) {
        setFailed();
        return;
    }

    auto* body_group = actor->getPhysics()->findBodyGroupByName(uking::act::getStr_Atk());
    if (!body_group) {
        setFailed();
        return;
    }

    auto* body = body_group->findBodyByHavokName(cAtkBodyName);
    if (!body) {
        setFailed();
        return;
    }

    auto* as_list = actor->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    awareness->enable();
    awareness->mSightFilterMask = 0x2000b8;
    body->setTransform(actor->getMtx(), ksys::phys::PropagateToLinkedMotions{true});
    uking::act::setBodyContactLayerSensorNoHit(body, nullptr);
    uking::act::addAttackRigidBodyToWorld(body, nullptr);

    dmg_mgr->setDefenceAddLevel(mWolfLink->getDefensePower());
    dmg_mgr->addDamageCallback(1, &mDamageCallbackA);
    dmg_mgr->addDamageCallback(4, &mIgnoreSmallHitDamageCallback);
    dmg_mgr->addDamageCallback(4, &mDamageCallbackB);

    // The AS list pointer is re-read from the actor for the bone assignment, as in the original.
    actor->getASList()->setBone("Root");
    as_list->setObjectValue(9, 0, 0.0f);

    mPrevDir = actor->getMtx().getBase(2);
    mTurnAngle.value = 0.0f;
    mTurnAngle.prev_value = 0.0f;

    changeToInitialState();
}

// NON_MATCHING: the turn-angle computation and the rideable gear lookup use different register
// allocation, instruction scheduling and store pairing; the logic is identical.
void WolfLinkRoot::calc_() {
    auto* actor = mActor;

    if (!actor->getLodState()->getFlags8().isOn(0x800)) {
        if (auto* terrain = ksys::tera::Terrain::instance()) {
            if (terrain->mFlags & 2) {
                if (auto* controller = actor->getCharacterController()) {
                    if (controller->getState() == 0) {
                        sead::Vector3f pos;
                        actor->getMtx().getTranslation(pos);
                        terrain->getGrass()->requestReaction(pos, 1.5f, 0.15f);
                    }
                }
            }
        }
    }

    if (auto* controller = actor->getCharacterController()) {
        auto* as_list = actor->getASList();
        if (as_list) {
            const sead::Vector3f dir = controller->mVelocity;

            const f32 dot = dir.x * mPrevDir.x + dir.y * mPrevDir.y + dir.z * mPrevDir.z;
            const f32 angle_rad = sead::Mathf::acos(sead::Mathf::clamp(dot, -1.0f, 1.0f));
            const f32 cross = dir.z * mPrevDir.x - dir.x * mPrevDir.z;
            const f32 dist = sead::Mathf::rad2deg(angle_rad);
            const f32 angle = sead::Mathf::clampMax(dist, 45.0f) * (cross >= 0.0f ? 1.0f : -1.0f);

            mTurnAngle.lerp(angle, 0.14f, 0.15f, 0.01f);
            as_list->setObjectValue(9, 0, -mTurnAngle.value);

            mPrevDir = dir;

            // The original queries the rideable once for the null check and once for use.
            if (actor->getRideableUnchecked()) {
                auto* rideable = actor->getRideableUnchecked();
                s32 gear = rideable->mASController.mRequestedGear;
                if (gear == 0)
                    gear = rideable->mASController.mCurrentGear;
                as_list->setObjectValue(10, 0, static_cast<f32>(gear));
            }

            as_list->setObjectValue(16, 0, 9999.0f);
        }
    }

    checkReactionOrWaterAction();
    changeToNormalOnChildEnd();
}

void WolfLinkRoot::leave_() {
    auto* dmg_mgr = mActor->getDamageMgr();
    if (!dmg_mgr) {
        setFailed();
        return;
    }

    dmg_mgr->removeDamageCallback(&mDamageCallbackA);
    dmg_mgr->removeDamageCallback(&mDamageCallbackB);
    dmg_mgr->removeDamageCallback(&mIgnoreSmallHitDamageCallback);
}

bool WolfLinkRoot::handleMessage_(const ksys::Message& message) {
    return false;
}

void WolfLinkRoot::loadParams_() {}

bool WolfLinkRoot::shouldChangeToWaterAction() {
    if (!mActor->getInWater())
        return false;

    const f32 actor_y = mActor->getMtx().getTranslation().y;
    if (mActor->getWaterSurfaceY() - actor_y > mWolfLinkParam->mSubmergedDepth.ref())
        return !isCurrentChild("水中行動");

    return false;
}

// NON_MATCHING: the address of the target info is materialised before the getAttacker() call
// instead of afterwards; register allocation only.
bool WolfLinkRoot::shouldChangeToReaction() {
    auto* life = mActor->getLife();
    if (life && *life < 1 && !mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::Alive))
        return true;

    auto* dmg_mgr = sead::DynamicCast<uking::act::DamageMgr>(mWolfLink->getDamageMgr());
    if (!dmg_mgr)
        return false;

    if (!mWolfLink->getTargetInfo().mTargetLink.hasProc()) {
        uking::act::setTargetInfoMaybe(&mWolfLink->getTargetInfo(), dmg_mgr->getAttacker(), nullptr,
                                       nullptr);
    }

    const s32 damage_type = dmg_mgr->getDamageType();
    if (damage_type == 0x14)
        return true;

    if (static_cast<s32>(dmg_mgr->getDamage()) < 1)
        return false;

    if (dmg_mgr->mCounterFlags & 2)
        return true;

    // Damage types that should trigger a reaction.
    switch (damage_type) {
    case 0xf:
    case 0x11:
    case 0x15:
    case 0x16:
    case 0x1b:
        return true;
    default:
        return false;
    }
}

void WolfLinkRoot::checkReactionOrWaterAction() {
    if (isCurrentChild("リアクション"))
        return;

    if (shouldChangeToReaction()) {
        changeChild("リアクション", nullptr);
        ksys::act::disableAllAttClients(mActor);
    } else if (shouldChangeToWaterAction()) {
        changeToWaterAction();
    } else {
        isChangeable();
    }
}

void WolfLinkRoot::checkLeaveWaterAction() {
    if (!isCurrentChild("水中行動"))
        return;

    if (mActor->getInWater()) {
        const f32 actor_y = mActor->getMtx().getTranslation().y;
        if (mActor->getWaterSurfaceY() - actor_y > mWolfLinkParam->mSubmergedDepth.ref())
            return;
    }

    changeToNormalAction();
}

void WolfLinkRoot::changeToNormalOnChildEnd() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        changeToNormalAction();
}

void WolfLinkRoot::changeToInitialState() {
    if (!mInitialStateChanged) {
        mInitialStateChanged = true;
        changeChild("出現", nullptr);
        ksys::act::disableAllAttClients(mActor);
        return;
    }

    auto* life = mActor->getLife();
    if (life && *life <= 0) {
        changeChild("リアクション", nullptr);
        ksys::act::disableAllAttClients(mActor);
    } else {
        changeToNormalAction();
    }
}

void WolfLinkRoot::changeToWaterAction() {
    mWolfLink->resetTimer(14);
    mWolfLink->mFlags.setBit(5);

    mWolfLink->getNavMeshCharacter()->resetSearchResult();

    ksys::act::ai::InlineParamPack params;
    params.addInt(1, "WarpType", -1);

    ksys::act::disableAllAttClients(mActor);
    changeChild("水中行動", &params);
}

void WolfLinkRoot::changeToNormalAction() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);

    ksys::act::enableAllAttClients(mActor);
    changeChild("通常行動", &params);
}

void WolfLinkRoot::DamageCallbackA::call(u32* damage, s32* impulse, u32* min_damage,
                                         u32* reaction_type, u32* damage_type, u64 damage_info) {
    // A damage type of -1 means the hit has already been ignored.
    if (static_cast<s32>(*damage_type) == -1)
        return;

    auto* mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mDamageManager);
    if (!mgr)
        return;

    // Only hits from an actual attack actor are handled here.
    if (!mgr->getAttacker()->hasProc())
        return;

    // 6 is the damage type used by the Wolf Link amiibo's contact damage.
    if (*damage_type != 6)
        return;

    *damage = 0;
    *damage_type = u32(-1);

    if (auto* struct20 = sead::DynamicCast<uking::act::Struct20>(
            reinterpret_cast<ksys::act::Struct20Base*>(damage_info)))
        struct20->mField_8 = 0;
}

void WolfLinkRoot::DamageCallbackB::call(u32* damage, s32* impulse, u32* min_damage,
                                         u32* reaction_type, u32* damage_type, u64 damage_info) {
    if (static_cast<s32>(*damage) < 1)
        return;

    // Attacks that were caused by shield surfing (mDamageCause == 4) are ignored when the damage
    // source is the Master Cycle.
    auto* mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mDamageManager);
    ksys::act::ActorLinkConstDataAccess attacker_accessor;
    if (mgr && mgr->getDamageCause() == 4) {
        if (ksys::act::acquireActor(mgr->getAttacker(), &attacker_accessor) &&
            uking::act::isMotorcycleFromAccess(&attacker_accessor)) {
            *damage = 0;
            *damage_type = u32(-1);
            *reaction_type = u32(-1);
            *impulse = 0;
            *min_damage = 0;
            return;
        }
    }

    // While the actor is at full life, cap an incoming hit so at least one point of life
    // remains.
    ksys::act::ActorLinkConstDataAccess link_accessor;
    if (!ksys::act::acquireActor(&mBaseProcLink, &link_accessor))
        return;

    const s32 life = link_accessor.actorGetLife();
    const s32 life2 = link_accessor.actorGetLife();
    const u32 damage_value = *damage;
    if (life != link_accessor.actorGetMaxLife())
        return;

    if (static_cast<u32>(life2 + 0x18 - damage_value) <= 0x18)
        *damage = u32(life - 1);
}

}  // namespace uking::ai
