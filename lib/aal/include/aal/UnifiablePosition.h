#pragma once

#include <math/seadVector.h>

#include "aal/IUnifiable.h"

namespace aal {

class Listener;

/// A fixed position that can be unified with the listener.
class UnifiablePosition : public IUnifiable {
public:
    virtual ~UnifiablePosition() = default;

    bool calcUnifiablePositions(const Listener& listener, sead::Vector3f* localPos,
                                sead::Vector3f* anglePos) override;

private:
    sead::Vector3f mPosition;  // 0x28
};

}  // namespace aal
