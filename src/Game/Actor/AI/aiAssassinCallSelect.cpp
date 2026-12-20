#include "Game/Actor/AI/aiAssassinCallSelect.h"

#include "KingSystem/Event/evtManager.h"

namespace uking::ai {

AssassinCallSelect::AssassinCallSelect(const InitArg& arg) : EnemyCalledAppear(arg) {}

// Not `= default`: the original destructor is user-provided, so it resets the vtable before
// calling the base destructor.
AssassinCallSelect::~AssassinCallSelect() {
    ;
}

bool AssassinCallSelect::init_(sead::Heap* heap) {
    return EnemyCalledAppear::init_(heap);
}

void AssassinCallSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyCalledAppear::enter_(params);
}

void AssassinCallSelect::leave_() {
    EnemyCalledAppear::leave_();
}

void AssassinCallSelect::loadParams_() {
    EnemyCalledAppear::loadParams_();
    getStaticParam(&mChangeDemoName_s, "ChangeDemoName");
    getStaticParam(&mChangeDemoEPName_s, "ChangeDemoEPName");
}

void AssassinCallSelect::calc_() {
    EnemyCalledAppear::calc_();
}

void AssassinCallSelect::changeToAppear() {
    auto* manager = ksys::evt::Manager::instance();
    if (manager->isActiveEventNameEqualTo(mChangeDemoName_s.cstr(), mChangeDemoEPName_s.cstr())) {
        changeChild("変身デモ", nullptr);
        return;
    }

    EnemyCalledAppear::changeToAppear();
}

// NON_MATCHING: the compiler reuses the stack slot of the "変身デモ" temporary string for the
// first event name temporary (the frame is one slot smaller); the code is otherwise identical.
bool AssassinCallSelect::isDemoPlaying() {
    if (isCurrentChild("変身デモ")) {
        auto* manager = ksys::evt::Manager::instance();
        if (manager->isActiveEventNameEqualTo(mChangeDemoName_s.cstr(), mChangeDemoEPName_s.cstr()))
            return true;
    }

    return false;
}

}  // namespace uking::ai
