#include "KingSystem/Chemical/chmWorld.h"

namespace ksys::chm {

World::InitArg::InitArg()
    : mMaxObjects(0x400), mMaxElementInstances(0x400), mName(sead::SafeString::cEmptyString),
      mElementMgr(nullptr) {}

}  // namespace ksys::chm
