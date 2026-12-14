#include "KingSystem/System/UI/euiDecisionButton.h"

#include "KingSystem/System/UI/euiLayoutEx.h"

namespace eui {

const char* DecisionButton::getClassName() const {
    return "DecisionButton";
}

DecisionButton::DecisionButton(const DecisionButton& other, LayoutEx* layout, sead::Heap* heap)
    : AnimButton() {
    AnimButton::CloneImpl_(other, layout, heap);
    mFlags |= Flag_DecisionButton;
}

DecisionButton::~DecisionButton() = default;

// NON_MATCHING: the compiler tests State::Off with a zero test before the cancel and off-start
// comparisons, so the dispatch compares the states in a different order; the transitions are
// identical.
bool DecisionButton::ProcessOn() {
    switch (mState) {
    case State::Cancel:
        return false;
    case State::Off:
    case State::OffStart:
        StartOn();
        ChangeState(State::OnStart);
        return true;
    default:
        return true;
    }
}

// NON_MATCHING: the two state comparisons are combined into a single bit test instead of two
// separate comparisons; the transition is identical.
bool DecisionButton::ProcessOff() {
    if (mState == State::On || mState == State::OnStart) {
        StartOff();
        ChangeState(State::OffStart);
    }

    return true;
}

void DecisionButton::FinishDown() {
    ChangeState(State::Down);
}

}  // namespace eui
