#include "Game/Actor/Action/actionCapturedActElectricParalyisis.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"

namespace uking::action {

CapturedActElectricParalyisis::CapturedActElectricParalyisis(const InitArg& arg)
    : ElectricParalysis(arg) {}

CapturedActElectricParalyisis::~CapturedActElectricParalyisis() = default;

bool CapturedActElectricParalyisis::init_(sead::Heap* heap) {
    return ElectricParalysis::init_(heap);
}

void CapturedActElectricParalyisis::enter_(ksys::act::ai::InlineParamPack* params) {
    ElectricParalysis::enter_(params);

    const f32 pause_delay = *mPauseDelayFrames_s;
    mTimer.reset(pause_delay < 0.0f ? 1.0f : pause_delay, pause_delay < 0.0f ? 0.0f : -1.0f);
}

void CapturedActElectricParalyisis::leave_() {
    for (s32 i = 0; i < getActor()->getASList()->getNumSequences(0); ++i)
        getActor()->getASList()->invokeSequenceFunction(0, i, &ksys::as::Sequence::setFrame, 1.0f);

    ElectricParalysis::leave_();
}

void CapturedActElectricParalyisis::loadParams_() {
    ElectricParalysis::loadParams_();
    getStaticParam(&mPauseDelayFrames_s, "PauseDelayFrames");
}

void CapturedActElectricParalyisis::calc_() {
    mTimer.update();

    if (mTimer.value <= sead::Mathf::epsilon()) {
        for (s32 i = 0; i < getActor()->getASList()->getNumSequences(0); ++i)
            getActor()->getASList()->invokeSequenceFunction(0, i, &ksys::as::Sequence::setFrame,
                                                            0.0f);

        mTimer.reset(1.0f, 0.0f);
    }

    ElectricParalysis::calc_();
}

}  // namespace uking::action
