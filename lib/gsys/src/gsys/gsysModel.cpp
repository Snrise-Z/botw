#include "gsys/gsysModel.h"

namespace gsys {

Model::CreateArg::CreateArg()
    : mModelUnitNum(0x40), mNumViews(1), mCreateFlags(0x01010101), mUserData(0) {}

}  // namespace gsys
