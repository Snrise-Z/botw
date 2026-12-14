#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {

class BaseProc;

/// Iterates over the procs of a BaseProcMgr to find the one whose "UniqueName" parameter matches
/// a given name.
class ActorUniqueNameSearch : public sead::FixedSafeString<128> {
public:
    explicit ActorUniqueNameSearch(const sead::SafeString& name);

    /// Callback for BaseProcMgr::forEachProc; links the matching proc into mLink.
    void search(BaseProc* proc);

    /// The link of the proc that matched, if any.
    BaseProcLink mLink;  // 0x98
};

}  // namespace ksys::act
