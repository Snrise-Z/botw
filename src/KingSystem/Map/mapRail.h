#pragma once

#include <container/seadBuffer.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Map/mapMubinIter.h"

namespace ksys::map {

class Placement18;

extern const u32 sGuideHash;
extern const u32 sRemainGuideHash;
extern const u32 sRouteHash;
extern const u32 sConnectableHash;

class RailPoint {
    friend class Rail;

public:
    RailPoint()
        : mSRT{sead::Vector3f::ones, sead::Vector3f::zero, sead::Vector3f::zero},
          mCtrlPoints{{sead::Vector3f::zero, sead::Vector3f::zero}} {
        mPrevDistance = 0.0f;
        mNextDistance = 0.0f;
    }
    virtual ~RailPoint();
    virtual bool parse(MubinIter* iter, sead::Heap* heap);

    const MubinIter& getIter() const;
    const sead::Vector3f& getRotate() const;
    const sead::Vector3f& getTranslate() const;
    f32 getPrevDistance() const;
    f32 getNextDistance() const;

protected:
    SRT mSRT;
    ControlPoints mCtrlPoints;
    float mPrevDistance;
    float mNextDistance;
    MubinIter mIter;
};

class Rail {
    friend class RailConnectablePoint;

public:
    Rail();
    virtual ~Rail();
    virtual void init(MubinIter* iter, sead::Heap* heap);
    /// @return whether the points of this rail can hold junction data.
    virtual bool hasJunctions() { return false; }
    /// @return whether this rail can be connected to other rails.
    virtual bool isConnectable() { return false; }
    virtual RailPoint* allocPoint(sead::Heap* heap);
    virtual bool parse(MubinIter* iter);
    /// Hook run once the rail and its points have been parsed.
    virtual void postInit() {}

    RailPoint* allocPointIdx(s32 idx, sead::Heap* heap);
    s32 getNumPoints() const;
    const RailPoint* getPoint(s32 idx) const;
    RailPoint* getPoint(s32 idx);

    const SRT& getPointSRT(s32 idx) const;
    const sead::Vector3f& getPointRotate(s32 idx) const;
    const sead::Vector3f& getPointTranslate(s32 idx) const;
    const sead::Vector3f& getControlPoint(s32 rail_idx, s32 pt_idx) const;

    /// Returns the index of the rail point closest to @a pos.
    s32 getNearestPointIndex(const sead::Vector3f& pos) const;

    /// Requires at least one point. The search always samples in fifths, regardless of step.
    f32 getNearestProgress(const sead::Vector3f& pos, f32 step, f32 min_distance,
                           bool reverse) const;

    /// Sampling requires a nonempty point array. Open rails take progress in [0, count - 1].
    sead::Vector3f calcTranslate(float progress) const;
    void calcTranslate(sead::Vector3f* pos_out, float progress) const;
    void calcTranslateRotate(sead::Vector3f* pos_out, sead::Vector3f* rot_out,
                             float progress) const;
    bool isClosed() const;
    bool isBezier() const;
    const u32& getHashId() const;
    const char* getUniqueName() const;

    /// @return the "WaitASKeyName" of the rail point @a idx, or an empty string if the point
    /// does not specify one.
    const char* getPointWaitASKeyName(s32 idx) const;
    const char* getPointMoveASKeyName(s32 idx) const;
    const char* getPointOnFlagName(s32 idx) const;
    const char* getPointOffFlagName(s32 idx) const;
    bool shouldAdjustPosAndDirToPoint(s32 idx) const;

    /// @return the "WaitFrame" of the rail point @a idx, or 0 if the point does not specify one.
    f32 getPointWaitFrame(s32 idx) const;

    /// Returns the point's MoveSpeed, or zero if the point does not specify one.
    f32 getPointMoveSpeed(s32 idx) const;

    enum class Flag : u32 {
        Closed = 1 << 0,
        Bezier = 1 << 1,
        RenderEnabled = 1 << 2,
        AutoPlacementEnabled = 1 << 3,
        Walkable = 1 << 4,
        EnableHorseTrace = 1 << 5,
    };

protected:
    static u32 sHashBase;

    sead::TypedBitFlag<Flag> mFlags{};
    u32 mHashId = sHashBase;
    const char* mUniqueName{};
    sead::Buffer<RailPoint*> mRailPoints{};
    MubinIter mIter{};
};

class RailGuidePoint : public RailPoint {
    friend class RailGuide;

public:
    RailGuidePoint();
    ~RailGuidePoint() override;

    bool parse(MubinIter* iter, sead::Heap* heap) override;

protected:
    float mWaitFrame = 0.0f;
};

class RailRemainGuidePoint : public RailGuidePoint {
    friend class RailRemainGuide;

public:
    RailRemainGuidePoint();
    ~RailRemainGuidePoint() override;

    bool parse(MubinIter* iter, sead::Heap* heap) override;

protected:
    float mMoveSpeed = 0.0f;
};

class RailGuide : public Rail {
public:
    RailGuide();
    ~RailGuide() override;

    RailPoint* allocPoint(sead::Heap* heap) override;
};

class RailRemainGuide : public RailGuide {
public:
    RailRemainGuide();
    ~RailRemainGuide() override;

    RailPoint* allocPoint(sead::Heap* heap) override;
};

class RailConnectablePoint : public RailPoint {
    friend class RailConnectable;

public:
    explicit RailConnectablePoint(Rail* rail);
    ~RailConnectablePoint() override;

    bool parse(MubinIter* iter, sead::Heap* heap) override;

    /// The rail that owns this point, also used to follow a link from another rail.
    Rail* getJunctionRail() const;
    s32 getIndexInRail() const;
    /// Null-terminated array of links to points on other rails, or nullptr if none was allocated.
    RailConnectablePoint* const* getJunctionPoint() const;
    /// Each Junctions entry must specify a valid HashId and Index naming a point on a rail
    /// of the same type in this square or one of its eight neighbours. Only the terminator
    /// is initialized up front: malformed entries can leave slots unwritten, and the rail
    /// lookup must succeed before the point index can be resolved.
    void parseJunctions(Placement18* placement, s32 square, u32 type_hash, sead::Heap* heap);

protected:
    Rail* mJunctionRail;
    RailConnectablePoint** mJunctionPoint = nullptr;
};

class RailConnectable : public Rail {
public:
    RailConnectable();
    ~RailConnectable() override;

    bool hasJunctions() override { return true; }
    bool isConnectable() override { return true; }
    RailPoint* allocPoint(sead::Heap* heap) override;
    void postInit() override {}
};

class RailRoutePoint : public RailConnectablePoint {
    friend class RailRoute;

public:
    using RailConnectablePoint::RailConnectablePoint;
    ~RailRoutePoint() override;

    bool parse(MubinIter* iter, sead::Heap* heap) override;
    const char* getCheckPointName() const;

protected:
    const char* mEntryPointName = nullptr;
    const char* mCheckPointName = nullptr;
};

class RailRoute : public RailConnectable {
public:
    RailRoute();
    ~RailRoute() override;

    RailPoint* allocPoint(sead::Heap* heap) override;
    bool parse(MubinIter* iter) override;

    bool isRenderEnabled() const;
    bool isAutoPlacementEnabled() const;
    bool isWalkable() const;
    bool isHorseTraceEnabled() const;
    const char* getRouteId() const;
    bool matchesRouteIdFilter(const sead::SafeString& filter) const;
    const char* getCheckPointName(s32 idx) const;

protected:
    const char* mRouteId;
};

}  // namespace ksys::map
