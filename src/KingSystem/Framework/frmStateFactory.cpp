#include "KingSystem/Framework/frmStateFactory.h"

namespace uking {
class GameScene;
class OpenWorldStage;
class StageSelect;
class Title;
}  // namespace uking

namespace ksys::ui {
class Control;
class ScreenBaseEx;
}  // namespace ksys::ui

namespace ksys::frm {

class StageSelectMenu;

template class StateFactory<StageSelectMenu>;
template class StateFactory<ksys::ui::Control>;
template class StateFactory<ksys::ui::ScreenBaseEx>;
template class StateFactory<uking::GameScene>;
template class StateFactory<uking::OpenWorldStage>;
template class StateFactory<uking::StageSelect>;
template class StateFactory<uking::Title>;

}  // namespace ksys::frm
