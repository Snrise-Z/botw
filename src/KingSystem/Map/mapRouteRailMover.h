#pragma once

#include "KingSystem/Map/mapRailMover.h"

namespace ksys::map {

/// A mover that can choose a route at junctions using a direction and a route ID filter.
class RouteRailMover : public RailMover {
public:
    RouteRailMover();
    ~RouteRailMover() override = default;

    void reset() override;
    bool isAtEnd() const override;
    using RailMover::advance;
    void advance(f32 distance, const sead::Vector3f* direction, sead::BitFlag32* flags) override;
    virtual bool initFromRandomPoint();
    virtual bool initFromPos(const sead::Vector3f& pos);
    virtual bool initFromPos(const sead::Vector3f& pos, const sead::Vector3f* direction);
    virtual bool initFromPoint(const RailConnectablePoint* point, const sead::Vector3f* direction);
    virtual bool matchesRouteIdFilter(const RailRoute* route) const;

protected:
    sead::SafeString mRouteIdFilter;
};
KSYS_CHECK_SIZE_NX150(RouteRailMover, 0x70);

}  // namespace ksys::map
