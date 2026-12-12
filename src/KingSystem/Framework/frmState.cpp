#include "KingSystem/Framework/frmState.h"

namespace uking {
class GameScene;
class OpenWorldStage;
class StageSelect;
class Title;
}  // namespace uking

namespace uking::ui {
class MainScreenWeatherPart;
class PaPauseSavePart;
class PauseQuest_00;
class ScreenAkashNum;
class ScreenAppAlbum;
class ScreenAppCamera;
class ScreenAppMap;
class ScreenAppMapDungeon;
class ScreenAppPictureBook;
class ScreenAppTool;
class ScreenDLCSinJuAkashiNum;
class ScreenGameOver;
class ScreenHardMode;
class ScreenKologNum;
class ScreenMainShortCut;
}  // namespace uking::ui

namespace ksys::frm {

template class State<uking::GameScene>;
template class State<uking::OpenWorldStage>;
template class State<uking::StageSelect>;
template class State<uking::Title>;
template class State<uking::ui::MainScreenWeatherPart>;
template class State<uking::ui::PaPauseSavePart>;
template class State<uking::ui::PauseQuest_00>;
template class State<uking::ui::ScreenAkashNum>;
template class State<uking::ui::ScreenAppAlbum>;
template class State<uking::ui::ScreenAppCamera>;
template class State<uking::ui::ScreenAppMap>;
template class State<uking::ui::ScreenAppMapDungeon>;
template class State<uking::ui::ScreenAppPictureBook>;
template class State<uking::ui::ScreenAppTool>;
template class State<uking::ui::ScreenDLCSinJuAkashiNum>;
template class State<uking::ui::ScreenGameOver>;
template class State<uking::ui::ScreenHardMode>;
template class State<uking::ui::ScreenKologNum>;
template class State<uking::ui::ScreenMainShortCut>;

}  // namespace ksys::frm
