#include "Game/Actor/AI/aiViewWaitWithFaceView.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

ViewWaitWithFaceView::ViewWaitWithFaceView(const InitArg& arg) : ViewWait(arg) {}

ViewWaitWithFaceView::~ViewWaitWithFaceView() = default;

bool ViewWaitWithFaceView::init_(sead::Heap* heap) {
    return ViewWait::init_(heap);
}

void ViewWaitWithFaceView::enter_(ksys::act::ai::InlineParamPack* params) {
    ViewWait::enter_(params);
}

void ViewWaitWithFaceView::calc_() {
    const bool use_simple_offset = *mUseSimpleOffset_s;
    auto* actor = getActor();
    sead::Vector3f* pos = getTargetPos();

    if (use_simple_offset)
        setBoneControlLookAtPosWithOffset(actor, *pos);
    else
        setBoneControlLookAtPos(actor, *pos);

    ViewWait::calc_();
}

void ViewWaitWithFaceView::leave_() {
    clearBoneControlLookAt(mActor);
}

void ViewWaitWithFaceView::loadParams_() {
    ViewWait::loadParams_();
    getStaticParam(&mUseSimpleOffset_s, "UseSimpleOffset");
}

}  // namespace uking::ai
