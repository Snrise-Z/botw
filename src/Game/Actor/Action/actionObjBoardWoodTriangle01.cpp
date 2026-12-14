#include "Game/Actor/Action/actionObjBoardWoodTriangle01.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

/// Applies the wind impulses of the actor's chemical elements to its rigid bodies.
/// The body (0x71002ff594) has not been decompiled yet; only its signature is known. Its address
/// sits in the uking::ai code range, so the namespace may have to move once the body is known.
void applyWindImpulse(ksys::act::Actor* actor);

// NON_MATCHING: the 1.0f member store and the ordering of the member stores differ (the compiler
// emits one extra instruction); codegen only, the logic and member offsets are identical.
ObjBoardWoodTriangle01::ObjBoardWoodTriangle01(const InitArg& arg)
    : ksys::act::ai::Action(arg), mSetParentActor(*getActor()), mUnsetParentActor(*getActor()),
      mSetActorFlag13Maybe(*getActor()), mOnBoardSender(*getActor()), mOnBoardSender2(*getActor()),
      mNoRoamReturnSender(*getActor()), mNoSleepScheduleSender(*getActor()),
      mNoAvoidDangerSender(*getActor()), mGiveUpPosOnNavMeshSender(*getActor()),
      mAlwaysResetAtSystemResetSender(*getActor()), mUserTag(getActor()) {}

ObjBoardWoodTriangle01::~ObjBoardWoodTriangle01() {
    if (auto* body = mActor->getMainBody())
        body->setUserTag(&mActor->getPhysicsUserTag());
}

bool ObjBoardWoodTriangle01::init_(sead::Heap* heap) {
    mActor->getDrawDistanceFlags().setBit(1);
    return true;
}

void ObjBoardWoodTriangle01::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body = mActor->getMainBody())
        body->setUserTag(&mUserTag);

    if (auto* chem = mActor->getChemicalObject(0)) {
        mSavedBuoyancy = chem->getBuoyancy();
        chem->setBuoyancy(1.0f);
    }

    mActor->setFlag(ksys::act::Actor::ActorFlag::IsStandable, true);

    if (auto* lod = mActor->getLodState())
        lod->getFlags26().set(0xc);

    if (auto* body =
            mActor->findPhysicsBodyByName(uking::act::getStr_GeneralSensor().cstr(), "LodArea"))
        body->addToWorld();

    if (auto* obj = mActor->getMapObject()) {
        if (auto* link_data = obj->getLinkData()) {
            auto& links = link_data->mLinksToSelf.links;
            for (s32 i = 0; i < links.size(); ++i) {
                auto& link = links[i];
                if (link.type != ksys::map::MapLinkDefType::BAndSCs)
                    continue;

                auto* other = link.other_obj;
                if (!other)
                    continue;

                ksys::act::ActorLinkConstDataAccess accessor;
                other->getActorWithAccessor(accessor);
                if (!accessor.isEnemyProfile())
                    continue;

                auto* node = mEnemyLinks.alloc();
                accessor.linkAcquire(node);
            }
        }
    }
}

void ObjBoardWoodTriangle01::leave_() {
    if (auto* body =
            mActor->findPhysicsBodyByName(uking::act::getStr_GeneralSensor().cstr(), "LodArea"))
        body->removeFromWorld();
}

void ObjBoardWoodTriangle01::loadParams_() {}

void ObjBoardWoodTriangle01::calc_() {
    updateChildActorLinks();

    if (mBuoyancyRestored)
        return;

    s32 num_on_board = 0;
    auto& enemy_links = mEnemyLinks.links();
    for (s32 i = 0; i < enemy_links.size(); ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(enemy_links[i], &accessor) && accessor.isStateCalc())
            ++num_on_board;
    }

    if (num_on_board < 1) {
        if (auto* chem = mActor->getChemicalObject(0))
            chem->setBuoyancy(mSavedBuoyancy);
        mBuoyancyRestored = true;
    }

    applyWindImpulse(mActor);
}

bool ObjBoardWoodTriangle01::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != 0x080000c8)
        return false;

    auto* data = static_cast<ActorOnBoardMessage*>(message.getUserData());
    if (!data)
        return true;
    if (data->mMessageKind != 1)
        return true;

    if (auto* lod = mActor->getLodState()) {
        const bool on_board = data->mOnBoard;
        auto& flags = lod->getFlags10();
        const u32 bits = flags.getDirect();
        flags.setDirect(on_board ? (bits | 0x40) : (bits & ~0x40u));
    }
    return true;
}

