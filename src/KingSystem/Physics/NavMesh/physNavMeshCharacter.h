#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <math/seadVector.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

class hkaiWorld;

namespace ksys::phys {

class HavokAI;
struct NavMeshCharacterParam;

SEAD_ENUM(NavMeshCharacterType, Player, Horse, Enemy, Guardian, NPC, NPCGoron, NPCSwimmer,
          NPCGerudoPassable, Fish, Animal, SmallAnimal, DomesticAnimal, PoorSwimmer, GoodSwimmer,
          IceSwimmer, FireEnemy, WolfLink, GiantEnemy, GiantSwimmer, TallEnemy, Lynel)

bool navMeshCharacterTypeFromText(NavMeshCharacterType& value, const sead::SafeString& text);

/// The asynchronous result of a nav mesh query. The query itself is still undecompiled, so only
/// the interface used by callers is modelled.
class NavMeshQueryResult {
public:
    /// Returns whether the query completed and produced a result.
    bool isValid() const;
    ~NavMeshQueryResult();

private:
    void* _0{};   // 0x0
    s32 _8;       // 0x8
    u8 _c[0x4];   // 0xc
    void* _10{};  // 0x10
};
KSYS_CHECK_SIZE_NX150(NavMeshQueryResult, 0x18);

/// Partial definition. Only the members used by decompiled code so far are modelled; the class
/// itself and its remaining fields are still undecompiled.
class NavMeshCharacter {
public:
    // The second parameter's type is inferred; the (still undecompiled) constructor ignores it.
    NavMeshCharacter(const sead::SafeString& name, hkaiWorld* world);
    void init(const NavMeshCharacterParam& param, sead::Heap* heap, HavokAI* havokAI);

    /// Asynchronously queries the nav mesh for the position closest to @a pos within @a radius,
    /// writing it to @a out when the query succeeds.
    NavMeshQueryResult queryNearestPosition(sead::Vector3f* out, const sead::Vector3f& pos,
                                            f32 radius);

    sead::Vector3f& getPosition() { return mPosition; }

    /// Returns the character's state while holding the lock.
    /// The meaning of the state values has not been decompiled yet.
    u8 getState() const {
        mCS.lock();
        const u8 state = mState;
        mCS.unlock();
        return state;
    }

    /// The low 16 bits hold the id of the nav mesh data queried for the current ground.
    u32 getNavMeshInfo() const { return mNavMeshInfo; }

    f32 getSearchRadius() const { return mSearchRadius; }
    f32 getSearchRadiusScale() const { return mSearchRadiusScale; }

private:
    // TODO: name the remaining fields once NavMeshCharacter is decompiled.
    u8 _0[0x1e0];  // 0x0

public:
    /// Must be held while the character's state or position is read or written.
    mutable sead::CriticalSection mCS;  // 0x1e0

private:
    u8 _220[0x28];              // 0x220
    sead::Vector3f mPosition;   // 0x248
    u8 _254[0x40];              // 0x254
    u8 mState;                  // 0x294
    u8 _295[0xf];               // 0x295
    volatile u32 mNavMeshInfo;  // 0x2a4
    f32 mSearchRadius;          // 0x2a8
    f32 mSearchRadiusScale;     // 0x2ac
    u8 _2b0[0x38];              // 0x2b0
};
KSYS_CHECK_SIZE_NX150(NavMeshCharacter, 0x2e8);

}  // namespace ksys::phys
