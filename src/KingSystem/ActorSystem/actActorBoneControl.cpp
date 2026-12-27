#include "KingSystem/ActorSystem/actActorBoneControl.h"

#include <basis/seadNew.h>

#include "KingSystem/ActorSystem/actBoneControl.h"
#include "KingSystem/Resource/Actor/resResourceBoneControl.h"

namespace ksys::act {

ActorBoneControl::ActorBoneControl() = default;

bool ActorBoneControl::init(Actor* actor, const res::BoneControl* resource, sead::Heap* heap) {
    // Snapshot the settings, but leave the node and eye set buffers owned by the resource.
    const auto spine = resource->getSpine();
    const auto eye = resource->getEyeBall();
    const bool use_spine = !spine.isInvalid.ref() && spine.spineNodeNum.ref() > 0;
    const bool use_eye = !eye.isEyeBallCtrlInvalid.ref() && eye.eyeSetNum.ref() > 0;
    if (!use_spine && !use_eye)
        return true;

    mBoneControl = new (heap) BoneControl(actor);
    if (!mBoneControl)
        return false;

    if (use_spine)
        mBoneControl->initSpine(spine, heap);
    if (use_eye)
        mBoneControl->initEyeball(eye, heap);
    mBoneControl->setNeckAndEyeRatio(resource->getWhole().neckAndEyeRatio.ref());
    return true;
}

void ActorBoneControl::setRateScale(f32 rate) {
    if (auto* control = mBoneControl) {
        control->getEyeball().setRotRate(rate);
        control->getSpine().setRateScale(rate);
    }
}

}  // namespace ksys::act
