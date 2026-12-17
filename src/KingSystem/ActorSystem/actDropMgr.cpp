#include "KingSystem/ActorSystem/actDropMgr.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actDropData.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"

namespace ksys::act {

namespace {
/// sead::Matrix34f::makeRIdx cannot be instantiated with this toolchain: it default-initialises
/// const sine/cosine arrays. Build the same rotation matrix from the fixed-point angle table
/// directly instead.
__attribute__((always_inline)) inline void makeRotationIdx(sead::Matrix34f& m, u32 xr, u32 yr,
                                                           u32 zr) {
    f32 sin_x, cos_x;
    f32 sin_y, cos_y;
    f32 sin_z, cos_z;
    sead::Mathf::sinCosIdx(&sin_x, &cos_x, xr);
    sead::Mathf::sinCosIdx(&sin_y, &cos_y, yr);
    sead::Mathf::sinCosIdx(&sin_z, &cos_z, zr);

    m.m[0][0] = cos_y * cos_z;
    m.m[1][0] = cos_y * sin_z;
    m.m[2][0] = -sin_y;

    m.m[0][1] = sin_x * sin_y * cos_z - cos_x * sin_z;
    m.m[1][1] = sin_x * sin_y * sin_z + cos_x * cos_z;
    m.m[2][1] = sin_x * cos_y;

    m.m[0][2] = cos_x * cos_z * sin_y + sin_x * sin_z;
    m.m[1][2] = cos_x * sin_z * sin_y - sin_x * cos_z;
    m.m[2][2] = cos_x * cos_y;

    m.m[0][3] = 0;
    m.m[1][3] = 0;
    m.m[2][3] = 0;
}
}  // namespace

bool getDropVel(const sead::SafeString& name, sead::Vector3f* vel, Actor* actor, s32 type);
bool getDropAngVel(sead::Vector3f* ang_vel, Actor* actor, s32 occurrence_speed_type,
                   s32 approach_type, const sead::Vector3f* vel);
void calculateDropPosition(sead::Matrix34f* mtx, Actor* actor, s32 approach_type);

// NON_MATCHING: the generated destructor's entry cleanup loop is lowered as a pointer walk
// instead of a counted loop. createInstance likewise omits the redundant zero-fill of the
// entry array that the original performs before its construction.
SEAD_SINGLETON_DISPOSER_IMPL(DropMgr)

DropMgr::EntryArray::EntryArray() = default;
DropMgr::EntryArray::~EntryArray() = default;

// NON_MATCHING: the node linking loop is scheduled differently; the node addresses and the
// final node pointer are computed with different but equivalent index arithmetic.
bool DropMgr::init(s32 capacity, sead::Heap* heap) {
    const u32 num_bytes = u32(capacity) * u32(sizeof(DropHandleList::Node));
    auto* nodes = reinterpret_cast<DropHandleList::Node*>(new (heap, 4) u8[num_bytes]);
    if (!nodes)
        return false;

    mFreeListHead = nodes;

    for (s32 i = 0; i + 1 < capacity; ++i)
        nodes[i].next = &nodes[i + 1];
    nodes[capacity - 1].next = nullptr;

    mPoolBase = reinterpret_cast<u8*>(nodes);
    return true;
}

void DropMgr::freeNode(DropHandleList::Node* node) {
    mCriticalSectionA.lock();
    node->next = mFreeListHead;
    mFreeListHead = node;
    mCriticalSectionA.unlock();
}

// NON_MATCHING: codegen only: the entry search loops are lowered as pointer walks rather than
// recomputing each entry address from the index, and the critical section is locked once instead of
// being re-entered for the first search.
DropHandleList* DropMgr::acquireHandlesForActor(Actor* actor) {
    mCriticalSectionB.lock();

    for (s32 i = 0; i < 32; ++i) {
        if (mEntries.mEntries[i].mLink.hasProcById(actor)) {
            mCriticalSectionB.unlock();
            return nullptr;
        }
    }

    for (s32 i = 0; i < 32; ++i) {
        Entry& entry = mEntries.mEntries[i];
        if (entry.mLink.hasProc())
            continue;

        entry.mLink.acquire(actor, false);
        // Free any nodes left over from the entry's previous user.
        if (!entry.mHandles.isEmpty())
            entry.mHandles.~DropHandleList();
        mCriticalSectionB.unlock();
        return &entry.mHandles;
    }

    mCriticalSectionB.unlock();
    return nullptr;
}

// NON_MATCHING: codegen only: the entry search loop is lowered as a pointer walk rather than
// recomputing each entry address from the index.
bool DropMgr::isReadyToCreateDrops(Actor* actor) {
    mCriticalSectionB.lock();

    for (s32 i = 0; i < 32; ++i) {
        Entry& entry = mEntries.mEntries[i];
        if (entry.mLink.hasProcById(actor)) {
            mCriticalSectionB.unlock();
            return entry.mHandles.hasNoPendingProcs();
        }
    }

    mCriticalSectionB.unlock();
    return true;
}

// NON_MATCHING: codegen only: the actor position components are loaded together and stored with
// paired stores, and the drop tables are zeroed after the position has been read.
bool DropMgr::createDropsWithHandles(Actor* actor) {
    uking::act::DropData* drop_data = actor->getDropData();
    if (drop_data && drop_data->isFlag1Set())
        return false;

    DropHandleList* handles = acquireHandlesForActor(actor);
    if (!handles)
        return false;

    drop_data = actor->getDropData();
    if (!drop_data)
        return true;

    const sead::Vector3f pos = actor->getMtx().getTranslation();
    uking::act::DropTable table{};
    uking::act::DropTable special_table{};
    drop_data->getTable(&table, &special_table, pos);
    createDropsWithTable(actor, handles, &table);
    createDropsWithTable(actor, handles, &special_table);
    return true;
}

// NON_MATCHING: the entry search loop is lowered as a pointer walk instead of a counted loop,
// and the two drop tables are zero-initialised with paired stores.
void DropMgr::createDrops(Actor* actor, s32 type) {
    uking::act::DropData* drop_data = actor->getDropData();
    if (drop_data && drop_data->isFlag1Set())
        return;

    if (actor->isWaitRevivalForDrop())
        return;

    actor->setRevivalFlagForDrop(true);

    mCriticalSectionB.lock();
    for (s32 i = 0; i < 32; ++i) {
        if (mEntries.mEntries[i].mLink.hasProcById(actor)) {
            mCriticalSectionB.unlock();
            mEntries.mEntries[i].mHandles.deleteProcs(actor, type & 1);
            mEntries.mEntries[i].mLink.reset();
            return;
        }
    }
    mCriticalSectionB.unlock();

    drop_data = actor->getDropData();
    if (!drop_data)
        return;

    const sead::Vector3f pos = actor->getMtx().getTranslation();
    uking::act::DropTable table{};
    uking::act::DropTable special_table{};
    drop_data->getTable(&table, &special_table, pos);
    createDropsWithTable(actor, nullptr, &table);
    createDropsWithTable(actor, nullptr, &special_table);
}

// NON_MATCHING: the table loop counter is kept wide instead of narrow, and a few locals are
// spilled and ordered differently.
void DropMgr::createDropsWithTable(Actor* actor, DropHandleList* handles,
                                   uking::act::DropTable* table) {
    const u32 num_tables = table->count;
    if (num_tables == 0)
        return;

    uking::act::DropTableEntry* entries = table->entries;
    for (u32 i = 0; i != num_tables; ++i) {
        const s16 num = entries[i].num;
        if (num == 0)
            return;
        if (num < 1)
            continue;

        const u8 approach_type = entries[i].approach_type;
        const u8 occurrence_speed_type = entries[i].occurrence_speed_type;
        const sead::SafeString& name = entries[i].name;

        for (s32 j = 0; j < num; ++j) {
            InstParamPack params;

            sead::Vector3f velocity;
            if (getDropVel(name, &velocity, actor, occurrence_speed_type)) {
                params->addTranslationVelocity(velocity);

                sead::Vector3f ang_velocity;
                if (getDropAngVel(&ang_velocity, actor, occurrence_speed_type, approach_type,
                                  &velocity))
                    params->addRotationVelocity(ang_velocity);
            }

            params->addDeleteDistanceSq(actor->getDeleteDistanceSq());
            ActorCreator::addAITreeParam(params, true, "IsDrop");
            if ((approach_type | 2) == 2)
                ActorCreator::addAITreeParam(params, true, "InitBoundBoxPosOffset");

            if (handles == nullptr) {
                sead::Matrix34f mtx;
                calculateDropPosition(&mtx, actor, approach_type);
                params->addMatrix(mtx);

                ActorCreator::instance()->requestCreateActor(name.cstr(),
                                                             BaseProcHeapMgr::instance()->getHeap(),
                                                             nullptr, &params, nullptr, 2);
            } else {
                mCriticalSectionA.lock();
                DropHandleList::Node* node = mFreeListHead;
                if (!node) {
                    mCriticalSectionA.unlock();
                    break;
                }
                mFreeListHead = node->next;
                mCriticalSectionA.unlock();

                new (node) DropHandleList::Node;
                handles->pushFront(node);
                node->createProc(name.cstr(), params, approach_type);
            }
        }
    }
}

// NON_MATCHING: codegen only: the two occurrence-speed branches are emitted in a different layout
// and one velocity component's address is not folded into its load; the frame also keeps one extra
// callee-saved float.
bool getDropVel(const sead::SafeString& name, sead::Vector3f* vel, Actor* actor, s32 type) {
    uking::act::DropData* drop_data = actor->getDropData();

    const res::GParamListObjectGlobal* global = nullptr;
    if (auto* global_param = GlobalParameter::instance())
        global = global_param->getGlobalParam();

    f32 random_scale;
    if (!drop_data->getDropVelocity(name, vel, &random_scale)) {
        if (type == 2) {
            random_scale = global->mDropItemVelRandomLarge.ref();
            vel->y = global->mDropItemVelYLarge.ref();
            vel->z = global->mDropItemVelXZLarge.ref();
        } else if (type == 1) {
            random_scale = global->mDropItemVelRandomSmall.ref();
            vel->y = global->mDropItemVelYSmall.ref();
            vel->z = global->mDropItemVelXZSmall.ref();
        } else {
            return false;
        }
    }

    vel->y += random_scale * sead::GlobalRandom::instance()->getF32();
    vel->z += random_scale * sead::GlobalRandom::instance()->getF32();

    f32 sin_angle;
    f32 cos_angle;
    sead::Mathf::sinCosIdx(&sin_angle, &cos_angle, sead::GlobalRandom::instance()->getU32());
    vel->x = vel->z * sin_angle;
    vel->z = vel->z * cos_angle;
    return true;
}

// NON_MATCHING: codegen only: the two angle-parameter branches are scheduled in a different order
// and the frame keeps one extra callee-saved float.
bool getDropAngVel(sead::Vector3f* ang_vel, Actor* actor, s32 occurrence_speed_type,
                   s32 approach_type, const sead::Vector3f* vel) {
    uking::act::DropData* drop_data = actor->getDropData();

    const res::GParamListObjectGlobal* global = nullptr;
    if (auto* global_param = GlobalParameter::instance())
        global = global_param->getGlobalParam();

    f32 base;
    f32 random_scale;
    if (!drop_data->getDropAngVelFromBomb(&base, &random_scale)) {
        if (occurrence_speed_type == 2) {
            random_scale = global->mDropItemAngVelRandomLarge.ref();
            base = global->mDropItemAngVelLarge.ref();
        } else if (occurrence_speed_type == 1) {
            random_scale = global->mDropItemAngVelRandomSmall.ref();
            base = global->mDropItemAngVelSmall.ref();
        } else {
            return false;
        }
    }

    if (approach_type == 2) {
        ang_vel->set(0.0f, 1.0f, 0.0f);
    } else {
        ang_vel->set(vel->z, 0.0f, -vel->x);
        ang_vel->normalize();
    }

    f32 angle = base + random_scale * sead::GlobalRandom::instance()->getF32();
    angle *= 0.017453292f;
    ang_vel->x *= angle;
    ang_vel->y *= angle;
    ang_vel->z *= angle;
    return true;
}

// NON_MATCHING: codegen only: the fixed-point sine/cosine rotation is scheduled differently, which
// shifts the branch layout.
void calculateDropPosition(sead::Matrix34f* mtx, Actor* actor, s32 approach_type) {
    if (approach_type == 1) {
        *mtx = actor->getMtx();
        return;
    }

    const u32 xr = sead::GlobalRandom::instance()->getU32();
    if (approach_type == 2) {
        makeRotationIdx(*mtx, 0, xr, 0);
    } else {
        makeRotationIdx(*mtx, xr, sead::GlobalRandom::instance()->getU32(),
                        sead::GlobalRandom::instance()->getU32());
    }

    if (actor->getRootAi()) {
        sead::Vector3f* ai_pos;
        if (actor->getRootAi()->getAITreeVariable2(&ai_pos, "ForceSetDropPos") &&
            actor->getDropData()->useForcedDropPos()) {
            mtx->m[0][3] = ai_pos->x;
            mtx->m[1][3] = ai_pos->y;
            mtx->m[2][3] = ai_pos->z;
            return;
        }
    }

    sead::Vector3f pos;
    actor->getWorldPos(&pos);
    mtx->m[0][3] = pos.x;
    mtx->m[1][3] = pos.y;
    mtx->m[2][3] = pos.z;
}

}  // namespace ksys::act
