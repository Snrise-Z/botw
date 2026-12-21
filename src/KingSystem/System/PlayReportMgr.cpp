#include "KingSystem/System/PlayReportMgr.h"
#include "KingSystem/System/ProductReporter.h"

namespace ksys {

SEAD_SINGLETON_DISPOSER_IMPL(PlayReportMgr)

PlayReportMgr::~PlayReportMgr() {
    if (mReporter)
        delete mReporter;
}

void PlayReportMgr::init(sead::Heap* heap) {
    auto* reporter = new (heap) ProductReporter;
    reporter->init(heap);
    mReporter = reporter;
    if (reporter)
        reporter->setEnabled(true);
}

void PlayReportMgr::calc() {
    if (!mIsPaused && mReporter)
        mReporter->updateTimers();
}

void PlayReportMgr::reportDebug(const sead::SafeString& message, const sead::SafeString& data) {
    // Stubbed in release builds
}

bool PlayReportMgr::isEnabled() const {
    return true;
}

PlayerTrackReporter* PlayReportMgr::getPlayerTrackReporter() const {
    if (!mReporter)
        return nullptr;
    return mReporter->getPlayerTrackReporter();
}

void PlayReportMgr::requestWarpEnd() {
    if (auto* reporter = getPlayerTrackReporter())
        reporter->requestWarpEnd();
}

void PlayReportMgr::requestLoadEnd() {
    if (auto* reporter = getPlayerTrackReporter())
        reporter->requestLoadEnd();
}

void PlayReportMgr::requestGameOverEnd() {
    if (auto* reporter = getPlayerTrackReporter())
        reporter->requestGameOverEnd();
}

}  // namespace ksys
