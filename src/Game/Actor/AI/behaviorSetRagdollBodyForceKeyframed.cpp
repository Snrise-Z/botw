#include "Game/Actor/AI/behaviorSetRagdollBodyForceKeyframed.h"

#include <prim/seadFormatPrint.h>
#include "Game/Actor/AI/aiUtil.h"

namespace uking::behavior {

SetRagdollBodyForceKeyframed::SetRagdollBodyForceKeyframed(const InitArg& arg) : Behavior(arg) {}

bool SetRagdollBodyForceKeyframed::init_(sead::Heap*) {
    return true;
}

void SetRagdollBodyForceKeyframed::enter() {
    for (const auto& name : mRagdollBodyNames) {
        if (!name.isEmpty())
            ai::setRagdollBoneKeyframed(mActor, name, true);
    }
}

void SetRagdollBodyForceKeyframed::calc() {}

void SetRagdollBodyForceKeyframed::leave() {
    for (const auto& name : mRagdollBodyNames) {
        if (!name.isEmpty())
            ai::setRagdollBoneKeyframed(mActor, name, false);
    }
}

// NON_MATCHING: the inlined unsigned formatter places its scratch buffer before the index on
// the stack, enlarging the frame and adding a register save and restore.
void SetRagdollBodyForceKeyframed::loadParams() {
    sead::FixedSafeString<64> name;
    for (u32 i = 0; i < 2; ++i) {
        (sead::StringCutOffPrintFormatter(&name) << "RagdollBodyName%d", i) << sead::flush;
        getString(&mRagdollBodyNames[i], name);
    }
}

}  // namespace uking::behavior
