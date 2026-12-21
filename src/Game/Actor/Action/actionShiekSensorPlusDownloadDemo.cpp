#include "Game/Actor/Action/actionShiekSensorPlusDownloadDemo.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

ShiekSensorPlusDownloadDemo::ShiekSensorPlusDownloadDemo(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ShiekSensorPlusDownloadDemo::~ShiekSensorPlusDownloadDemo() = default;

bool ShiekSensorPlusDownloadDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ShiekSensorPlusDownloadDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = 0;
}

void ShiekSensorPlusDownloadDemo::leave_() {
    ksys::act::ai::Action::leave_();
}

void ShiekSensorPlusDownloadDemo::loadParams_() {
    getDynamicParam(&mIsPlayerClose_d, "IsPlayerClose");
}

void ShiekSensorPlusDownloadDemo::calc_() {
    if (mState == 1 && uking::ui::isAppMapShiekSensorDownloadDone(false))
        setFinished();

    if (mState == 0) {
        uking::ui::startShiekSensorPlusDownloadDemo(*mIsPlayerClose_d);
        ++mState;
    }
}

}  // namespace uking::action
