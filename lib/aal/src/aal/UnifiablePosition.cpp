#include "aal/UnifiablePosition.h"

#include "aal/Listener.h"

namespace aal {

bool UnifiablePosition::calcUnifiablePositions(const Listener& listener, sead::Vector3f* localPos,
                                               sead::Vector3f* anglePos) {
    listener.calcLocalPosition(localPos, mPosition);
    if (listener.mUseCameraForAngle)
        listener.calcLocalPositionForAngle(anglePos, mPosition);
    else
        *anglePos = *localPos;
    return true;
}

}  // namespace aal
