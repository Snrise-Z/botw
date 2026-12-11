#include "KingSystem/Framework/frmState.h"

namespace uking {
class OpenWorldStage;
class StageSelect;
class Title;
}  // namespace uking

namespace uking::ui {
class MainScreenWeatherPart;
class PaPauseSavePart;
class PauseQuest_00;
class ScreenAppTool;
class ScreenDLCSinJuAkashiNum;
class ScreenGameOver;
class ScreenHardMode;
class ScreenKologNum;
class ScreenMainShortCut;
}  // namespace uking::ui

namespace ksys::frm {

template class State<uking::OpenWorldStage>;
template class State<uking::StageSelect>;
template class State<uking::Title>;
template class State<uking::ui::MainScreenWeatherPart>;
template class State<uking::ui::PaPauseSavePart>;
template class State<uking::ui::PauseQuest_00>;
template class State<uking::ui::ScreenAppTool>;
template class State<uking::ui::ScreenDLCSinJuAkashiNum>;
template class State<uking::ui::ScreenGameOver>;
template class State<uking::ui::ScreenHardMode>;
template class State<uking::ui::ScreenKologNum>;
template class State<uking::ui::ScreenMainShortCut>;

}  // namespace ksys::frm
