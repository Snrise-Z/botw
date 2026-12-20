#pragma once

#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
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
    virtual ~SpeakerInfo();

    /// Updates the cached speaker position from the currently assigned speaker actor.
    void updateActorPosition();

    /// Makes @a actor the current speaker and refreshes the cached position.
    bool setSpeaker(ksys::act::BaseProc* actor);

    /// Clears the current speaker.
    void reset();

    /// Acquires the current speaker actor into @a accessor.
    void acquireActor(ksys::act::ActorLinkConstDataAccess* accessor) {
        ksys::act::acquireActor(&mProcLink, accessor);
    }

    /// Returns the proc link of the current speaker.
    const ksys::act::BaseProcLink& getProcLink() const { return mProcLink; }

private:
    ksys::act::BaseProcLink mProcLink;  // 0x08
    sead::Vector3f mPosition;           // 0x18
    sead::Vector3f mRotation;           // 0x24
    sead::CriticalSection mCS;          // 0x30
};
KSYS_CHECK_SIZE_NX150(SpeakerInfo, 0x70);

}  // namespace ksys::game
