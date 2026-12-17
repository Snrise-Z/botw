#include "Game/Actor/actDropData.h"

#include "Game/Actor/Damage/actDamageMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Map/mapActorPreLoadMgr.h"
#include "KingSystem/Map/mapMubinIter.h"
#include "KingSystem/Resource/Actor/resResourceDrop.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/World/worldManager.h"

namespace uking::act {

namespace {
/// Names of the drop tables, indexed by the flag that selects them.
const char* const sTableNames[DropData::cNumTables + 1] = {
    "Normal", "Burnout", "Iced", "Electronic", "Boiled", "Happy", "Rain", nullptr,
};
}  // namespace

void DropData::clearFlags() {
    mFlags.makeAllZero();
}

bool DropData::isHappy() const {
    return mFlags.isOn(Flag::Happy);
}

bool DropData::isDropSuppressed() const {
    return mFlags.isOn(SuppressDrops);
}

bool DropData::useForcedDropPos() const {
    return mFlags.isOn(Flag::ForceDropPos);
}

// NON_MATCHING: codegen only: the original selects between the two candidate flag words with
// conditional selects, while our build branches and stores the new flags on each path.
void DropData::setFlagsFromDamage(ksys::act::IDamageManager* damage_mgr_base,
                                  bool skip_reaction_type) {
    auto* damage_mgr = sead::DynamicCast<DamageMgr>(damage_mgr_base);
    if (!damage_mgr)
        return;

    const s32 damage = damage_mgr->getDamage();
    if (damage < 1)
        return;

    bool hit_by_stasis;
    if (damage_mgr->hasStasisDamageQueued())
        hit_by_stasis = damage_mgr->checkQueuedStasisDamageFlag(3);
    else
        hit_by_stasis = damage_mgr->checkDamageFlags(3);
    mFlags.change(Flag::Happy, hit_by_stasis);

    if (!skip_reaction_type)
        mFlags.change(Flag::FromBomb, damage_mgr->getReactionType() == 4);

    const u16 flags2 = damage_mgr->getFlags2();
    mFlags.change(Flag::Burnout, flags2 == 5);
    mFlags.change(Flag::Iced, flags2 == 3);
    mFlags.change(Flag::Electronic, (flags2 | 1) == 7);
    mFlags.change(Flag::Boiled, flags2 == 1);
}

// NON_MATCHING: codegen only: the original folds the offset of the last velocity parameter's value
// into the immediate of the base addition, while our build adds it to the parameter base first and
// then uses it as the load offset; the address that is loaded from is the same.
bool DropData::getDropVelocity(const sead::SafeString& name, sead::Vector3f* vel,
                               f32* scale) const {
    if (mFlags.isOn(Flag::FromBomb)) {
        const ksys::res::GParamListObjectGlobal* global = nullptr;
        if (auto* global_param = ksys::act::GlobalParameter::instance())
            global = global_param->getGlobalParam();
        *scale = global->mDropItemVelRandomFromBomb.ref();
        vel->x = 0;
        vel->y = global->mDropItemVelYFromBomb.ref();
        vel->z = global->mDropItemVelXZFromBomb.ref();
        return true;
    }

    if (mFlags.isOn(Flag::RupeeRabbit)) {
        const ksys::res::GParamListObjectGlobal* global = nullptr;
        if (auto* global_param = ksys::act::GlobalParameter::instance())
            global = global_param->getGlobalParam();
        *scale = global->mDropItemVelRandomRupeeRabbit.ref();
        vel->x = 0;
        vel->y = global->mDropItemVelYRupeeRabbit.ref();
        vel->z = global->mDropItemVelXZRupeeRabbit.ref();
        return true;
    }

    if (!ksys::act::hasTag(name, ksys::act::tags::Rupee))
        return false;

    const ksys::res::GParamListObjectGlobal* global = nullptr;
    if (auto* global_param = ksys::act::GlobalParameter::instance())
        global = global_param->getGlobalParam();

    *scale = global->mDropItemVelRandomItemRupeeOnly.ref();
    vel->x = 0;
    vel->y = global->mDropItemVelYItemRupeeOnly.ref();
    vel->z = global->mDropItemVelXZItemRupeeOnly.ref();
    return true;
}

bool DropData::getDropAngVelFromBomb(f32* base, f32* random_scale) const {
    if (mFlags.isOff(Flag::FromBomb))
        return false;

    const ksys::res::GParamListObjectGlobal* global = nullptr;
    if (auto* global_param = ksys::act::GlobalParameter::instance())
        global = global_param->getGlobalParam();

    *base = global->mDropItemAngVelFromBomb.ref();
    *random_scale = global->mDropItemAngVelRandomFromBomb.ref();
    return true;
}

// NON_MATCHING: codegen only: the base name and the table name are kept in different stack slots
// and the string appends are scheduled differently; the frame is sixteen bytes smaller.
void DropData::initTable(const sead::SafeString& name, u32 index, const ksys::res::Drop* drop,
                         const sead::Vector3f& pos, s32 /*unused*/,
                         const sead::SafeString& arrow_name) {
    const u32 table_index = index < cNumTables ? index : 0;
    DropTableEntry* entries = mTables[table_index];
    for (s32 i = 0; i < cNumEntries; ++i)
        entries[i].num = 0;

    sead::FixedSafeString<128> buf;
    if (index == 0) {
        // The first table is named after the drop table itself.
        buf = name;
    } else {
        // The other tables only exist for actors that are not arrows, unless they are the
        // "Happy" and "Rain" tables, which are always initialized.
        if (index != 5 && index != 6 && !arrow_name.isEmpty())
            return;

        const char* table_name = sTableNames[table_index];
        if (name == "Normal")
            buf = table_name;
        else
            buf.format("%s_%s", name.cstr(), table_name);
    }

    // Tables are looked up as "<name>", "<name>2", ... until one cannot be found.
    const s32 length = buf.calcLength();
    for (s32 i = 1; i < 10; ++i) {
        if (!initActualTable(entries, buf, drop, pos))
            return;

        mTableMask.setBit(index);
        buf.trim(length);
        buf.appendWithFormat("%d", i + 1);
    }
}

// NON_MATCHING: codegen only: the empty string pointer and the table index are rematerialized
// inside the entry loop instead of being kept in registers, which shifts the stack layout.
bool DropData::initActualTable(DropTableEntry* entries, const sead::SafeString& name,
                               const ksys::res::Drop* drop, const sead::Vector3f& pos) {
    const s32 table_index = drop->findTableIndex(name);
    if (table_index == -1)
        return false;

    const s32 repeat_num = drop->getRepeatNum(table_index);
    const s32 approach_type = drop->getApproachType(table_index);
    const s32 occurrence_speed_type = drop->getOccurrenceSpeedType(table_index);

    for (s32 i = 0; i < repeat_num; ++i) {
        sead::SafeString actor_name;
        ksys::eco::getEcosystemActorName(&actor_name, drop->getRandomDropFromTable(table_index),
                                         pos);
        if (actor_name.isEmpty())
            continue;

        bool added = false;
        for (s32 j = 0; j < cNumEntries; ++j) {
            DropTableEntry& entry = entries[j];
            if (entry.num == 0) {
                entry.num = 1;
                entry.name = actor_name;
                entry.approach_type = approach_type;
                entry.occurrence_speed_type = occurrence_speed_type;
                added = true;
                break;
            }
            if (entry.name == actor_name && entry.approach_type == approach_type &&
                entry.occurrence_speed_type == occurrence_speed_type) {
                ++entry.num;
                added = true;
                break;
            }
        }

        if (added)
            mFlags.set(Flag::HasEntries);
    }

    return true;
}

// NON_MATCHING: codegen only: the string temporaries are spilled to different stack slots and the
// empty string pointer is materialized per call instead of once.
void DropData::initFromActor(ksys::act::Actor* actor) {
    sead::SafeString drop_actor_name;
    if (!actor->getRootAi() ||
        !actor->getRootAi()->getMapUnitParam(&drop_actor_name, "DropActor")) {
        const char* value = nullptr;
        if (actor->getMapObjIter().tryGetParamStringByKey(&value, "DropActor"))
            drop_actor_name = sead::SafeString(value);
        else
            drop_actor_name = sead::SafeString::cEmptyString;
    }

    init(actor, drop_actor_name);
}

// NON_MATCHING: codegen only: the string temporaries and the table name are kept in different
// stack slots, and the vector loads are scheduled around the branch differently.
void DropData::init(ksys::act::Actor* actor, const sead::SafeString& name) {
    mFlags.reset(Flag::HasEntries);

    const ksys::res::Drop* drop = actor->getParam()->getRes().mDropTable;
    ksys::act::ai::RootAi* root_ai = actor->getRootAi();

    if (!name.isEmpty()) {
        // The actor has its own drop table; no state tables are used.
        mTableMask.setDirect(1);
        for (u32 i = 0; i < cNumTables; ++i) {
            for (s32 j = 0; j < cNumEntries; ++j)
                mTables[i][j].num = 0;
        }

        const sead::Vector3f pos = actor->getMtx().getTranslation();
        sead::SafeString actor_name;
        ksys::eco::getEcosystemActorName(&actor_name, name, pos);
        if (actor_name.isEmpty())
            return;

        DropTableEntry& entry = mTables[0][0];
        entry.name = actor_name;
        entry.num = 1;
        entry.approach_type = 2;
        entry.occurrence_speed_type = 0;
        return;
    }

    sead::SafeString table_name;
    sead::SafeString arrow_name;
    if (!root_ai || !root_ai->getMapUnitParam(&table_name, "DropTable")) {
        const char* value = nullptr;
        if (actor->getMapObjIter().tryGetParamStringByKey(&value, "DropTable"))
            table_name = sead::SafeString(value);
        else
            table_name = sead::SafeString::cEmptyString;
    }

    if (table_name == "Normal") {
        // Arrows use the drop table of the arrow actor they have been turned into.
        if (!root_ai || !root_ai->getMapUnitParam(&arrow_name, "ArrowName"))
            table_name = "Normal";
        else if (drop->findTableIndex(arrow_name) >= 0)
            table_name = arrow_name;
        else {
            table_name = "Normal";
            arrow_name = "";
        }
    }

    const sead::Vector3f pos = actor->getMtx().getTranslation();
    mTableMask.makeAllZero();
    for (u32 i = 0; i < cNumTables; ++i)
        initTable(table_name, i, drop, pos, 0, arrow_name);
}

void DropData::destroy() {
    delete this;
}

// NON_MATCHING: codegen only: the logic is complete, but our build strength-reduces the entry
// addressing to running pointers while the original recomputes the entry address (multiply-add)
// on every iteration, which costs a few extra instructions and a few extra bytes. The pragma is
// needed because clang 4 otherwise fully unrolls the 16 entry loop.
bool DropData::preloadDropsMaybe(ksys::act::Actor* actor) {
    if (mFlags.isOff(Flag::HasEntries))
        return false;

    auto* mgr = ksys::map::ActorPreLoadMgr::instance();
    auto* request = mgr->allocRequest(actor);
    if (!request)
        return false;

    sead::Vector3f home_pos;
    actor->getHomePos(&home_pos);

    // The entries of a table are contiguous and the first empty one ends the table.
#pragma clang loop unroll(disable)
    for (u32 i = 0; i < cNumTables; ++i) {
        for (u32 j = 0; j < cNumEntries; ++j) {
            const DropTableEntry& entry = mTables[i][j];
            if (entry.num < 1)
                break;
            mgr->preloadActorMaybe(request, entry.name);
        }
    }

    return true;
}

void DropData::resetPreloadActorsMaybe(ksys::act::Actor* actor) {
    ksys::map::ActorPreLoadMgr::instance()->resetRequest(actor);
}

// NON_MATCHING: codegen only: the entry array address and the entry count constant are computed in
// the opposite order relative to each other, so the stores are scheduled differently.
void DropData::getTable(DropTable* table, DropTable* special_table,
                        const sead::Vector3f& pos) const {
    s32 index = 0;
    if (mFlags.isOn(Flag::Burnout))
        index = 1;
    else if (mFlags.isOn(Flag::Iced))
        index = 2;
    else if (mFlags.isOn(Flag::Electronic))
        index = 3;
    else if (mFlags.isOn(Flag::Boiled))
        index = 4;
    else if (mTableMask.isOnBit(6) && ksys::world::Manager::instance()->isRaining(pos))
        index = 6;
    else if (isHappy()) {
        // Happy actors get an additional set of drops.
        special_table->count = cNumEntries;
        special_table->entries = const_cast<DropTableEntry*>(mTables[5]);
    }

    // Fall back to the Normal table if the selected one was not initialized.
    if (mTableMask.isOffBit(index))
        index = 0;

    table->count = cNumEntries;
    table->entries = const_cast<DropTableEntry*>(mTables[index]);
}

DropData::~DropData() = default;

}  // namespace uking::act
