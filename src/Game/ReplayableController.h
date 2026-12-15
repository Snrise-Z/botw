#pragma once

#include <container/seadRingBuffer.h>
#include <math/seadVector.h>

#include "Game/ReplayDeviceHolder.h"
#include "KingSystem/System/GameController.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

class ReplayFilePadInputDevice;

/// The first base of the original ReplayableController. It has no data members and only a virtual
/// destructor; the real class it corresponds to has not been identified yet, so it is modelled
/// here under a descriptive name to reproduce the object layout (it precedes GameController, which
/// is therefore placed at offset 0x08).
class ReplayableControllerBase {
public:
    virtual ~ReplayableControllerBase() = default;
};

/// A controller that records and replays pad input. It additionally tracks the pointer position
/// over time in order to detect a circle gesture.
class ReplayableController : public ReplayableControllerBase, public GameController {
    SEAD_RTTI_OVERRIDE(ReplayableController, GameController)
public:
    explicit ReplayableController(const u32& port);
    ~ReplayableController() override;

    /// Creates the replay file device and the XML writer and registers them with the input replay
    /// manager.
    void createDevices();

protected:
    /// Scales the pointer position into the ring buffer and negates the camera stick according to
    /// the reverse-option flags. Returns the result of the pointer circle gesture detection.
    virtual f32 calcCameraStickInputWithReverseOptions();

private:
    /// While set, calcCameraStickInputWithReverseOptions resets the pointer and clears the pad
    /// detect/state flags.
    bool mResetPointer = false;  // 0x204
    /// Owns the ReplayFilePadInputDevice.
    ReplayDeviceHolder mReplayFileDevice;  // 0x208
    /// Owns the ReplayXmlWriter that is also used as the pad input device.
    ReplayDeviceHolder mReplayXmlWriter;  // 0x220
    /// Strength of the detected pointer circle gesture.
    f32 mPointerCircleGestureValue = 0;  // 0x238
    /// Pointer positions recorded for the circle gesture detection.
    sead::FixedRingBuffer<sead::Vector2f, 11> mPointerPositions;  // 0x240

    int detectPointerCircleGesture();
};
KSYS_CHECK_SIZE_NX150(ReplayableController, 0x2b0);

}  // namespace uking
