#include "Game/Actor/Action/actionEatWithAS.h"

namespace uking::action {

EatWithAS::EatWithAS(const InitArg& arg) : Eat(arg) {}

// The explicit member destructor call is what keeps this destructor from being emitted as an alias
// of Eat's destructor. SafeStringBase's destructor is trivial, so it has no other effect.
EatWithAS::~EatWithAS() {
    mASName_s.~SafeStringBase();
}

void EatWithAS::loadParams_() {
    Eat::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void EatWithAS::playEatAS() {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
}

}  // namespace uking::action
