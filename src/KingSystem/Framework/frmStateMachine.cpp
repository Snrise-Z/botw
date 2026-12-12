#include "KingSystem/Framework/frmStateMachine.h"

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

StateBase sNullState(-1, nullptr);

StateMachineImpl::StateMachineImpl(StateFactoryBase* factory, StateBase* initialState)
    : mFactory(factory), mRequestedState(nullptr), mState(nullptr), mPrevState(&sNullState),
      mNextState(nullptr) {
    if (initialState->mId != -1)
        mRequestedState = initialState;
}

template class StateMachine<uking::GameScene>;
template class StateMachine<uking::OpenWorldStage>;
template class StateMachine<uking::StageSelect>;
template class StateMachine<uking::Title>;
template class StateMachine<ksys::ui::Control>;
template class StateMachine<ksys::ui::ScreenBaseEx>;
template class StateMachine<ksys::frm::StageSelectMenu>;

template class StateMachineBase<uking::GameScene>;
template class StateMachineBase<uking::OpenWorldStage>;
template class StateMachineBase<uking::StageSelect>;
template class StateMachineBase<uking::Title>;
template class StateMachineBase<ksys::ui::Control>;
template class StateMachineBase<ksys::ui::ScreenBaseEx>;
template class StateMachineBase<ksys::frm::StageSelectMenu>;

}  // namespace ksys::frm
