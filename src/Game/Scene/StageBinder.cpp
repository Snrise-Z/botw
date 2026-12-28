#include "Game/Scene/StageBinder.h"

namespace uking {

StageBinder::StageBinder() = default;

StageBinder::~StageBinder() {
    destroyStage();
}

void StageBinder::destroyStage() {
    if (mStage) {
        delete mStage;
        mStage = nullptr;
    }
}

Stage* StageBinder::getStage() const {
    return mStage;
}

}  // namespace uking
