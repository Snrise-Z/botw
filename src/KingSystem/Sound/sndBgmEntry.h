#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

namespace ksys::snd {

/// The primary interface shared by EventBgm and EventBgmRemainsBattleBase.
/// The secondary SLink callback interface is not needed for a name lookup.
class BgmEntry {
public:
    virtual ~BgmEntry();
    SEAD_RTTI_BASE(BgmEntry)

    virtual void calc();
    virtual const sead::SafeString& getName() const;
};

}  // namespace ksys::snd
