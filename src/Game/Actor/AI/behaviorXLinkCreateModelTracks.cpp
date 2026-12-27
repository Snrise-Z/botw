#include "Game/Actor/AI/behaviorXLinkCreateModelTracks.h"

#include <gsys/gsysModel.h>

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

XLinkCreateModelTracks::XLinkCreateModelTracks(const InitArg& arg) : XLinkCreateBase(arg) {}

XLinkCreateModelTracks::~XLinkCreateModelTracks() = default;

bool XLinkCreateModelTracks::init_(sead::Heap* heap) {
    return XLinkCreateBase::init_(heap);
}

void XLinkCreateModelTracks::enter() {
    getXLinkEndPos(&mStartPos);
    XLinkCreateBase::enter();
}

void XLinkCreateModelTracks::calc() {
    XLinkCreateBase::calc();
}

void XLinkCreateModelTracks::leave() {
    XLinkCreateBase::leave();
}

void XLinkCreateModelTracks::loadParams() {
    XLinkCreateBase::loadParams();
}

// NON_MATCHING: Clang groups the actor translation loads and copies z in each branch instead of
// sharing the final component copy between the model and actor paths.
void XLinkCreateModelTracks::getXLinkEndPos(sead::Vector3f* pos) {
    if (auto* model = mActor->getModel())
        model->getMatrix().getTranslation(*pos);
    else
        *pos = mActor->getMtx().getTranslation();
}

void XLinkCreateModelTracks::getXLinkStartPos(sead::Vector3f* pos) {
    *pos = mStartPos;
}

}  // namespace uking::behavior
