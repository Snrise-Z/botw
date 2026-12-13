#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// An entry in a drop table. The name is the internal name of the actor to create.
struct DropTableEntry {
    /* 0x00 */ s16 num;
    /* 0x02 */ u8 approach_type;
    /* 0x03 */ u8 occurrence_speed_type;
    /* 0x08 */ sead::SafeString name;
};
KSYS_CHECK_SIZE_NX150(DropTableEntry, 0x18);

/// A list of drop table entries.
struct DropTable {
    /* 0x00 */ s32 count;
    /* 0x08 */ DropTableEntry* entries;
};
KSYS_CHECK_SIZE_NX150(DropTable, 0x10);

/// Holds the drop tables for an actor. One instance is created per actor that can drop items.
class DropData {
    SEAD_RTTI_BASE(DropData)

public:
    virtual void clearFlags();
    virtual bool isHappy() const;
    virtual bool isFlag1Set() const;
    virtual bool m5() const;
    virtual bool getDropVelocity(const sead::SafeString& name, sead::Vector3f* out,
                                 f32* scale) const;
    virtual bool getDropAngVelFromBomb(f32* out1, f32* out2) const;
    virtual void preloadDropsMaybe();
    virtual void resetPreloadActorsMaybe();
    virtual void initFromActor(ksys::act::Actor* actor);
    virtual void getTable(DropTable* table, DropTable* special_table,
                          const sead::Vector3f& pos) const;
    virtual ~DropData();
};

}  // namespace uking::act
