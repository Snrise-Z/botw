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
#include "Havok/AI/Character/hkaiCharacter.h"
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
    virtual ~NavMeshCharacter();

    // The second parameter's type is inferred; the (still undecompiled) constructor ignores it.
    NavMeshCharacter(const sead::SafeString& name, hkaiWorld* world);
    void init(const NavMeshCharacterParam& param, sead::Heap* heap, HavokAI* havokAI);

    /// Asynchronously queries the nav mesh for the position closest to @a pos within @a radius,
    /// writing it to @a out when the query succeeds.
    NavMeshQueryResult queryNearestPosition(sead::Vector3f* out, const sead::Vector3f& pos,
                                            f32 radius);

    sead::Vector3f& getPosition() { return mPosition; }

    /// Direction of the last nav mesh search.
    sead::Vector3f& getSearchDirection() { return mSearchDirection; }

    /// Goal position of the last nav mesh search.
    const sead::Vector3f& getSearchGoalPos() const { return mSearchGoalPos; }

    /// Requests that the character start moving towards its goal.
    void requestMove();

    /// Stores the positions in [@a begin, @a end) as the character's movement targets.
    void setTargetPositions(sead::Vector3f** begin, sead::Vector3f** end);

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

    /// Sets the character's Havok position.
    void sub_7100F765E8(const sead::Vector3f& pos);
    /// Sets the direction used for the character's nav mesh searches.
    void setSearchDirection(const sead::Vector3f& dir);

    /// Sets the scale applied to the character's nav mesh searches.
    void setSearchRadiusScale(f32 scale) {
        mCS.lock();
        mSearchRadiusScale = scale;
        mFlags.fetchOr(0x10);
        mCS.unlock();
    }

    /// Sets the distance within which the character considers it has reached its goal.
    void setGoalDistanceTolerance(f32 tolerance);

    /// Sets the goal direction the character should steer towards. NaN values are ignored.
    void setGoalDir(const sead::Vector3f& dir) {
        if (dir.isNan())
            return;
        mCS.lock();
        mGoalDir = dir;
        mCS.unlock();
    }

    /// Resets the search goal, result and target positions.
    void resetSearchPositions() {
        mCS.lock();
        mSearchGoalPos.set(std::numeric_limits<f32>::quiet_NaN(),
                           std::numeric_limits<f32>::quiet_NaN(),
                           std::numeric_limits<f32>::quiet_NaN());
        mSearchResultPos.set(std::numeric_limits<f32>::quiet_NaN(),
                             std::numeric_limits<f32>::quiet_NaN(),
                             std::numeric_limits<f32>::quiet_NaN());
        mSearchTargetPos.set(std::numeric_limits<f32>::quiet_NaN(),
                             std::numeric_limits<f32>::quiet_NaN(),
                             std::numeric_limits<f32>::quiet_NaN());
        mCS.unlock();
    }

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

public:
    /// The Havok AI character that drives the actual movement.
    hkaiCharacter* mCharacter;  // 0x8

private:
    u8 _10[0x8];  // 0x10

public:
    /// The Havok AI system this character is registered with.
    HavokAI* mHavokAI;  // 0x18

private:
    u8 _20[0x194 - 0x20];             // 0x20
    sead::Vector3f mSearchGoalPos;    // 0x194
    sead::Vector3f mSearchResultPos;  // 0x1a0
    /// The position the character should move to, as resolved by the last nav mesh search.
    sead::Vector3f mSearchTargetPos;  // 0x1ac
    u8 _1b8[0x1db - 0x1b8];           // 0x1b8
    bool mSearchResultValid;          // 0x1db
    u8 _1dc[0x1e0 - 0x1dc];           // 0x1dc

public:
    /// Must be held while the character's state or position is read or written.
    mutable sead::CriticalSection mCS;  // 0x1e0

    /// Pending movement requests; each bit corresponds to one of the speed fields below.
    sead::Atomic<u32> mFlags;  // 0x220

private:
    u8 _224[0x23c - 0x224];           // 0x224
    sead::Vector3f mSearchDirection;  // 0x23c
    sead::Vector3f mPosition;         // 0x248
    u8 _254[0x284 - 0x254];           // 0x254
    sead::Vector3f mGoalDir;          // 0x284
    u8 _290[0x294 - 0x290];           // 0x290
    u8 mState;                        // 0x294
    u8 _295[0xf];                     // 0x295
    volatile u32 mNavMeshInfo;        // 0x2a4
    f32 mSearchRadius;                // 0x2a8
    f32 mSearchRadiusScale;           // 0x2ac
    u8 _2b0[0xc];                     // 0x2b0

public:
    /// Desired movement speed, applied when bit 10 of mFlags is processed.
    f32 mDesiredSpeed;  // 0x2bc
    /// Maximum movement speed, applied when bit 11 of mFlags is processed.
    f32 mMaxSpeed;  // 0x2c0

private:
    u8 _2c4[0x2cc - 0x2c4];  // 0x2c4
    f32 mSearchResultValue;  // 0x2cc
    u8 _2d0[0x2e8 - 0x2d0];  // 0x2d0
};
KSYS_CHECK_SIZE_NX150(NavMeshCharacter, 0x2e8);

}  // namespace ksys::phys
