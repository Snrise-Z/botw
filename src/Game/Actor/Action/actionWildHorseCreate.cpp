#include "Game/Actor/Action/actionWildHorseCreate.h"

#include <container/seadSafeArray.h>
#include <limits>
#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/Player/actIPlayer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorseCreator.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageBroker.h"

namespace uking::action {

using HorseNames = sead::SafeArray<sead::FixedSafeString<64>, 16>;

/// Splits a comma-separated list of names into `out`.
s32 splitCommaSeparatedStringToFixedStrings(HorseNames* out, const sead::SafeString& str);

namespace {

// Message that is sent to every horse when the group is finished.
constexpr u32 cHorseMessage = 0x03800017;

}  // namespace

WildHorseCreate::WildHorseCreate(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WildHorseCreate::~WildHorseCreate() {
    mProcLinks.freeBuffer();
    mProcHandles.freeBuffer();
}

// NON_MATCHING: the min/max parameter pointers are loaded together and the bounds check is
// combined into a single conditional comparison instead of separate branches; the values used
// and the calls made are identical.
bool WildHorseCreate::init_(sead::Heap* heap) {
    s32 num = *mWildHorseCreateNum_m;
    if (num < 1 || num > *mMaxCreateNum_s) {
        const s32 min = *mMinCreateNum_s;
        const s32 max = *mMaxCreateNum_s;
        num = sead::GlobalRandom::instance()->getS32Range(min, max + 1);
        if (num < 1) {
            mState = State::WaitForPlayer;
            return true;
        }
    }

    mProcLinks.allocBufferAssert(num, heap);
    mProcHandles.allocBufferAssert(num, heap);
    mState = State::WaitForPlayer;
    return true;
}

void WildHorseCreate::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* placement_mgr = ksys::map::PlacementMgr::instance();
    if (placement_mgr && placement_mgr->mPlacementActors) {
        const f32 dist = ksys::map::getActorTraverseDist(sead::SafeString("GameRomHorse01"), 1.0f);
        mDistanceSq = dist * dist;
    }
}

// NON_MATCHING: the message type temporary is placed in a different stack slot; the operations
// and the calls are identical.
void WildHorseCreate::leave_() {
    for (s32 i = mProcHandles.size() - 1; i >= 0; --i)
        mProcHandles[i].deleteProc();

    for (s32 i = 0; i < mProcLinks.size(); ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mProcLinks[i], &accessor)) {
            mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                     ksys::MessageType(cHorseMessage), nullptr, true);
        }
    }
}

// NON_MATCHING: the register allocation of the two position components is swapped and the
// create-success branch is compiled with a conditional select instead of a branch; the computed
// distance, the state transitions and the calls are identical.
void WildHorseCreate::calc_() {
    switch (mState) {
    case State::WaitForPlayer: {
        auto* actor_system = ksys::act::ActorSystem::instance();
        if (actor_system && actor_system->getPlayerIPlayer()) {
            const f32 actor_x = mActor->getMtx().m[0][3];
            const f32 actor_z = mActor->getMtx().m[2][3];
            auto* player = actor_system->getPlayerIPlayer()->getPlayer();
            if (player) {
                const f32 dx = actor_x - player->getMtx().m[0][3];
                const f32 dz = actor_z - player->getMtx().m[2][3];
                if (dx * dx + dz * dz < mDistanceSq) {
                    if (requestCreateHorses())
                        mState = State::WaitForProcs;
                    else
                        mState = State::Failed;
                }
            }
        }
        break;
    }
    case State::WaitForProcs:
        for (s32 i = 0; i < mProcHandles.size(); ++i) {
            if (!mProcHandles[i].isProcReady() && !mProcHandles[i].hasProcCreationFailed())
                return;
        }
        initCreatedHorse();
        mState = State::WaitForPlayerToLeave;
        break;
    case State::WaitForPlayerToLeave: {
        f32 distance_sq = std::numeric_limits<f32>::infinity();
        auto* actor_system = ksys::act::ActorSystem::instance();
        if (actor_system && actor_system->getPlayerIPlayer()) {
            const f32 actor_x = mActor->getMtx().m[0][3];
            const f32 actor_z = mActor->getMtx().m[2][3];
            auto* player = actor_system->getPlayerIPlayer()->getPlayer();
            if (player) {
                const f32 dx = actor_x - player->getMtx().m[0][3];
                const f32 dz = actor_z - player->getMtx().m[2][3];
                distance_sq = dx * dx + dz * dz;
            }
        }
        if (distance_sq > mDistanceSq) {
            for (s32 i = 0; i < mProcLinks.size(); ++i) {
                ksys::act::ActorLinkConstDataAccess accessor;
                if (ksys::act::acquireActor(&mProcLinks[i], &accessor)) {
                    mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                             ksys::MessageType(cHorseMessage), nullptr, true);
                }
            }
            mState = State::WaitForDespawn;
        }
        break;
    }
    case State::WaitForDespawn:
        for (s32 i = 0; i < mProcLinks.size(); ++i) {
            if (mProcLinks[i].hasProc())
                return;
        }
        mState = State::WaitForPlayer;
        break;
    default:
        break;
    }
}

