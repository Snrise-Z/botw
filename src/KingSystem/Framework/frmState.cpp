#include "KingSystem/Framework/frmState.h"

namespace uking::ui {
class ScreenAppTool;
class ScreenDLCSinJuAkashiNum;
class ScreenGameOver;
class ScreenHardMode;
class ScreenKologNum;
class ScreenMainShortCut;
}  // namespace uking::ui

namespace ksys::frm {

template class State<uking::ui::ScreenAppTool>;
template class State<uking::ui::ScreenDLCSinJuAkashiNum>;
template class State<uking::ui::ScreenGameOver>;
template class State<uking::ui::ScreenHardMode>;
template class State<uking::ui::ScreenKologNum>;
template class State<uking::ui::ScreenMainShortCut>;

}  // namespace ksys::frm
