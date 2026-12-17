#include "Game/Actor/Action/actionCapturedActFreeze.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"

namespace uking::action {

CapturedActFreeze::CapturedActFreeze(const InitArg& arg) : Freeze(arg) {}

CapturedActFreeze::~CapturedActFreeze() {
    // The empty asm barrier stops the compiler from folding the destructor into a tail call to the
    // base destructor, keeping the vtable pointer store that the original destructor performs.
    asm("");
}

bool CapturedActFreeze::init_(sead::Heap* heap) {
    return Freeze::init_(heap);
}

void CapturedActFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    Freeze::enter_(params);

    if (!mASKeyName_s.isEmpty())
        playAS(mASKeyName_s.cstr(), true, 0, 0, -1.0f);

    for (s32 i = 0; i < getActor()->getASList()->getNumSequences(0); ++i)
        getActor()->getASList()->invokeSequenceFunction(0, i, &ksys::as::Sequence::setFrame, 1.0f);

    const f32 pause_delay = *mPauseDelayFrames_s;
    mTimer.reset(pause_delay < 0.0f ? 1.0f : pause_delay, pause_delay < 0.0f ? 0.0f : -1.0f);
}

void CapturedActFreeze::leave_() {
    for (s32 i = 0; i < getActor()->getASList()->getNumSequences(0); ++i)
        getActor()->getASList()->invokeSequenceFunction(0, i, &ksys::as::Sequence::setFrame, 1.0f);

    Freeze::leave_();
}

void CapturedActFreeze::loadParams_() {
    Freeze::loadParams_();
    getStaticParam(&mPauseDelayFrames_s, "PauseDelayFrames");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

void CapturedActFreeze::calc_() {
    mTimer.update();

    if (mTimer.value <= sead::Mathf::epsilon()) {
        for (s32 i = 0; i < getActor()->getASList()->getNumSequences(0); ++i)
            getActor()->getASList()->invokeSequenceFunction(0, i, &ksys::as::Sequence::setFrame,
                                                            0.0f);

        mTimer.reset(1.0f, 0.0f);
    }

    Freeze::calc_();
}

}  // namespace uking::action
