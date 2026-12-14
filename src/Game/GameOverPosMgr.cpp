#include "Game/GameOverPosMgr.h"

#include "Game/UI/uiMapAppDataMgr.h"
#include "KingSystem/System/PlayReportMgr.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(GameOverPosMgr)

void GameOverPosMgr::init() {
    mGameOverPosSetCount = -1;
    mGameOverPosCount = 0;
}

void GameOverPosMgr::reset() {
    mGameOverPosSetCount = -1;
    mGameOverPosCount = 0;
}

void GameOverPosMgr::setGameOverPosition(sead::Vector3f position) {
    if (mGameOverPosSetCount >= 0)
        mGameOverPosSetCount = 0;
    else
        ++mGameOverPosSetCount;
    if (mGameOverPosCount <= 0)
        ++mGameOverPosCount;

    mGameOverPosition = position;
    ui::MapAppDataMgr::instance()->recordGameOverPosToHeroPath(position);

    if (ksys::PlayReportMgr* mgr = ksys::PlayReportMgr::instance())
        mgr->setPlayerTrackReporter30();
}

}  // namespace uking
