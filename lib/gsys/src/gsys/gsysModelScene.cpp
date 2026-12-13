#include "gsys/gsysModelScene.h"

namespace gsys {

ModelScene::CreateArg::CreateArg()
    : mNumViews(1), mName(sead::SafeString::cEmptyString), mFlags(0), mAllocateArg() {}

}  // namespace gsys
