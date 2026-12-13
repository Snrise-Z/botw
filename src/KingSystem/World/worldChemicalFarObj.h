#pragma once

#include "KingSystem/Chemical/chmObjectSet.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldChemicalUserTag.h"

namespace ksys {

namespace map {
class Object;
}

namespace phys {
class RigidBody;
}

namespace world {

class ActorWorldInfo;

/// A far chemical object. It owns the physics body and world info for one actor's chemical state.
/// The region from 0x98 to 0xa7 holds the vtables of two secondary base subobjects that are not
/// modelled yet.
class ChemicalFarObj {
public:
    virtual ~ChemicalFarObj();

private:
    u32 mGeneration;                // 0x08
    u32 _0c;                        // 0x0c
    chm::ObjectSet mObjectSet;      // 0x10
    u8 _98[0x10];                   // 0x98
    u32 mIndex;                     // 0xa8
    u32 _ac;                        // 0xac
    map::Object* mMapObject;        // 0xb0
    phys::RigidBody* mRigidBody;    // 0xb8
    ChemicalUserTag mUserTag;       // 0xc0
    chm::ObjectSet* mObjectSetPtr;  // 0xc8
    ActorWorldInfo* mWorldInfo;     // 0xd0
    u8 mIsBurning;                  // 0xd8
    u8 mIsBurnt;                    // 0xd9
    u8 mIsActive;                   // 0xda
    u8 _db[5];                      // 0xdb
};
KSYS_CHECK_SIZE_NX150(ChemicalFarObj, 0xe0);

}  // namespace world
}  // namespace ksys
