#include "gsys/gsysModelAnimationDebugInfo.h"

namespace gsys {

ModelAnimationDebugInfo::~ModelAnimationDebugInfo() {
    delete[] mSkeletalAnimBuffer0;
    delete[] mSkeletalAnimBuffer1;
}

}  // namespace gsys
