#include "KingSystem/Map/mapRail.h"

#include <codec/seadHashCRC32.h>
#include <heap/seadHeapMgr.h>
#include "KingSystem/Map/mapPlacement18.h"
#include "KingSystem/Utils/SafeDelete.h"

namespace ksys::map {

RailPoint::~RailPoint() = default;

const MubinIter& RailPoint::getIter() const {
    return mIter;
}

const sead::Vector3f& RailPoint::getRotate() const {
    return mSRT.rotate;
}

const sead::Vector3f& RailPoint::getTranslate() const {
    return mSRT.translate;
}

f32 RailPoint::getPrevDistance() const {
    return mPrevDistance;
}

f32 RailPoint::getNextDistance() const {
    return mNextDistance;
}

bool RailPoint::parse(MubinIter* iter, sead::Heap* heap) {
    iter->getScale(&mSRT.scale);
    iter->getRotate(&mSRT.rotate);

    bool success = true;
    success &= iter->tryGetFloatArrayByKey(mSRT.translate.e.data(), "Translate");
    success &= iter->tryGetParamFloatByKey(&mPrevDistance, "PrevDistance");
    success &= iter->tryGetParamFloatByKey(&mNextDistance, "NextDistance");
    iter->tryGetControlPoints(&mCtrlPoints);

    return success;
}

u32 Rail::sHashBase = 0;
const u32 sGuideHash = sead::HashCRC32::calcHash("Guide", 5);
const u32 sRemainGuideHash = sead::HashCRC32::calcHash("RemainGuide", 11);
const u32 sRouteHash = sead::HashCRC32::calcHash("Route", 5);
const u32 sConnectableHash = sead::HashCRC32::calcHash("Connectable", 11);

// NON_MATCHING: The initial hash is loaded indirectly through the address of sHashBase.
Rail::Rail() = default;

Rail::~Rail() {
    const s32 count = mRailPoints.size();
    for (s32 i = 0; i < count; ++i)
        delete mRailPoints[i];
    mRailPoints.freeBuffer();
}

void Rail::init(MubinIter* iter, sead::Heap* heap) {
    parse(iter);

    MubinIter result;
    if (iter->tryGetParamIterByKey(&result, "RailPoints")) {
        s32 size = result.getSize();
        mRailPoints.allocBufferAssert(size, heap);
        for (int i = 0; i < size; ++i) {
            MubinIter node_iter;
            if (result.tryGetIterByIndex(&node_iter, i)) {
                RailPoint* point = allocPointIdx(i, heap);
                point->mIter = node_iter;
                point->parse(&node_iter, heap);
            }
        }
    }

    postInit();
}

RailPoint* Rail::allocPointIdx(s32 idx, sead::Heap* heap) {
    mRailPoints[idx] = allocPoint(heap);
    return mRailPoints[idx];
}

s32 Rail::getNumPoints() const {
    return mRailPoints.size();
}

const RailPoint* Rail::getPoint(s32 idx) const {
    if (idx < 0 || idx >= mRailPoints.size())
        return nullptr;
    return mRailPoints[idx];
}

RailPoint* Rail::getPoint(s32 idx) {
    if (idx < 0 || idx >= mRailPoints.size())
        return nullptr;
    return mRailPoints[idx];
}

const SRT& Rail::getPointSRT(s32 idx) const {
    return mRailPoints[idx]->mSRT;
}

const sead::Vector3f& Rail::getPointRotate(s32 idx) const {
    return mRailPoints[idx]->mSRT.rotate;
}

const sead::Vector3f& Rail::getPointTranslate(s32 idx) const {
    return mRailPoints[idx]->mSRT.translate;
}

const sead::Vector3f& Rail::getControlPoint(s32 rail_idx, s32 pt_idx) const {
    return mRailPoints[rail_idx]->mCtrlPoints[pt_idx];
}

sead::Vector3f Rail::calcTranslate(float progress) const {
    sead::Vector3f pos;
    calcTranslateRotate(&pos, nullptr, progress);
    return pos;
}

void Rail::calcTranslate(sead::Vector3f* pos_out, float progress) const {
    calcTranslateRotate(pos_out, nullptr, progress);
}

// NON_MATCHING: The open-end index adjustment is combined into one condition. The compiler
// schedules the point loads and independent components of the cubic blends differently,
// preserving the weights, accumulation order and endpoint tangent tests.
void Rail::calcTranslateRotate(sead::Vector3f* pos_out, sead::Vector3f* rot_out,
                               float progress) const {
    const s32 count = getNumPoints();
    if (count == 1) {
        *pos_out = getPointTranslate(0);
        if (rot_out)
            rot_out->set(0.0f, 0.0f, 0.0f);
        return;
    }

    if (isClosed())
        progress -= static_cast<f32>(count) * sead::Mathf::floor(progress / count);

    s32 index = sead::Mathf::floor(progress);
    if (!isClosed() && index == count - 1)
        --index;

    const f32 t = progress - index;
    const s32 next_index = (index + 1) % count;
    const auto* start = mRailPoints[index];
    const auto* end = mRailPoints[next_index];
    const auto& a = start->mSRT.translate;
    const auto& b = end->mSRT.translate;
    if (!isBezier()) {
        for (s32 i = 0; i < 3; ++i)
            pos_out->e[i] = sead::lerp(a.e[i], b.e[i], t);
        if (rot_out) {
            rot_out->setSub(b, a);
            rot_out->normalize();
        }
        return;
    }

    const auto& outgoing = start->mCtrlPoints[1];
    const auto& incoming = end->mCtrlPoints[0];
    const f32 u = 1.0f - t;
    const f32 u2 = u * u;
    const f32 t2 = t * t;
    const auto blend = [&](sead::Vector3f* out, f32 w0, f32 w1, f32 w2, f32 w3) {
        const auto first = outgoing + a;
        const auto second = incoming + b;
        out->setScale(a, w0);
        out->setScaleAdd(w1, first, *out);
        out->setScaleAdd(w2, second, *out);
        out->setScaleAdd(w3, b, *out);
    };
    blend(pos_out, u * u2, t * u2 * 3.0f, t2 * u * 3.0f, t * t2);

    if (!rot_out)
        return;

    // A collapsed handle gives a zero derivative at its endpoint. Use the opposite handle there.
    constexpr f32 epsilon = 0.01f;
    if (outgoing.equals({0, 0, 0}, epsilon) && t < epsilon) {
        rot_out->setAdd(b, incoming);
        *rot_out -= a;
    } else if (incoming.equals({0, 0, 0}, epsilon) && t > 1.0f - epsilon) {
        rot_out->setSub(b, outgoing);
        *rot_out -= a;
    } else {
        blend(rot_out, -3.0f * u2, 3.0f * u * (1.0f - 3.0f * t), 3.0f * t * (2.0f - 3.0f * t),
              3.0f * t2);
    }
    rot_out->normalize();
}

bool Rail::isClosed() const {
    return mFlags.isOn(Flag::Closed);
}

bool Rail::isBezier() const {
    return mFlags.isOn(Flag::Bezier);
}

const u32& Rail::getHashId() const {
    return mHashId;
}

const char* Rail::getUniqueName() const {
    return mUniqueName;
}

RailPoint* Rail::allocPoint(sead::Heap* heap) {
    return new (heap) RailPoint;
}

bool Rail::parse(MubinIter* iter) {
    bool success = true;

    success &= iter->tryGetParamUIntByKey(&mHashId, "HashId");
    success &= iter->tryGetParamStringByKey(&mUniqueName, "UniqueName");

    bool closed = false;
    if (!iter->tryGetParamBoolByKey(&closed, "Closed")) {
        success = false;
    } else if (closed) {
        mFlags.set(Flag::Closed);
    } else {
        mFlags.reset(Flag::Closed);
    }

    const char* type = nullptr;
    if (!iter->tryGetParamStringByKey(&type, "RailType")) {
        success = false;
    } else {
        mFlags.change(Flag::Bezier, sead::SafeString(type) == "Bezier");
    }

    return success;
}

RailGuidePoint::RailGuidePoint() = default;

RailGuidePoint::~RailGuidePoint() = default;

bool RailGuidePoint::parse(MubinIter* iter, sead::Heap* heap) {
    bool success = true;
    success &= RailPoint::parse(iter, heap);
    success &= iter->tryGetParamFloatByKey(&mWaitFrame, "WaitFrame");
    return success;
}

// NON_MATCHING: The initial hash is loaded indirectly through the address of sHashBase.
RailGuide::RailGuide() = default;

RailGuide::~RailGuide() = default;

RailPoint* RailGuide::allocPoint(sead::Heap* heap) {
    return new (heap) RailGuidePoint;
}

RailRemainGuidePoint::RailRemainGuidePoint() = default;

RailRemainGuidePoint::~RailRemainGuidePoint() = default;

bool RailRemainGuidePoint::parse(MubinIter* iter, sead::Heap* heap) {
    bool success = true;
    success &= RailGuidePoint::parse(iter, heap);
    success &= iter->tryGetParamFloatByKey(&mMoveSpeed, "MoveSpeed");
    return success;
}

// NON_MATCHING: The initial hash is loaded indirectly through the address of sHashBase.
RailRemainGuide::RailRemainGuide() = default;

RailRemainGuide::~RailRemainGuide() = default;

RailPoint* RailRemainGuide::allocPoint(sead::Heap* heap) {
    return new (heap) RailRemainGuidePoint;
}

RailConnectablePoint::RailConnectablePoint(Rail* rail) : mJunctionRail(rail) {}

RailConnectablePoint::~RailConnectablePoint() {
    sead::HeapMgr::instance()->getCurrentHeap();

    if (mJunctionPoint)
        util::safeDeleteArray(mJunctionPoint);
}

Rail* RailConnectablePoint::getJunctionRail() const {
    return mJunctionRail;
}

RailConnectablePoint* const* RailConnectablePoint::getJunctionPoint() const {
    return mJunctionPoint;
}

// NON_MATCHING: sHashBase is accessed indirectly and the two iterators use different
// stack slots.
void RailConnectablePoint::parseJunctions(Placement18* placement, s32 square, u32 type_hash,
                                          sead::Heap* heap) {
    MubinIter junctions;
    if (!mIter.tryGetParamIterByKey(&junctions, "Junctions"))
        return;

    const s32 count = junctions.getSize();
    mJunctionPoint = new (heap) RailConnectablePoint*[count + 1];
    mJunctionPoint[count] = nullptr;
    MubinIter entry;
    for (s32 i = 0; i < count; ++i) {
        if (!junctions.tryGetIterByIndex(&entry, i))
            continue;
        u32 hash = Rail::sHashBase;
        s32 index = -1;
        if (!entry.tryGetParamUIntByKey(&hash, "HashId") ||
            !entry.tryGetParamIntByKey(&index, "Index"))
            continue;
        // Each link references a point on a rail of the same type in the loaded map squares.
        auto* rail = placement->findJunctionRail(square, type_hash, hash);
        mJunctionPoint[i] = static_cast<RailConnectablePoint*>(rail->getPoint(index));
    }
}

bool RailConnectablePoint::parse(MubinIter* iter, sead::Heap* heap) {
    return RailPoint::parse(iter, heap);
}

RailPoint* RailConnectable::allocPoint(sead::Heap* heap) {
    return new (heap) RailConnectablePoint(this);
}

RailRoutePoint::~RailRoutePoint() = default;

const char* RailRoutePoint::getCheckPointName() const {
    return mCheckPointName;
}

bool RailRoutePoint::parse(MubinIter* iter, sead::Heap* heap) {
    bool success = true;
    success &= RailConnectablePoint::parse(iter, heap);
    iter->tryGetParamStringByKey(&mEntryPointName, "EntryPointName");
    iter->tryGetParamStringByKey(&mCheckPointName, "CheckPointName");
    return success;
}

RailRoute::RailRoute() {
    mFlags.set(Flag::AutoPlacementEnabled);
    mFlags.set(Flag::EnableHorseTrace);
    mFlags.set(Flag::Walkable);
}

bool RailRoute::isRenderEnabled() const {
    return mFlags.isOn(Flag::RenderEnabled);
}

bool RailRoute::isAutoPlacementEnabled() const {
    return mFlags.isOn(Flag::AutoPlacementEnabled);
}

bool RailRoute::isWalkable() const {
    return mFlags.isOn(Flag::Walkable);
}

bool RailRoute::isHorseTraceEnabled() const {
    return mFlags.isOn(Flag::EnableHorseTrace);
}

const char* RailRoute::getRouteId() const {
    return mRouteId;
}

RailPoint* RailRoute::allocPoint(sead::Heap* heap) {
    return new (heap) RailRoutePoint(this);
}

const char* RailRoute::getCheckPointName(s32 idx) const {
    return static_cast<RailRoutePoint*>(mRailPoints[idx])->mCheckPointName;
}

RailRoute::~RailRoute() = default;

bool RailRoute::parse(MubinIter* iter) {
    int success = Rail::parse(iter);

    bool result = false;
    if (iter->tryGetParamBoolByKey(&result, "RenderEnabled")) {
        if (result) {
            mFlags.set(Flag::RenderEnabled);
        } else {
            mFlags.reset(Flag::RenderEnabled);
        }
    }

    if (iter->tryGetParamBoolByKey(&result, "AutoPlacementEnabled")) {
        if (result) {
            mFlags.set(Flag::AutoPlacementEnabled);
        } else {
            mFlags.reset(Flag::AutoPlacementEnabled);
        }
    } else {
        success = false;
    }

    if (iter->tryGetParamBoolByKey(&result, "IsWalkable")) {
        if (result) {
            mFlags.set(Flag::Walkable);
        } else {
            mFlags.reset(Flag::Walkable);
        }
    } else {
        success = false;
    }

    if (iter->tryGetParamBoolByKey(&result, "IsEnableHorseTrace")) {
        if (result) {
            mFlags.set(Flag::EnableHorseTrace);
        } else {
            mFlags.reset(Flag::EnableHorseTrace);
        }
    }

    success &= iter->tryGetParamStringByKey(&mRouteId, "RouteId");
    return success;
}

}  // namespace ksys::map
