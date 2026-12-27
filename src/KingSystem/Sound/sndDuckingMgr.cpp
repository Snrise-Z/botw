#include "KingSystem/Sound/sndDuckingMgr.h"

namespace ksys::snd {

DuckingMgr::DuckingMgr() = default;

// NON_MATCHING: The original inlines the DuckerType overload on a match, including its second
// entry lookup after setting the request flag and resetting the timer.
DuckingMgr::Entry* DuckingMgr::startDucking(const sead::SafeString& name) {
    for (auto type : DuckerType()) {
        if (name == type.text())
            return startDucking(type);
    }
    return nullptr;
}

// NON_MATCHING: The DuckerType overload is called out of line here. The original inlines the
// request flag clear and the conditional call to GroupDucker::suspend.
void DuckingMgr::stopDucking(const sead::SafeString& name, bool kill) {
    for (auto type : DuckerType()) {
        if (name == type.text()) {
            stopDucking(type, kill);
            return;
        }
    }
}

}  // namespace ksys::snd
