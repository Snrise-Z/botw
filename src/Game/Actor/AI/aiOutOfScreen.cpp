#include "Game/Actor/AI/aiOutOfScreen.h"

#include <math/seadVector.h>
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

OutOfScreen::OutOfScreen(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

OutOfScreen::~OutOfScreen() = default;

bool OutOfScreen::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void OutOfScreen::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void OutOfScreen::changeToMove() {
    sead::Vector3f target;
    findPosOutsideCameraView(&target);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target, "TargetPos", -1);
    changeChild("移動", &params);
}

void OutOfScreen::findPosOutsideCameraView(sead::Vector3f* out) {
    auto front = getActor()->getMtx().getBase(2);
    sead::Vector3f camera_pos, look;
    cam::getCameraPositionMaybe(&camera_pos);
    cam::getCameraLookVectorMaybe(&look);
    front.y = 0.0f;
    look.y = 0.0f;
    front.normalize();
    look.normalize();

    // Choose the lateral direction that agrees with the actor's heading.
    auto dir = look.cross(look.cross(front));
    if (front.dot(dir) < 0.0f)
        dir = -dir;
    dir.y = 0.1f;
    const f32 distance = *mTagetDistance_s;
    const f32 length = dir.length();
    if (length > 0.0f)
        dir.setScale(dir, distance / length);
    getActor()->getMtx().getTranslation(*out);
    *out += dir;

    if (*mUpdateInterval_s < 0)
        mUpdateTimer.reset(1.0f, 0.0f);
    else
        mUpdateTimer.reset(*mUpdateInterval_s);
}

void OutOfScreen::leave_() {
    ksys::act::ai::Ai::leave_();
}

void OutOfScreen::loadParams_() {
    getStaticParam(&mUpdateInterval_s, "UpdateInterval");
    getStaticParam(&mTagetDistance_s, "TagetDistance");
    getStaticParam(&mDeleteDistance_s, "DeleteDistance");
}

}  // namespace uking::ai
