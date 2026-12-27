#include "Game/Actor/Action/actionDownloadRemainsMap.h"

namespace uking::ui {
void startRemainsMapDownload(bool is_player_close);
bool isRemainsMapDownloadDoneMaybe();
}  // namespace uking::ui

namespace uking::action {

DownloadRemainsMap::DownloadRemainsMap(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DownloadRemainsMap::~DownloadRemainsMap() = default;

bool DownloadRemainsMap::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DownloadRemainsMap::enter_(ksys::act::ai::InlineParamPack* params) {
    uking::ui::startRemainsMapDownload(*mIsPlayerClose_d);
}

void DownloadRemainsMap::leave_() {
    ksys::act::ai::Action::leave_();
}

void DownloadRemainsMap::loadParams_() {
    getDynamicParam(&mIsPlayerClose_d, "IsPlayerClose");
}

void DownloadRemainsMap::calc_() {
    if (uking::ui::isRemainsMapDownloadDoneMaybe())
        setFinished();
}

}  // namespace uking::action
