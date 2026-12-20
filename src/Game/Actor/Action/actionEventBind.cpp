#include "Game/Actor/Action/actionEventBind.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::action {

EventBind::EventBind(const InitArg& arg) : ksys::act::ai::Action(arg) {}

// NON_MATCHING: codegen only. EventBindUnit's destructor is defined out of line, so this build
// emits a call to it instead of inlining it as the original does; the destruction order is
// identical.
EventBind::~EventBind() = default;

bool EventBind::init_(sead::Heap* heap) {
    *static_cast<EventBindUnit**>(mEventBindUnit_a) = &mEventBindUnit;
    return true;
}

// NON_MATCHING: codegen only: the compiler computes the degree-to-radian scaled Euler angles in a
// different order and assigns two of the translation components to swapped registers; the control
// flow and the resulting bind matrix are identical.
void EventBind::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ModelBindInfo* bind_info = &mModelBindInfo;
    if (mEventBindUnit.mModelBindInfo)
        bind_info = mEventBindUnit.mModelBindInfo;

    auto* link = getEventActorProcLink();
    if (!link) {
        setFailed();
        return;
    }

    bind_info->getLink() = *link;
    bind_info->resetKey(&bind_info->getLink());
    bind_info->mBoneName = mNodeName_d.cstr();
    bind_info->mKey.getKey().reset();

    sead::Vector3f rot(*mRotOffsetX_d, *mRotOffsetY_d, *mRotOffsetZ_d);
    sead::Vector3f trans(*mTransOffsetX_d, *mTransOffsetY_d, *mTransOffsetZ_d);
    bind_info->mMtx.makeRT(rot * 0.017453292f, trans);
    mActor->setModelBindInfo(bind_info);
    setFinished();
}

void EventBind::leave_() {
    if (*mIsContinueBind_d)
        return;

    if (auto* bind_info = mEventBindUnit.mModelBindInfo) {
        mActor->clearModelBindInfo(bind_info);
        mEventBindUnit.mModelBindInfo = nullptr;
    } else {
        mActor->clearModelBindInfo(&mModelBindInfo);
    }
}

void EventBind::loadParams_() {
    getDynamicParam(&mRotOffsetX_d, "RotOffsetX");
    getDynamicParam(&mRotOffsetY_d, "RotOffsetY");
    getDynamicParam(&mRotOffsetZ_d, "RotOffsetZ");
    getDynamicParam(&mTransOffsetX_d, "TransOffsetX");
    getDynamicParam(&mTransOffsetY_d, "TransOffsetY");
    getDynamicParam(&mTransOffsetZ_d, "TransOffsetZ");
    getDynamicParam(&mIsContinueBind_d, "IsContinueBind");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mNodeName_d, "NodeName");
    getAITreeVariable(&mEventBindUnit_a, "EventBindUnit");
}

void EventBind::calc_() {
    ksys::act::ai::Action::calc_();
}

ksys::act::BaseProcLink* EventBind::getEventActorProcLink() {
    if (auto* manager = ksys::evt::Manager::instance())
        return manager->getBaseProcLinkFromActiveEvent(mActorName_d, mUniqueName_d);
    return nullptr;
}

}  // namespace uking::action
