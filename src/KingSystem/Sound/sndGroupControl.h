#pragma once

#include <aal/Group.h>
#include <aal/GroupMgr.h>
#include <aal/SystemAccessor.h>

namespace ksys::snd {

inline void stopAllDemoSound() {
    auto* mgr = aal::SystemAccessor::getGroupMgr();
    if (!mgr)
        return;

    if (auto* group = mgr->findGroup("Demo"))
        group->stopAllSound(-1.0f);
    if (auto* group = mgr->findGroup("SystemAcrossScene"))
        group->stopAllSound(-1.0f);
}

}  // namespace ksys::snd
