#pragma once

#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProc;
}  // namespace ksys::act

namespace ksys::game {

// TODO: incomplete.
class SpeakerInfo {
public:
    SpeakerInfo();
    virtual ~SpeakerInfo() {}

    /// Updates the cached speaker position from the currently assigned speaker actor.
    void updateActorPosition();

    /// Clears the assigned speaker actor.
    void resetSpeaker();

    /// Returns whether the currently assigned speaker actor is @a proc.
    bool acquireSpeakerActor(ksys::act::BaseProc* proc) const;

    /// Assigns @a actor as the speaker actor. Returns whether it was assigned successfully.
    bool setSpeaker(ksys::act::Actor* actor);

    /// Writes the cached speaker position to @a out.
    bool getPosition(sead::Vector3f* out) const;

    /// Writes the cached speaker rotation to @a out.
    bool getRotation(sead::Vector3f* out) const;

private:
    ksys::act::BaseProcLink mProcLink;  // 0x08
    sead::Vector3f mPosition;           // 0x18
    sead::Vector3f mRotation;           // 0x24
    sead::CriticalSection mCS;          // 0x30
};
KSYS_CHECK_SIZE_NX150(SpeakerInfo, 0x70);

}  // namespace ksys::game
