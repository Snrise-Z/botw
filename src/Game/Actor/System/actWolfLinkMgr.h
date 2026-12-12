#pragma once

#include <heap/seadDisposer.h>

namespace uking {

class WolfLinkMgr {
    SEAD_SINGLETON_DISPOSER(WolfLinkMgr)

public:
    virtual ~WolfLinkMgr();
};

}  // namespace uking
