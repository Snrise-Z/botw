#include "KingSystem/Map/mapRailMover.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapDebug.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapRouteRailMover.h"

namespace ksys::map {

static Rail* const* getRailLinks(const Object* object) {
    return static_cast<Rail* const*>(object->getRails_0());
}

Rail* findLinkedRail(const act::Actor* actor, s32 index) {
    const auto* object = actor->getMapObject();
    if (!object || !getRailLinks(object))
        return nullptr;
    return getRailLinks(object)[index];
}

Rail* findLinkedRail(const act::Actor* actor, const sead::SafeString& name) {
    const auto* object = actor->getMapObject();
    if (!object || !getRailLinks(object))
        return nullptr;
    for (s32 i = 0; getRailLinks(object)[i]; ++i) {
        const char* unique_name = getRailLinks(object)[i]->getUniqueName();
        if (unique_name && name == unique_name)
            return getRailLinks(object)[i];
    }
    return nullptr;
}

static const char* getPointStringParam(const Rail& rail, s32 idx, const char* key) {
    const char* value = &sead::SafeString::cNullChar;
    const auto* point = rail.getPoint(idx);
    if (point && point->getIter().isValid())
        point->getIter().tryGetParamStringByKey(&value, key);
    return value;
}

const char* Rail::getPointWaitASKeyName(s32 idx) const {
    return getPointStringParam(*this, idx, "WaitASKeyName");
}

const char* Rail::getPointMoveASKeyName(s32 idx) const {
    return getPointStringParam(*this, idx, "MoveASKeyName");
}

const char* Rail::getPointOnFlagName(s32 idx) const {
    return getPointStringParam(*this, idx, "OnFlagName");
}

const char* Rail::getPointOffFlagName(s32 idx) const {
    return getPointStringParam(*this, idx, "OffFlagName");
}

bool Rail::shouldAdjustPosAndDirToPoint(s32 idx) const {
    bool adjust = false;
    const auto* point = getPoint(idx);
    if (point && point->getIter().isValid())
        point->getIter().tryGetParamBoolByKey(&adjust, "IsAdjustPosAndDirToPoint");
    return adjust;
}

static f32 getPointParam(const Rail& rail, s32 idx, const char* key) {
    f32 value = 0.0f;
    const auto* point = rail.getPoint(idx);
    if (point && point->getIter().isValid())
        point->getIter().tryGetParamFloatByKey(&value, key);
    return value;
}

f32 Rail::getPointWaitFrame(s32 idx) const {
    return getPointParam(*this, idx, "WaitFrame");
}

f32 Rail::getPointMoveSpeed(s32 idx) const {
    return getPointParam(*this, idx, "MoveSpeed");
}

// NON_MATCHING: The reverse flag and minimum distance are saved in the opposite order.
f32 Rail::getNearestProgress(const sead::Vector3f& pos, f32 step, f32 min_distance,
                             bool reverse) const {
    const f32 limit = isClosed() ? getNumPoints() - 0.01f : getNumPoints() - 1;
    constexpr f32 interval = 0.2f;
    f32 nearest = 0.0f;
    f32 best_distance = 10000.0f;
    for (s32 i = 0; i < getNumPoints(); ++i) {
        for (s32 j = 0; j < 5; ++j) {
            const f32 progress = i + j * interval;
            if (progress > limit)
                break;
            const f32 distance = (pos - calcTranslate(progress)).length();
            if (distance < best_distance) {
                nearest = progress;
                best_distance = distance;
            }
        }
    }

    const auto offset = calcTranslate(nearest) - pos;
    f32 next;
    if (reverse) {
        next = nearest - interval;
        if (next < 0.0f)
            next = isClosed() ? limit + next : 0.0f;
    } else {
        next = nearest + interval;
        if (next > limit)
            next = isClosed() ? next - limit : nearest;
    }
    const auto dir = calcTranslate(next) - calcTranslate(nearest);
    if (dir.isNan() || dir == sead::Vector3f(0.0f, 0.0f, 0.0f))
        return nearest;
    if (offset.dot(dir) < 0.0f || best_distance < min_distance)
        return next;
    return nearest;
}

s32 RailConnectablePoint::getIndexInRail() const {
    const auto* rail = getJunctionRail();
    const s32 count = rail->getNumPoints();
    for (s32 i = 0; i < count; ++i) {
        if (rail->getPoint(i) == this)
            return i;
    }
    return -1;
}

RailMover::RailState::RailState(const RailState& other)
    : position(other.position), tangent(other.tangent), progress(other.progress), rail(other.rail) {
}

void RailMover::RailState::copyFrom(const RailState& other) {
    progress = other.progress;
    rail = other.rail;
    position = other.position;
    tangent = other.tangent;
}

const sead::Vector3f& RailMover::RailState::getPosition() const {
    return position;
}

RailConnectable* RailMover::RailState::getConnectableRail() const {
    if (!rail || !rail->isConnectable())
        return nullptr;
    return static_cast<RailConnectable*>(rail);
}

// NON_MATCHING: The wrapped progress is stored before reloading the rail pointer.
void RailMover::RailState::clampProgress() {
    if (!rail)
        return;
    if (progress <= 0.0f) {
        progress = 0.0f;
        return;
    }

    if (rail->isClosed()) {
        const s32 count = rail->getNumPoints();
        if (count <= 0) {
            setProgress(0.0f);
        } else if (progress >= count) {
            do {
                progress -= count;
            } while (progress >= count);
            setProgress(progress);
        }
    } else {
        const s32 count = rail->getNumPoints();
        if (count <= 0)
            setProgress(0.0f);
        else if (progress > count - 1)
            setProgress(count - 1);
    }
}

void RailMover::RailState::getAdjacentPoints(const RailPoint** previous,
                                             const RailPoint** next) const {
    *next = nullptr;
    const Rail* owner = rail;
    s32 index = s32(progress);
    if (index < 0) {
        *previous = nullptr;
    } else {
        if (index == 0 && owner->isClosed())
            index = owner->getNumPoints();
        *previous = index == 0 ? nullptr : owner->getPoint(index - 1);
    }

    index = s32(progress);
    const Rail* current = rail;
    s32 next_index = -1;
    if (index >= 0 && index < current->getNumPoints() - 1)
        next_index = index + 1;
    else if (index >= 0 && current->isClosed())
        next_index = 0;
    *next = next_index < 0 ? nullptr : owner->getPoint(next_index);
}

// NON_MATCHING: For a backward step from an integer progress, the compiler tests
// the index before decrementing it instead of testing the decremented index.
f32 RailMover::RailState::advanceSegment(f32 distance, s32 direction, sead::BitFlag32* flags,
                                         bool mark_end) {
    sead::BitFlag32 local_flags;
    if (!flags)
        flags = &local_flags;

    f32 start = progress;
    s32 index = s32(start);
    const Rail* owner = rail;
    // The distance is stored on the lower-index point, even when travelling backwards.
    if (direction < 0 && start == index) {
        --index;
        if (index < 0) {
            if (!owner->isClosed())
                return 0.0f;
            index = owner->getNumPoints() - 1;
            start = owner->getNumPoints();
        }
    }

    const Rail* current = rail;
    const auto* point = current ? current->getPoint(index) : nullptr;
    if (!point)
        return 0.0f;
    const f32 length = point->getNextDistance();
    if (length <= 0.0f)
        return 0.0f;

    const f32 fraction = distance / length;
    const f32 next = start + direction * sead::Mathf::min(1.0f, fraction);
    const s32 next_index = next < 0.0f ? -1 : s32(next);
    const bool crossed_point = fraction >= 1.0f || next_index != index;
    if (!crossed_point) {
        setProgress(next);
        return 0.0f;
    }

    flags->set(ReachedPoint);
    s32 reached = sead::Mathi::max(index, next_index);
    if (reached < owner->getNumPoints()) {
        setProgress(reached);
        if (reached == 0 && mark_end)
            flags->set(ReachedEnd);
    } else if (owner->isClosed()) {
        // Keep the unwrapped index for the distance calculation below.
        setProgress(0.0f);
    } else {
        --reached;
        setProgress(reached);
        if (mark_end)
            flags->set(ReachedEnd);
    }
    return sead::Mathf::max(0.0f, distance - length * (direction * (reached - start)));
}

RailMover::RailMover() = default;

void RailMover::setRail(Rail* rail, f32 progress) {
    mState.rail = rail;
    mState.setProgress(progress);
    mCurrentState.copyFrom(mState);
}

void RailMover::copyState(const RailMover& other) {
    mState.copyFrom(other.mState);
    mCurrentState.copyFrom(other.mCurrentState);
    mDirection = other.mDirection;
}

bool RailMover::hasRail() const {
    return mCurrentState.rail != nullptr;
}

void RailMover::reset() {
    mState.reset();
    mCurrentState.reset();
    mDirection = 1;
}

void RailMover::getStartTangent(sead::Vector3f* tangent) const {
    *tangent = mState.tangent;
    if ((mCurrentState.position - mState.position).dot(*tangent) < 0.0f)
        tangent->negate();
}

void RailMover::getCurrentTangent(sead::Vector3f* tangent) const {
    *tangent = mCurrentState.tangent;
    if ((mCurrentState.position - mState.position).dot(*tangent) < 0.0f)
        tangent->negate();
}

f32 RailMover::getMinAdvanceDistance() {
    return 0.001f;
}

void RailMover::advance(f32 distance, const sead::Vector3f* direction, sead::BitFlag32* flags) {
    mState.clampProgress();
    mCurrentState.clampProgress();
    sead::BitFlag32 local_flags;
    if (!flags)
        flags = &local_flags;
    flags->makeAllZero();
    if (!hasRail()) {
        reset();
        return;
    }
    if (distance == 0.0f)
        return;
    mState.copyFrom(mCurrentState);
    if (distance < 0.0f) {
        mCurrentState.advanceSegment(sead::Mathf::maxNumber(), mDirection, flags, true);
        return;
    }
    while (distance > getMinAdvanceDistance())
        distance = mCurrentState.advanceSegment(distance, mDirection, flags, true);
}

bool RailMover::isAtEnd() const {
    return mCurrentState.progress == 0.0f ||
           mCurrentState.progress == mCurrentState.rail->getNumPoints() - 1;
}

bool RailMover::isClosed() const {
    return mState.rail->isClosed();
}

void RailMover::setDirection(s32 direction) {
    mDirection = direction == -1 || direction == 1 ? direction : 1;
}

RouteRailMover::RouteRailMover() = default;

void RouteRailMover::reset() {
    RailMover::reset();
    mRouteIdFilter = sead::SafeString::cEmptyString;
}

bool RouteRailMover::matchesRouteIdFilter(const RailRoute* route) const {
    return route->matchesRouteIdFilter(mRouteIdFilter);
}

}  // namespace ksys::map

namespace ksys::act {

static map::Rail* checkLinkedRail(const Actor* actor, map::Rail* rail) {
    if (!rail && actor->getMapObject())
        map::printDebugMsg(const_cast<Actor*>(actor), "レールがリンクされていません", nullptr);
    return rail;
}

map::Rail* Actor::getRail(s32 index) const {
    return checkLinkedRail(this, map::findLinkedRail(this, index));
}

map::Rail* Actor::getRail(const sead::SafeString& name) const {
    return checkLinkedRail(this, map::findLinkedRail(this, name));
}

}  // namespace ksys::act
