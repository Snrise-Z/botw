#include "Game/Scene/StageBinder.h"

namespace uking {

StageBinder::~StageBinder() {
    if (mData) {
        mData->release();
        mData = nullptr;
    }
}

}  // namespace uking
