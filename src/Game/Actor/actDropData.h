#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/actDropDataBase.h"
#include "Game/Actor/actDropTable.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class IDamageManager;
}  // namespace ksys::act

namespace ksys::res {
class Drop;
}  // namespace ksys::res

namespace uking::act {

/// Holds the drop tables for an actor. One instance is created per actor that can drop items.
///
/// The tables are looked up by name in the actor's Drop resource. Each table holds up to 16
/// entries; an entry stores the internal name of the actor to create and the number of copies to
/// create.
class DropData : public DropDataBase {
    SEAD_RTTI_OVERRIDE(DropData, DropDataBase)

public:
    /// The number of drop tables.
    static constexpr u32 cNumTables = 7;
    /// The maximum number of entries in one drop table.
    static constexpr s32 cNumEntries = 16;

    /// Drop flags. See setFlagsFromDamage() and init().
    enum Flag : u16 {
        /// Checked by DropMgr::createDrops(), which then does not create any drops.
        SuppressDrops = 0x0001,
        /// isHappy(): the drops use the "Happy" table as the special table.
        Happy = 0x0002,
        /// getFlags2() == 5: the drops use the "Burnout" table.
        Burnout = 0x0004,
        /// getFlags2() == 3: the drops use the "Iced" table.
        Iced = 0x0008,
        /// getFlags2() is 6 or 7: the drops use the "Electronic" table.
        Electronic = 0x0010,
        /// getReactionType() == 4: the drops use the bomb velocities.
        FromBomb = 0x0020,
        /// getFlags2() == 1: the drops use the "Boiled" table.
        Boiled = 0x0040,
        /// useForcedDropPos().
        ForceDropPos = 0x0080,
        /// At least one entry was added to the drop tables. See initActualTable().
        HasEntries = 0x0100,
        /// The drops use the rupee rabbit velocities.
        RupeeRabbit = 0x0200,
    };

    virtual void clearFlags();
    virtual bool isHappy() const;
    /// Whether DropMgr should not create any drops for this actor.
    virtual bool isDropSuppressed() const;
    virtual bool useForcedDropPos() const;
    virtual bool getDropVelocity(const sead::SafeString& name, sead::Vector3f* vel,
                                 f32* scale) const;
    virtual bool getDropAngVelFromBomb(f32* base, f32* random_scale) const;
    virtual bool preloadDropsMaybe(ksys::act::Actor* actor);
    virtual void resetPreloadActorsMaybe(ksys::act::Actor* actor);
    virtual void initFromActor(ksys::act::Actor* actor);
    virtual void getTable(DropTable* table, DropTable* special_table,
                          const sead::Vector3f& pos) const;
    virtual ~DropData();

    /// Updates the drop flags from the damage the actor has received.
    /// @param damage_mgr         The actor's damage manager
    /// @param skip_reaction_type Whether the reaction type flag should be left untouched
    void setFlagsFromDamage(ksys::act::IDamageManager* damage_mgr, bool skip_reaction_type);

    /// Initializes the drop tables from @a actor's Drop resource.
    void init(ksys::act::Actor* actor, const sead::SafeString& name);

    /// Deletes the drop data.
    void destroy();

    /// Drop-processing state. handleInstantKillDamageType28() stores 1 after the instant-kill
    /// drop handling has run; calcDamage() skips its drop handling while the state is 1 or 2.
    /* 0x08 */ u32 mDropState = 0;
    /// Drop conditions. EnemyRigidBodyDieBase::enter_ sets Flag::ForceDropPos so that the drops
    /// are created at the position stored in the "ForceSetDropPos" AI tree variable.
    /* 0x0c */ sead::BitFlag16 mFlags{};

    /// Returns the name of the actor dropped by the first entry of the first drop table.
    const sead::SafeString& getFirstDropName() const { return mTables[0][0].name; }

private:
    void initTable(const sead::SafeString& name, u32 index, const ksys::res::Drop* drop,
                   const sead::Vector3f& pos, s32 unused, const sead::SafeString& arrow_name);
    bool initActualTable(DropTableEntry* entries, const sead::SafeString& name,
                         const ksys::res::Drop* drop, const sead::Vector3f& pos);

    /// Bit mask of the drop tables that initTable() initialized successfully.
    /* 0x0e */ sead::BitFlag16 mTableMask{};
    /* 0x10 */ DropTableEntry mTables[cNumTables][cNumEntries];
};
KSYS_CHECK_SIZE_NX150(DropData, 0xa90);

}  // namespace uking::act
