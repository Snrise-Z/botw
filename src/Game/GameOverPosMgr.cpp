#include "Game/GameOverPosMgr.h"

#include "Game/UI/uiMapAppDataMgr.h"
#include "KingSystem/System/PlayReportMgr.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(GameOverPosMgr)

void GameOverPosMgr::init() {
    _34 = -1;
    _38 = 0;
}

void GameOverPosMgr::reset() {
    _34 = -1;
    _38 = 0;
}

void GameOverPosMgr::setGameOverPosition(sead::Vector3f position) {
    if (_34 >= 0)
        _34 = 0;
    else
        ++_34;
    if (_38 <= 0)
        ++_38;

    mGameOverPosition = position;
    ui::MapAppDataMgr::instance()->recordGameOverPosToHeroPath(position);

    if (ksys::PlayReportMgr* mgr = ksys::PlayReportMgr::instance())
        mgr->setPlayerTrackReporter30();
}

}  // namespace uking
