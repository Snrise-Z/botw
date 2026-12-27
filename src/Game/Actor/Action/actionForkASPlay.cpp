#include "Game/Actor/Action/actionForkASPlay.h"

namespace uking::action {

ForkASPlay::ForkASPlay(const InitArg& arg) : ForkASPlayBase(arg) {}

ForkASPlay::~ForkASPlay() = default;

const char* ForkASPlay::getASName() {
    return mASName_s.cstr();
}

void ForkASPlay::loadParams_() {
    ForkASPlayBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

}  // namespace uking::action
