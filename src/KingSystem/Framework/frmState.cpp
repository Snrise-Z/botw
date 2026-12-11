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
}  // namespace uking::ui

namespace ksys::frm {

template class State<uking::OpenWorldStage>;
template class State<uking::StageSelect>;
template class State<uking::Title>;
template class State<uking::ui::MainScreenWeatherPart>;
template class State<uking::ui::PaPauseSavePart>;
template class State<uking::ui::PauseQuest_00>;

}  // namespace ksys::frm
