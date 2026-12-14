#include "KingSystem/Framework/frmMessageReceivingStateMachine.h"

namespace uking {
class GameScene;
class OpenWorldStage;
}  // namespace uking

namespace ksys::ui {
class Control;
class ScreenBaseEx;
}  // namespace ksys::ui

namespace ksys::frm {

// NON_MATCHING: codegen only: receive passes the owner to StateBase::shouldProcessMessage so the
// state's message callback is dispatched; the original passes only the message, which the callbacks
// ignore, so the extra argument only shifts the register setup.
template <typename T>
int MessageReceivingStateMachine<T>::receive(const Message& message) {
    if (this->mImpl.mState == nullptr) {
        StateBase* requested = this->mImpl.mRequestedState;
        if (requested == nullptr)
            return 0;

        this->mImpl.mState = this->mImpl.mFactory->getState(requested);
        // The original dispatches to StateBase's getName() virtual when starting the state.
        this->mImpl.mState->getName();
        this->mImpl.mRequestedState = nullptr;
    }

    if (this->mImpl.mState != nullptr) {
        if (this->mImpl.mState->shouldProcessMessage(this->mBoundState.getOwner(), message))
            return 1;
    }

    if (this->mImpl.mState != nullptr)
        return this->mImpl.mState->processMessage(message);

    return 0;
}

template <typename T>
void MessageReceivingStateMachine<T>::receive(const MessageAck& ack) {
    if (this->mImpl.mState != nullptr)
        this->mImpl.mState->processMessageAck(ack);
}

template class MessageReceivingStateMachine<ksys::ui::Control>;
template class MessageReceivingStateMachine<ksys::ui::ScreenBaseEx>;
template class MessageReceivingStateMachine<uking::GameScene>;
template class MessageReceivingStateMachine<uking::OpenWorldStage>;

}  // namespace ksys::frm
