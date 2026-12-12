#include "KingSystem/Framework/frmBoundState.h"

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

template class BoundState<uking::GameScene>;
template class BoundState<uking::OpenWorldStage>;
template class BoundState<uking::StageSelect>;
template class BoundState<uking::Title>;
template class BoundState<ksys::ui::Control>;
template class BoundState<ksys::ui::ScreenBaseEx>;
template class BoundState<ksys::frm::StageSelectMenu>;

}  // namespace ksys::frm
