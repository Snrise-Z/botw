#include "Game/Actor/Action/actionAscendingCurrentShieldable.h"

#include <math/seadMathCalcCommon.h>
#include <xlink2/xlink2Event.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Sound/sndSoundShieldingAreaMgr.h"
#include "KingSystem/XLink/SLinkEventParams.h"

namespace uking::action {

namespace {

bool isWindSoundValid(xlink2::HandleSLink& handle) {
    auto* event = handle.getEvent();
    return event != nullptr && event->getCreateId() == u32(handle.getCreateId());
}

}  // namespace

AscendingCurrentShieldable::AscendingCurrentShieldable(const InitArg& arg)
    : AscendingCurrent(arg) {}

AscendingCurrentShieldable::~AscendingCurrentShieldable() = default;

bool AscendingCurrentShieldable::init_(sead::Heap* heap) {
    return AscendingCurrent::init_(heap);
}

void AscendingCurrentShieldable::enter_(ksys::act::ai::InlineParamPack* params) {
    AscendingCurrent::enter_(params);
}

void AscendingCurrentShieldable::leave_() {
    AscendingCurrent::leave_();
}

void AscendingCurrentShieldable::loadParams_() {
    AscendingCurrent::loadParams_();
}

void AscendingCurrentShieldable::calc_() {
    AscendingCurrent::calc_();

    if (!isWindSoundValid(mWindSoundHandle))
        return;

    const f32 volume =
        ksys::snd::SoundMgr::instance()->mSoundShieldingAreaMgr->getVolumeScaleForActor(getActor());
    // The volume query may have invalidated the sound handle, so check it again before writing.
    if (volume >= 0.0f && isWindSoundValid(mWindSoundHandle)) {
        auto* params = ksys::xlink::getSLinkEventParams(mWindSoundHandle.getEvent());
        params->bitFlag1 |= 1;
        params->volumeScale = sead::Mathf::clampMin(volume, 0.0f);
        params->bitFlag2 |= 1;
    }
}

}  // namespace uking::action
