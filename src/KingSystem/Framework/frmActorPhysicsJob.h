#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that processes a single actor physics entry.
class ActorPhysicsJob : public sead::Job {
public:
    ~ActorPhysicsJob() override;
    void invoke() override;

    void* _18;   // 0x18
    void* _20;   // 0x20
    u16 mState;  // 0x28
    u8 _2a[0x38 - 0x2a];
    bool mShouldInit;  // 0x38
    u8 _39[0x40 - 0x39];
};
KSYS_CHECK_SIZE_NX150(ActorPhysicsJob, 0x40);

}  // namespace ksys::frm
