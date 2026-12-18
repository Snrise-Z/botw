#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Event/eventEventPlayer.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::evt {
class Event;
}

namespace uking::event {

/// Runs an event flow chart.
class EventPlayerFlowchart : public EventPlayer {
    SEAD_RTTI_OVERRIDE(EventPlayerFlowchart, EventPlayer)

public:
    EventPlayerFlowchart(sead::Heap* heap, ksys::evt::Event* event);
    ~EventPlayerFlowchart() override;

    /// Sets the position the camera and player are placed at when a reset warps them back.
    void setWarpPos(const sead::Vector3f& pos) { mWarpPos = pos; }

private:
    u8 _20[0x208 - 0x20];

    /// Position the camera (and player) are placed at when a reset warps them back.
    sead::Vector3f mWarpPos = sead::Vector3f::zero;  // 0x208

    u8 _214[0x3e0 - 0x214];
};
KSYS_CHECK_SIZE_NX150(EventPlayerFlowchart, 0x3e0);

}  // namespace uking::event
