#include "Game/Actor/actActorUnitList.h"

namespace uking::act {

// NON_MATCHING: If the head has the wrong owner, the compiler repeats the comparison of the
// cached owner pointers instead of emitting a separate infinite loop. Neither path advances.
void ActorUnitList::clear() {
    while (auto* unit = mHead) {
        if (unit->mList == this) {
            mHead = unit->mNext;
            if (mHead)
                mHead->mPrev = nullptr;
            unit->mNext = nullptr;
            unit->mList = nullptr;
            unit->mPrev = nullptr;
        }
    }
}

void ActorUnitList::update() {
    auto* owner = mOwner;
    for (auto* unit = mHead; unit; unit = unit->mNext)
        unit->calc(owner);
}

void ActorUnitList::append(ActorUnit* unit) {
    if (unit->isRegistered())
        return;

    if (mHead) {
        auto* tail = mHead;
        while (tail->mNext)
            tail = tail->mNext;
        tail->mNext = unit;
        unit->mPrev = tail;
    } else {
        mHead = unit;
    }
    unit->mList = this;
}

}  // namespace uking::act
