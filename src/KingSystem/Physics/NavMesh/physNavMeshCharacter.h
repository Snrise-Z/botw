#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjList.h>
#include <container/seadSafeArray.h>
#include <heap/seadHeap.h>
#include <limits>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "Havok/AI/Character/hkaiCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshFaceFilter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryResult.h"
#include "KingSystem/Utils/Types.h"

class hkaiWorld;

namespace ksys::phys {

class HavokAI;
struct NavMeshCharacterParam;
class SafePosQueryBase;

/// Looks up the value used to decide whether a nav mesh face for the character type
/// @a character_type on the nav mesh of type @a nav_mesh_type is acceptable.
/// The body (0x7100f74fd8) has not been decompiled yet; only its signature is known.
f32 getNavMeshFaceValueMaybe(u8 character_type, u16 nav_mesh_type);

/// Returns the type of the nav mesh face @a face. The body (0x7100f7eee4) has not been
/// decompiled yet; only its signature is known.
s32 getNavMeshFaceType(void* face);

/// Writes the centroid of the nav mesh face @a face to @a out and returns whether it was computed.
/// The body (0x7100f7eb60) has not been decompiled yet; only its signature is known.
bool getNavMeshFaceCentroid(void* face, sead::Vector3f* out);

/// Returns the area of the face and optionally writes its normal (0x7100f7ed6c).
f32 getNavMeshFaceArea(const NavMeshQueryResult* face, sead::Vector3f* normal);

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

    /// Like queryNearestPosition, but checks the character's face filter and searches for a
    /// traversable alternative if the nearest face is rejected (0x7100f760f0).
    NavMeshQueryResult queryNearestTraversablePosition(sead::Vector3f* out,
                                                       const sead::Vector3f& pos, f32 radius);

    /// The direction the character is currently moving along.
    sead::Vector3f& getMoveDir() { return mMoveDir; }

    /// Direction of the last nav mesh search.
    sead::Vector3f& getSearchDirection() { return mSearchDirection; }

    /// Goal position of the last nav mesh search.
    const sead::Vector3f& getSearchGoalPos() const { return mSearchGoalPos; }

    /// Result position of the last nav mesh search.
    const sead::Vector3f& getSearchResultPos() const { return mSearchResultPos; }

    /// Requests that the character start moving towards its goal.
    void requestMove();

    /// Submits the nav mesh query request stored on the character, if any.
    void submitQuery();
    /// Releases the nav mesh query request stored on the character, if any.
    void releaseQuery();

    /// Stores the positions in [@a begin, @a end) as the character's movement targets.
    void setTargetPositions(sead::Vector3f** begin, sead::Vector3f** end);

    /// Stores the positions in [@a begin, @a end) of a list of candidate positions as the
    /// character's movement targets.
    /// The body (0x7100394884) has not been decompiled yet; only its signature is known.
    void setTargetPositions(sead::ObjList<sead::Vector3f>::iterator begin,
                            sead::ObjList<sead::Vector3f>::iterator end);

    /// Stores the valid candidates in the supplied array range (0x71003f76a0).
    void setTargetPositions(sead::SafeArray<sead::Vector3f, 8>::iterator begin,
                            sead::SafeArray<sead::Vector3f, 8>::iterator end);

    /// Returns the character's state while holding the lock.
    /// The meaning of the state values has not been decompiled yet.
    u8 getState() const {
        mCS.lock();
        const u8 state = mState;
        mCS.unlock();
        return state;
    }

    /// Returns the failure type of the last nav mesh path search while holding the lock.
    u8 getFailureType() const {
        mCS.lock();
        const u8 type = mFailureType;
        mCS.unlock();
        return type;
    }

    /// Returns the value of the last nav mesh path search while holding the lock.
    f32 getSearchResultValue() const {
        mCS.lock();
        const f32 value = mSearchResultValue;
        mCS.unlock();
        return value;
    }

    /// The low 16 bits hold the id of the nav mesh data queried for the current ground.
    u32 getNavMeshInfo() const { return mNavMeshInfo; }

    f32 getSearchRadius() const { return mSearchRadius; }
    f32 getSearchRadiusScale() const { return mSearchRadiusScale; }

    /// Sets the position of the character. The position is applied to the underlying Havok AI
    /// character the next time the pending requests are processed.
    void setPosition(const sead::Vector3f& pos);
    /// Sets the direction used for the character's nav mesh searches.
    void setSearchDirection(const sead::Vector3f& dir);

    /// Sets the goal position the character should move to and requests a move.
    /// The body (0x7100f75f8c) has not been decompiled yet; only its signature is known.
    void setGoalPos(const sead::Vector3f& pos);

    /// Replaces the character's nav mesh target with @a target.
    /// The body (0x7100f7d1b4) has not been decompiled yet; only its signature is known.
    void setTarget(NavMeshCharacter* target);

    /// Appends @a target to the character's nav mesh target list and returns its index, or -1
    /// when the list is already full.
    /// The body (0x7100f7d1cc) has not been decompiled yet; only its signature is known.
    s32 addTarget(NavMeshCharacter* target);

    /// Replaces the nav mesh target at @a idx with @a target.
    /// The body (0x7100f7d298) has not been decompiled yet; only its signature is known.
    void setTargetAt(s32 idx, NavMeshCharacter* target);

    /// Pops the last target if the target list is nonempty (0x7100f7d2c8).
    void popTarget();

