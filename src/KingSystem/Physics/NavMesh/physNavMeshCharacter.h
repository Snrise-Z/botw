#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <limits>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Physics/NavMesh/physNavMeshQueryResult.h"
#include "KingSystem/Utils/Types.h"

class hkaiWorld;

namespace ksys::phys {

class HavokAI;
struct NavMeshCharacterParam;

SEAD_ENUM(NavMeshCharacterType, Player, Horse, Enemy, Guardian, NPC, NPCGoron, NPCSwimmer,
          NPCGerudoPassable, Fish, Animal, SmallAnimal, DomesticAnimal, PoorSwimmer, GoodSwimmer,
          IceSwimmer, FireEnemy, WolfLink, GiantEnemy, GiantSwimmer, TallEnemy, Lynel)

bool navMeshCharacterTypeFromText(NavMeshCharacterType& value, const sead::SafeString& text);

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

    /// Clears the result of the last nav mesh query and resets the search state.
    void resetSearchResult() {
        mCS.lock();
        mFlags.fetchOr(0x10000);
        mFlags.fetchAnd(0xffdfefff);
        mState = 0;
        mSearchGoalPos.set(std::numeric_limits<f32>::quiet_NaN(),
                           std::numeric_limits<f32>::quiet_NaN(),
                           std::numeric_limits<f32>::quiet_NaN());
        mSearchResultPos.set(std::numeric_limits<f32>::quiet_NaN(),
                             std::numeric_limits<f32>::quiet_NaN(),
                             std::numeric_limits<f32>::quiet_NaN());
        mSearchDirection.set(0.0f, 0.0f, 0.0f);
        mSearchResultValue = 0.0f;
        mSearchResultValid = false;
        mCS.unlock();
    }

private:
    // TODO: name the remaining fields once NavMeshCharacter is decompiled.
    u8 _0[0x194];                     // 0x0
    sead::Vector3f mSearchGoalPos;    // 0x194
    sead::Vector3f mSearchResultPos;  // 0x1a0
    u8 _1ac[0x1db - 0x1ac];           // 0x1ac
    bool mSearchResultValid;          // 0x1db
    u8 _1dc[0x1e0 - 0x1dc];           // 0x1dc

public:
    /// Must be held while the character's state or position is read or written.
    mutable sead::CriticalSection mCS;  // 0x1e0

private:
    sead::Atomic<u32> mFlags;         // 0x220
    u8 _224[0x23c - 0x224];           // 0x224
    sead::Vector3f mSearchDirection;  // 0x23c
    sead::Vector3f mPosition;         // 0x248
    u8 _254[0x40];                    // 0x254
    u8 mState;                        // 0x294
    u8 _295[0xf];                     // 0x295
    volatile u32 mNavMeshInfo;        // 0x2a4
    f32 mSearchRadius;                // 0x2a8
    f32 mSearchRadiusScale;           // 0x2ac
    u8 _2b0[0x2cc - 0x2b0];           // 0x2b0
    f32 mSearchResultValue;           // 0x2cc
    u8 _2d0[0x2e8 - 0x2d0];           // 0x2d0
};
KSYS_CHECK_SIZE_NX150(NavMeshCharacter, 0x2e8);

}  // namespace ksys::phys
