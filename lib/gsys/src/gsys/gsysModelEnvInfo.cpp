#include "gsys/gsysModelEnvInfo.h"

namespace gsys {

ModelEnvInfo::ModelEnvInfo() {
    mEnvObjSetIndex = -1;
    mLightMapIndices.fill(-1);
}

ModelEnvInfo::~ModelEnvInfo() {}

}  // namespace gsys
