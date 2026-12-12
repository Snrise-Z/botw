#pragma once

#include <mc/seadJob.h>
#include "KingSystem/ActorSystem/actBaseProcJob.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that pushes the actor pre-calculation jobs for one of the character
/// controller calculation steps.
class CharacterControllerJob : public sead::Job {
public:
    explicit CharacterControllerJob(act::JobType type) : mJobType(type) {}
    ~CharacterControllerJob() override;
    void invoke() override;

private:
    ksys::act::JobType mJobType;  // 0x18
};
KSYS_CHECK_SIZE_NX150(CharacterControllerJob, 0x20);

}  // namespace ksys::frm
