#include "KingSystem/ActorSystem/actDropMgr.h"

#include "Game/Actor/actDropData.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"

namespace ksys::act {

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

}  // namespace ksys::act
