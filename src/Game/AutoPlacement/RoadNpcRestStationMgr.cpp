#include "Game/AutoPlacement/RoadNpcRestStationMgr.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorInstParams.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/System/VFR.h"

namespace uking {

namespace {

const char* const sRestStationAreaNamesData[] = {
    "RestWithHorse",
    "RestHorseLeft",
    "RestOnlyNpc",
};

const char* const* sRestStationAreaNames = sRestStationAreaNamesData;

}  // namespace

// NON_MATCHING: the loop that constructs the NPCs is strength-reduced differently and the
// register allocation differs; the constructed objects are identical.
RoadNpcRestStationMgr::RoadNpcRestStationMgr()
    : mPlacementInfo("RoadNpcRestStation", 3, sRestStationAreaNames) {
    if (ksys::StageInfo::getCurrentMapType() == "MainField") {
        mIsMainField = true;
        for (s32 i = 0; i < 45; ++i)
            mNpcs.mBuffer[i].init(i, &mPlacementInfo);
    }
}

RoadNpcRestStationMgr::~RoadNpcRestStationMgr() = default;

namespace {
// Forces the emission of SafeArray<Npc, 45>::~SafeArray(), which the original destructor calls.
[[maybe_unused]] void forceSafeArrayInstantiation() {
    sead::SafeArray<RoadNpcRestStationMgr::Npc, 45> npcs;
}
}  // namespace

bool RoadNpcRestStationMgr::initPlacementInfo(sead::Heap* heap) {
    mPlacementInfo.init(heap, 1);
    return true;
}

bool RoadNpcRestStationMgr::isCreating() const {
    if (mCreate.mHandle.getUnit())
        return true;
    return mCreate.mHandle.hasFailed();
}

// NON_MATCHING: the NPC lookup loop is strength-reduced to a pointer walk and the register
// allocation differs; the result is identical.
bool RoadNpcRestStationMgr::getPosByName(const sead::SafeString& name, sead::Vector3f* pos) {
    for (s32 i = 0; i < 45; ++i) {
        Npc& npc = mNpcs.mBuffer[i];
        if (!(name == npc.mName))
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&npc.mProcLink, &accessor);
        if (accessor.hasProc()) {
            const sead::Matrix34f& mtx = accessor.getActorMtx();
            pos->set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
        } else {
            *pos = npc.mPos;
        }
        return true;
    }
    return false;
}

// NON_MATCHING: register allocation and the instruction scheduling differ; the operations and the
// control flow are identical.
void RoadNpcRestStationMgr::updateCreate() {
    if (!mCreate.mHandle.isProcReady() && !mCreate.mHandle.hasProcCreationFailed())
        return;

    mCreateCooldown =
        static_cast<u32>(static_cast<f32>(ksys::VFR::instance()->getFrameRate()) * 0.0f);

    if (mCreate.mHandle.isProcReady()) {
        ksys::act::BaseProc* proc = mCreate.mHandle.getProc();
        if (proc && sead::IsDerivedFrom<ksys::act::Actor>(proc)) {
            mCreate.mHandle.releaseAndWakeProc();
            if (mCreate.mNpc)
                mCreate.mNpc->mFlags |= Npc::Flag_Spawned;
        }
        mCreate.mHandle.deleteProc();
    } else {
        mCreate.mHandle.deleteProcIfFailed();
    }

    if (mCreate.mNpc) {
        mCreate.mNpc->mFlags &= ~Npc::Flag_IsCreating;
        mCreate.mNpc = nullptr;
    }
}

// NON_MATCHING: the NPC loop is strength-reduced to a pointer walk instead of an index loop, and
// the register allocation differs; the result is identical.
void RoadNpcRestStationMgr::calc() {
    if (ksys::act::BaseProcMgr::instance()->getMode() != ksys::act::BaseProcMgr::Mode::Normal)
        return;
    if (ksys::evt::Manager::instance()->hasActiveEvent())
        return;

    if (mCreateCooldown != 0)
        --mCreateCooldown;

    bool any = false;
    for (s32 i = 0; i < 45; ++i)
        any |= mNpcs.mBuffer[i].calc(mIsFastMove);
    mIsFastMove = any & 1;
}

