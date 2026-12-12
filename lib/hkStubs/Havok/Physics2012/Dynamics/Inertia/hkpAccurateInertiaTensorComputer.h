#pragma once

#include <Havok/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.h>

class hkpAccurateInertiaTensorComputer {
public:
    static hkResult computeConvexHullMassProperties(const hkStridedVertices& vertices, hkReal radius,
                                                    hkMassProperties& result);
};
