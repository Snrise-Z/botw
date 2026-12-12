#pragma once

#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::game {

// TODO: incomplete. Only construction/destruction are decompiled so far.
class SpeakerInfo {
public:
    SpeakerInfo();
    virtual ~SpeakerInfo();

private:
    ksys::act::BaseProcLink mProcLink;  // 0x08
    sead::Vector3f mPosition;           // 0x18
    sead::Vector3f mRotation;           // 0x24
    sead::CriticalSection mCS;          // 0x30
};
KSYS_CHECK_SIZE_NX150(SpeakerInfo, 0x70);

}  // namespace ksys::game