bool WildHorseCreate::requestCreateHorses() {
    HorseNames horse_names;
    HorseNames leader_names;

    const s32 num_names = splitCommaSeparatedStringToFixedStrings(
        &horse_names, mActor->getParam()
                          ->getRes()
                          .mGParamList->get<ksys::res::GParamListObjType::HorseCreator>()
                          ->mHorseNames.ref());
    const s32 num_leader_names = splitCommaSeparatedStringToFixedStrings(
        &leader_names, mActor->getParam()
                           ->getRes()
                           .mGParamList->get<ksys::res::GParamListObjType::HorseCreator>()
                           ->mLeaderHorseNames.ref());

    if (num_names == 0)
        return false;

    const s32 num = mProcHandles.size();
    if (num < 1)
        return true;

    const f32 actor_x = mActor->getMtx().m[0][3];
    const f32 actor_y = mActor->getMtx().m[1][3];
    const f32 actor_z = mActor->getMtx().m[2][3];

    for (s32 i = 0; i < num; ++i) {
        const bool use_leader_names = num_leader_names > 0 && i == 0;
        const s32 count = use_leader_names ? num_leader_names : num_names;
        const HorseNames& names = use_leader_names ? leader_names : horse_names;
        const u32 idx = sead::GlobalRandom::instance()->getU32(count);
        const char* name = names[idx].cstr();

        ksys::act::InstParamPack pack;

        const u32 angle = (0xffffffffu / num) * i;
        f32 sin;
        f32 cos;
        sead::Mathf::sinCosIdx(&sin, &cos, angle);

        sead::Vector3f pos;
        pos.x = actor_x + sin * 5.0f;
        pos.y = actor_y;
        pos.z = actor_z + cos * 5.0f;

        {
            ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
            query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
            query.enableLayer(ksys::phys::ContactLayer::EntityGround);
            query.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
            query.setStart(sead::Vector3f(pos.x, pos.y + 5.0f, pos.z));
            query.setEnd(sead::Vector3f(pos.x, pos.y - 5.0f, pos.z));
            if (query.worldRayCast(ksys::phys::ContactLayerType::Entity))
                query.getHitPosition(&pos);

            pack->addPosition(pos);
        }

        ksys::act::ActorCreator::instance()->requestCreateActor(
            name, ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mProcHandles[i], &pack,
            nullptr, 1);
    }

    return true;
}

void WildHorseCreate::loadParams_() {
    getStaticParam(&mMinCreateNum_s, "MinCreateNum");
    getStaticParam(&mMaxCreateNum_s, "MaxCreateNum");
    getMapUnitParam(&mWildHorseCreateNum_m, "WildHorseCreateNum");
}

bool WildHorseCreate::initCreatedHorse() {
    auto* map_object = mActor->getMapObject();
    auto* rails = map_object ? static_cast<ksys::map::Rail**>(map_object->getRails_0()) : nullptr;

    const s32 num = mProcHandles.size();
    uking::act::HorseBase* first = nullptr;
    for (s32 i = 0; i < num; ++i) {
        auto* proc = mProcHandles[i].getProc();
        auto* horse = sead::DynamicCast<uking::act::HorseBase>(proc);
        if (!horse) {
            mProcHandles[i].deleteProc();
            continue;
        }

        if (!first) {
            horse->initFieldB48(ksys::act::ActorHeapUtil::instance()->getBaseProcHeap());
            first = horse;
        } else {
            horse->mLeaderLink.acquire(first, false);
        }

        first->mMessageBroker->registerTransceiver(horse->getMessageTransceiver());
        horse->mRail = rails ? *rails : nullptr;
        horse->mFlags |= 2;
        mProcLinks[i].acquire(horse, false);
        mProcHandles[i].releaseAndWakeProc();
    }

    return true;
}

}  // namespace uking::action
