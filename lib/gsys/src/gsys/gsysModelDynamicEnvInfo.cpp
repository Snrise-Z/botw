#include "gsys/gsysModelDynamicEnvInfo.h"

namespace gsys {

ModelDynamicEnvInfo::ModelDynamicEnvInfo() {
    mLocalLightMapObj = nullptr;
    mReferenceLocalLightMapObj = nullptr;
    // The light probe data and the light map parameters both have to be sent on the first update.
    mFlags = 0x02 | 0x04;
    mLightMapIndex = -1;
}

}  // namespace gsys
