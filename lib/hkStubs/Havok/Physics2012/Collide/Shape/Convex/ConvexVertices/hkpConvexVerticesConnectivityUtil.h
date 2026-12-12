#pragma once

#include <Havok/Common/Base/hkBase.h>

class hkpConvexVerticesShape;
class hkpConvexVerticesConnectivity;

class hkpConvexVerticesConnectivityUtil {
public:
    static hkReal calculateVolume(const hkpConvexVerticesShape* shape,
                                  const hkpConvexVerticesConnectivity* connectivity);
};
