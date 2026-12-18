#include "Game/Actor/Action/actionOpenMessageDialogWithSkelAnm.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

OpenMessageDialogWithSkelAnm::OpenMessageDialogWithSkelAnm(const InitArg& arg)
    : OpenMessageDialogBase(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor is otherwise a no-op.
OpenMessageDialogWithSkelAnm::~OpenMessageDialogWithSkelAnm() {
    mAnimName_d.~SafeStringBase();
}

bool OpenMessageDialogWithSkelAnm::init_(sead::Heap* heap) {
    return OpenMessageDialogBase::init_(heap);
}

void OpenMessageDialogWithSkelAnm::enter_(ksys::act::ai::InlineParamPack* params) {
    OpenMessageDialogBase::enter_(params);
}

void OpenMessageDialogWithSkelAnm::leave_() {
    OpenMessageDialogBase::leave_();
}

void OpenMessageDialogWithSkelAnm::loadParams_() {
    OpenMessageDialogBase::loadParams_();
    getDynamicParam(&mAnimName_d, "AnimName");
}

void OpenMessageDialogWithSkelAnm::calc_() {
    OpenMessageDialogBase::calc_();
}

const char* OpenMessageDialogWithSkelAnm::getASName() {
    return mAnimName_d.cstr();
}

void OpenMessageDialogWithSkelAnm::playTalkAS(const sead::SafeString& name) {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    as_list->applyBasePartialAnmBoneTargets(true);
    playAS(name.cstr(), false, 0, 0, -1.0f);
}

}  // namespace uking::action
