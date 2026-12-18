#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

class ActorMessageTransceiver;

// TODO: incomplete.
class Vibration {
    SEAD_SINGLETON_DISPOSER(Vibration)

public:
    Vibration();
    virtual ~Vibration();

    /// Request flags for Request::flags. A request is rejected if its power is zero, its count is
    /// zero or its pattern is out of range; on top of that, a non-positive range is rejected
    /// unless cFlagSkipRangeCheck is set and a zero count is rejected unless
    /// cFlagSkipCountCheck is set.
    static constexpr u8 cFlagSkipCountCheck = 1 << 0;
    static constexpr u8 cFlagSkipRangeCheck = 1 << 2;

    /// A request to play a vibration pattern, optionally at a world position and along an axis.
    struct Request {
        Request();
        /// @param pattern   pattern to play, 0 to 7
        /// @param position  world position the vibration originates from
        /// @param flags     see cFlagSkipCountCheck and cFlagSkipRangeCheck
        /// @param owner     transceiver the id of the started vibration is reported to, if any
        /// @param axis      axis the vibration is played along
        /// @param count     how many times the pattern is played
        /// @param power     vibration strength
        /// @param range     distance the vibration reaches
        Request(s32 pattern, const sead::Vector3f& position, u8 flags,
                ActorMessageTransceiver* owner, const sead::Vector3f& axis, u8 count, f32 power,
                f32 range);

        sead::Vector3f position;         // 0x00
        ActorMessageTransceiver* owner;  // 0x10
        f32 power;                       // 0x18
        f32 range;                       // 0x1c
        s32 pattern;                     // 0x20
        u8 count;                        // 0x24
        u8 flags;                        // 0x25
        sead::Vector3f axis;             // 0x28
    };
    KSYS_CHECK_SIZE_NX150(Request, 0x38);

    /// Stops every vibration pattern that is currently playing.
    void stop();

    /// Stops the vibration with the given id. Ids outside [0, 3] are ignored.
    void stop(s32 id);

    /// Sets the strength of the vibration with the given id. Ids outside [0, 3] and negative
    /// strengths are ignored.
    void setStrength(s32 id, f32 strength);

    /// Starts playing the vibration described by @a request.
    void start(const Request& request);

private:
    u8 _28[0x898];  // 0x28
};
KSYS_CHECK_SIZE_NX150(Vibration, 0x8c0);

}  // namespace ksys