    /// Removes the target at @a idx only if it is still the last entry (0x7100f7d308).
    void removeLastTarget(s32 idx);

    /// Clears the character's nav mesh targets.
    /// The body (0x7100f7d350) has not been decompiled yet; only its signature is known.
    void clearTargets();

    /// Sets the character's pending-request flag that records a new goal position.
    /// The body (0x7100f76790) has not been decompiled yet; only its signature is known.
    void setGoalPosFlag();

    /// Sets the scale applied to the character's nav mesh searches.
    void setSearchRadiusScale(f32 scale) {
        mCS.lock();
        mSearchRadiusScale = scale;
        mFlags.fetchOr(0x10);
        mCS.unlock();
    }

    /// Sets the distance from the goal at which the character considers the goal reached.
    void setGoalDistance(f32 distance);
    /// Sets the distance within which the character considers it has reached its goal.
    void setGoalDistanceTolerance(f32 tolerance);

    void setPathOptimizationDistance(f32 distance) { mPathOptimizationDistance = distance; }

    /// Sets the goal direction the character should steer towards. NaN values are ignored.
    void setGoalDir(const sead::Vector3f& dir) {
        if (dir.isNan())
            return;
        mCS.lock();
        mGoalDir = dir;
        mCS.unlock();
    }

    /// Sets the velocity the character should move with and requests that it be applied.
    /// NaN values are ignored.
    void setDesiredVelocity(const sead::Vector3f& velocity);
    /// Clears the velocity requested by setDesiredVelocity and restores the goal-based movement.
    void clearDesiredVelocity();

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
    u8 _20[0x58 - 0x20];  // 0x20

public:
    /// Optional object that filters the nav mesh faces the character may use; may be null.
    NavMeshFaceFilter* mFaceFilter = nullptr;  // 0x58

    u8 _60[0x194 - 0x60];             // 0x60
    sead::Vector3f mSearchGoalPos;    // 0x194
    sead::Vector3f mSearchResultPos;  // 0x1a0
    /// The position the character should move to, as resolved by the last nav mesh search.
    sead::Vector3f mSearchTargetPos;  // 0x1ac
    /// The velocity the character should move with, set by setDesiredVelocity.
    sead::Vector3f mDesiredVelocity;  // 0x1b8
    u8 _1c4[0x1d8 - 0x1c4];           // 0x1c4
    /// The type of the animal the character belongs to.
    u8 mCharacterType;        // 0x1d8
    u8 _1d9[0x1db - 0x1d9];   // 0x1d9
    bool mSearchResultValid;  // 0x1db
    u8 _1dc[0x1e0 - 0x1dc];   // 0x1dc

public:
    /// Must be held while the character's state or position is read or written.
    mutable sead::CriticalSection mCS;  // 0x1e0

    /// Pending requests; a set bit marks a field that was modified and still has to be applied
    /// to the Havok character. Bits 10 and 11 correspond to the speed fields below.
    sead::Atomic<u32> mFlags;  // 0x220

public:
    u8 _224[0x23c - 0x224];           // 0x224
    sead::Vector3f mSearchDirection;  // 0x23c
    /// Direction the character should move along, updated by the steering logic.
    sead::Vector3f mMoveDir;  // 0x248
    /// Position of the character in the physics world.
    sead::Vector3f mPosition;  // 0x254
    /// Current movement direction, read from the character controller; used as the direction of
    /// nav mesh queries and as the reference when turning.
    sead::Vector3f mCurrentDir;  // 0x260
    u8 _26c[0x284 - 0x26c];      // 0x26c
    sead::Vector3f mGoalDir;     // 0x284
    u8 _290[0x294 - 0x290];      // 0x290
    u8 mState;                   // 0x294
    u8 _295;                     // 0x295
    /// The type of the failure that made the character enter the failed state.
    u8 mFailureType;  // 0x296
    u8 _297;          // 0x297
    /// The position on the nav mesh the character is currently on. The Y coordinate is the
    /// height of the nav mesh surface below the character.
    sead::Vector3f mNavMeshPos;  // 0x298
    volatile u32 mNavMeshInfo;   // 0x2a4
    f32 mSearchRadius;           // 0x2a8
    f32 mSearchRadiusScale;      // 0x2ac
    u8 _2b0[0xc];                // 0x2b0

public:
    /// Desired movement speed, applied when bit 10 of mFlags is processed.
    f32 mDesiredSpeed;  // 0x2bc
    /// Maximum movement speed, applied when bit 11 of mFlags is processed.
    f32 mMaxSpeed;  // 0x2c0

private:
    u8 _2c4[0x2cc - 0x2c4];  // 0x2c4
    f32 mSearchResultValue;  // 0x2cc

    f32 mPathOptimizationDistance = std::numeric_limits<f32>::infinity();  // 0x2d0
    f32 mDistOnFailure = 0.0f;                                             // 0x2d4
    f32 mForwardProbeDistance = 0.0f;                                      // 0x2d8
    f32 mForwardProbeRadius = 0.0f;                                        // 0x2dc

public:
    /// The nav mesh query request that is currently queued for the character, if any.
    SafePosQueryBase* mQueryRequest = nullptr;  // 0x2e0
};
KSYS_CHECK_SIZE_NX150(NavMeshCharacter, 0x2e8);

}  // namespace ksys::phys
