#include "Game/Actor/Camera/AI/aiCameraTool.h"

namespace uking::ai {

CameraTool::CameraTool(const InitArg& arg) : CameraAI(arg) {}

CameraTool::~CameraTool() = default;

bool CameraTool::initImpl_(sead::Heap*) {
    mFlags.set(Flag::Changeable);
    return true;
}

void CameraTool::enterImpl_(ksys::act::ai::InlineParamPack*) {
    mPreviousRequest.reset();
    mPreviousMode = 0;
}

}  // namespace uking::ai
