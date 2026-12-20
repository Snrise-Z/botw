#include "Game/Actor/AI/behaviorPlayASWithBurnState.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::behavior {

PlayASWithBurnState::PlayASWithBurnState(const InitArg& arg) : Behavior(arg) {}

PlayASWithBurnState::~PlayASWithBurnState() {
    // Explicitly destroy the string members; the compiler otherwise elides the vtable pointer
    // update that the original destructor performs.
    mOnWaitASName.~SafeStringBase();
    mOnToOffASName.~SafeStringBase();
    mOffToOnASName.~SafeStringBase();
}

bool PlayASWithBurnState::init_([[maybe_unused]] sead::Heap* heap) {
    return true;
}

void PlayASWithBurnState::enter() {
    setASForBurnState(static_cast<s8>(calcNextState()));
}

void PlayASWithBurnState::calc() {
    setASForBurnState(static_cast<s8>(calcNextState()));
}

void PlayASWithBurnState::leave() {}

PlayASWithBurnState::State PlayASWithBurnState::calcNextState() {
    ksys::act::Chemical* chemical = mActor->getChemicalStuff();
    if (!chemical)
        return State::Off;

    if (chemical->mElementState == ksys::act::ElementState::Burning) {
        switch (mState) {
        case State::Off:
            return State::TurningOn;
        case State::TurningOn:
            if (auto* as_list = mActor->getASList()) {
                if (as_list->isASFinished(*mTargetIdx, *mSeqBankIdx))
                    return State::On;
            }
            break;
        case State::On:
            break;
        case State::TurningOff:
            if (auto* as_list = mActor->getASList()) {
                if (as_list->isASFinished(*mTargetIdx, *mSeqBankIdx))
                    return State::TurningOn;
            }
            break;
        }
    } else {
        switch (mState) {
        case State::Off:
            break;
        case State::TurningOff:
            if (auto* as_list = mActor->getASList()) {
                if (as_list->isASFinished(*mTargetIdx, *mSeqBankIdx))
                    return State::Off;
            }
            break;
        case State::On:
            return State::TurningOff;
        case State::TurningOn:
            if (auto* as_list = mActor->getASList()) {
                if (as_list->isASFinished(*mTargetIdx, *mSeqBankIdx))
                    return State::TurningOff;
            }
            break;
        }
    }

    return mState;
}

// NON_MATCHING: the shared epilogue block is laid out after the switch body instead of right
// after the early return, which also makes the compiler fold the two identical blocks that set
// the state back to Off into one. The logic is identical.
void PlayASWithBurnState::setASForBurnState(s8 state) {
    if (state == static_cast<s8>(State::TurningOff)) {
        if (!mOnToOffASName.isEmpty())
            mActor->refreshState();
    } else if (state == static_cast<s8>(State::TurningOn)) {
        if (!mOffToOnASName.isEmpty())
            mActor->refreshState();
    }

    if (mState == static_cast<State>(state))
        return;

    switch (state) {
    case static_cast<s8>(State::Off):
        mState = State::Off;
        break;
    case static_cast<s8>(State::TurningOn):
        if (mOffToOnASName.isEmpty()) {
            mState = State::On;
            break;
        }
        mState = State::TurningOn;
        if (!mOffToOnASName.isEmpty()) {
            if (auto* as_list = mActor->getASList())
                as_list->startAnimationMaybe(-1.0f, -1.0f, mOffToOnASName, *mTargetIdx,
                                             *mSeqBankIdx, true);
        }
        break;
    case static_cast<s8>(State::On):
        mState = State::On;
        if (!mOnWaitASName.isEmpty()) {
            if (auto* as_list = mActor->getASList())
                as_list->startAnimationMaybe(-1.0f, -1.0f, mOnWaitASName, *mTargetIdx, *mSeqBankIdx,
                                             true);
        }
        break;
    case static_cast<s8>(State::TurningOff):
        if (mOnToOffASName.isEmpty()) {
            mState = State::Off;
            break;
        }
        mState = State::TurningOff;
        if (!mOnToOffASName.isEmpty()) {
            if (auto* as_list = mActor->getASList())
                as_list->startAnimationMaybe(-1.0f, -1.0f, mOnToOffASName, *mTargetIdx,
                                             *mSeqBankIdx, true);
        }
        break;
    }
}

void PlayASWithBurnState::loadParams() {
    getS32(&mTargetIdx, "TargetIdx");
    getS32(&mSeqBankIdx, "SeqBankIdx");
    getString(&mOnWaitASName, "OnWaitASName");
    getString(&mOnToOffASName, "OnToOffASName");
    getString(&mOffToOnASName, "OffToOnASName");
}

}  // namespace uking::behavior