// NON_MATCHING: register allocation and instruction scheduling differ (the loop over the NPCs is
// also laid out differently); the spawned actors are identical.
void RoadNpcRestStationMgr::spawnNpcs() {
    if (!mIsMainField)
        return;

    for (s32 i = 0; i < 45; ++i) {
        if (AutoPlacementMgr::instance()->auto9())
            return;
        if (ksys::act::BaseProcMgr::instance()->getMode() != ksys::act::BaseProcMgr::Mode::Normal)
            return;
        if (ksys::evt::Manager::instance()->hasActiveEvent())
            return;

        Npc& npc = mNpcs.mBuffer[i];
        if (!npc.checkSpawn(mIsFastMove))
            continue;
        if (mCreate.mNpc)
            continue;
        if (mCreateCooldown != 0)
            continue;
        if (mCreate.mHandle.getUnit())
            continue;
        if (mCreate.mHandle.hasFailed())
            continue;

        mCreate.mNpc = &npc;

        {
            // Pick the first nearby placement area that no NPC is already standing in.
            AutoPlacementInfo::AreaInRangeList areas;
            s32 area_idx = -1;
            if (!(npc.mFlags & Npc::Flag_IsAssassin)) {
                const s32 area_type = (npc.mFlags & Npc::Flag_HorseNameDiff) ? 1 : 4;
                if (npc.mPlacementInfo->collectAreasNearPos(npc.mPos, true, area_type, &areas,
                                                            50.0f) &&
                    areas.mNumAreas >= 1) {
                    for (s32 a = 0; a < areas.mNumAreas && area_idx < 0; ++a) {
                        const AutoPlacementInfo::AreaInRange& area = areas.mAreas[a];
                        bool occupied = false;
                        for (s32 n = 0; n < 45; ++n) {
                            const Npc& other = mNpcs.mBuffer[n];
                            if (!(other.mFlags & Npc::Flag_HasPos))
                                continue;
                            const f32 dx = other.mPos.x - area.mPos.x;
                            const f32 dz = other.mPos.z - area.mPos.z;
                            if (dx * dx + dz * dz < 0.01f) {
                                occupied = true;
                                break;
                            }
                        }
                        if (!occupied)
                            area_idx = a;
                    }
                }
            }

            if (area_idx >= 0 && !(npc.mFlags & Npc::Flag_ForceRoute)) {
                const AutoPlacementInfo::AreaInRange& area = areas.mAreas[area_idx];
                npc.mPos = area.mPos;
                requestCreateNpcAtRestStation(&mCreate, true, area.mRot, (area.mFlags & 0x2) != 0);
                continue;
            }
        }

        // Fall back to spawning the NPC at its current position, facing along its route.
        f32 angle = 0.0f;
        if (npc.mRoute.isValid()) {
            sead::Vector3f dir = npc.mRoute.getGoalPos() - npc.mRoute.getStartPos();
            dir.y = 0.0f;
            const f32 len = sead::Mathf::sqrt(dir.x * dir.x + dir.z * dir.z);
            if (len > 0.0f) {
                dir.x /= len;
                dir.z /= len;
            }
            if (len != 0.0f)
                angle = sead::Mathf::atan2(dir.x, dir.z);
        }

        {
            uking::act::ActorInstParams params;
            sead::Vector3f pos = npc.mPos;
            params->addPosition(pos);
            sead::Vector3f rot{0.0f, angle, 0.0f};
            params->addRotation(rot);
            params->addDelegate(&npc.mOnActorCreatedDelegate);
            npc.mFlags |= Npc::Flag_IsCreating;

            ksys::act::ActorCreator::instance()->requestCreateActor(
                npc.mName.cstr(), ksys::act::BaseProcHeapMgr::instance()->getHeap(),
                &mCreate.mHandle, &params, nullptr, 0);
        }
    }
}

// NON_MATCHING: register allocation differs and the value for the @I parameter is produced with a
// conditional increment instead of a branch; the parameters are identical.
bool RoadNpcRestStationMgr::requestCreateNpcAtRestStation(CreateState* state, bool add_extra_params,
                                                          const sead::Vector3f& rot, bool flag) {
    Npc* npc = state->mNpc;

    uking::act::ActorInstParams params;
    sead::Vector3f pos = npc->mPos;
    params->addPosition(pos);
    params->addRotation(rot);
    params->addDelegate(&npc->mOnActorCreatedDelegate);

    if (add_extra_params) {
        const s32 rest_type = flag ? 9 : 8;
        params->add(rest_type, "@I");
        npc->mFlags |= Npc::Flag_HasPos;

        const AutoPlacementMgr* mgr = AutoPlacementMgr::instance();
        const f32 dx = npc->mPos.x - mgr->getPrevCell().x;
        const f32 dz = npc->mPos.z - mgr->getPrevCell().z;
        const f32 distance = sead::Mathf::sqrt(dx * dx + dz * dz) + 5.0f;
        params->addDeleteDistanceSq(distance * distance);
    }

    npc->mFlags |= Npc::Flag_IsCreating;

    return ksys::act::ActorCreator::instance()->requestCreateActor(
        npc->mName.cstr(), ksys::act::BaseProcHeapMgr::instance()->getHeap(), &state->mHandle,
        &params, nullptr, 0);
}

}  // namespace uking
