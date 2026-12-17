#include "Game/Scene/StageBinder.h"

namespace uking {

StageBinder::~StageBinder() {
    if (mStage) {
        delete mStage;
        mStage = nullptr;
    }
}

}  // namespace uking