// NON_MATCHING: the index/null-check loop form makes the compiler strength-reduce the loop index
// to a running byte offset instead of multiplying it by the element stride, and the register
// allocation differs; codegen only. The guard and the comparison operand order are equivalent.
void ObjBoardWoodTriangle01::updateChildActorLinks() {
    LinkPool<ChildActorLink, 16> collected;
    collectLodAreaChildActors(this, collected);

    auto& child_links = mChildActorLinks.links();
    auto& enemy_links = mEnemyLinks.links();
    auto& collected_links = collected.links();

    for (s32 i = 0; i < collected_links.size(); ++i) {
        auto* collected_link = collected_links[i];

        ChildActorLink* existing = nullptr;
        for (s32 j = 0; j < child_links.size(); ++j) {
            if (child_links[j]->mProcLink == collected_link->mProcLink) {
                existing = child_links[j];
                break;
            }
        }

        if (existing) {
            existing->mState = 0;
            continue;
        }

        auto* link = mChildActorLinks.alloc();
        if (!link)
            continue;

        link->mProcLink = collected_link->mProcLink;

        bool is_enemy = false;
        for (s32 j = 0; j < enemy_links.size(); ++j) {
            if (*enemy_links[j] == link->mProcLink) {
                is_enemy = true;
                break;
            }
        }
        sendChildActorLinkMessages(&link->mProcLink, true, is_enemy);
    }

    for (s32 i = 0; i < child_links.size(); ++i) {
        auto* link = child_links[i];

        bool found = false;
        for (s32 j = 0; j < collected_links.size(); ++j) {
            if (collected_links[j]->mProcLink == link->mProcLink) {
                found = true;
                break;
            }
        }

        if (found || link->mState != 5)
            continue;

        bool is_enemy = false;
        for (s32 j = 0; j < enemy_links.size(); ++j) {
            if (*enemy_links[j] == link->mProcLink) {
                is_enemy = true;
                break;
            }
        }
        sendChildActorLinkMessages(&link->mProcLink, false, is_enemy);

        link->mProcLink.reset();
        mChildActorLinks.free(link);
        child_links.erase(i, 1);
        link->mState = link->mState + 1;
    }
}

void ObjBoardWoodTriangle01::sendChildActorLinkMessages(ksys::act::BaseProcLink* link, bool attach,
                                                        bool is_enemy) {
    if (attach) {
        ksys::act::Actor* actor = mActor;
        mSetParentActor.mPayload.mLock.lock();
        mSetParentActor.mPayload.mProcLink.acquire(actor, false);
        mSetParentActor.mPayload.mLock.unlock();
        mSetParentActor.sendMessageToProcLink(link, false);
        mSetActorFlag13Maybe.sendMessageToProcLink(link, false);

        mNoRoamReturnSender.mPayload.lock.lock();
        mNoRoamReturnSender.mPayload.value = 1;
        mNoRoamReturnSender.mPayload.lock.unlock();
        mNoRoamReturnSender.sendMessageToProcLink(link, false);

        mNoSleepScheduleSender.mPayload.lock.lock();
        mNoSleepScheduleSender.mPayload.value = 1;
        mNoSleepScheduleSender.mPayload.lock.unlock();
        mNoSleepScheduleSender.sendMessageToProcLink(link, false);

        mNoAvoidDangerSender.mPayload.lock.lock();
        mNoAvoidDangerSender.mPayload.value = 1;
        mNoAvoidDangerSender.mPayload.lock.unlock();
        mNoAvoidDangerSender.sendMessageToProcLink(link, false);

        mGiveUpPosOnNavMeshSender.mPayload.lock.lock();
        mGiveUpPosOnNavMeshSender.mPayload.value = 1;
        mGiveUpPosOnNavMeshSender.mPayload.lock.unlock();
        mGiveUpPosOnNavMeshSender.sendMessageToProcLink(link, false);

        mAlwaysResetAtSystemResetSender.sendMessageToProcLink(link, false);

        if (is_enemy)
            return;

        mOnBoardSender.mPayload.lock.lock();
        mOnBoardSender.mPayload.value = 1;
        mOnBoardSender.mPayload.lock.unlock();
        mOnBoardSender.sendMessageToProcLink(link, false);
    } else {
        mNoSleepScheduleSender.mPayload.lock.lock();
        mNoSleepScheduleSender.mPayload.value = 0;
        mNoSleepScheduleSender.mPayload.lock.unlock();
        mNoSleepScheduleSender.sendMessageToProcLink(link, false);

        mNoAvoidDangerSender.mPayload.lock.lock();
        mNoAvoidDangerSender.mPayload.value = 0;
        mNoAvoidDangerSender.mPayload.lock.unlock();
        mNoAvoidDangerSender.sendMessageToProcLink(link, false);

        mUnsetParentActor.sendMessageToProcLink(link, false);

        if (is_enemy)
            return;

        mOnBoardSender2.mPayload.lock.lock();
        mOnBoardSender2.mPayload.value = 0;
        mOnBoardSender2.mPayload.lock.unlock();
        mOnBoardSender2.sendMessageToProcLink(link, false);
    }
}

}  // namespace uking::action
