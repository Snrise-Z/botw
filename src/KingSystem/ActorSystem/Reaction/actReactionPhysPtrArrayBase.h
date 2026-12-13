#pragma once

#include <prim/seadRuntimeTypeInfo.h>

namespace ksys::reaction {

/// Base class of ReactionPhysPtrArray; it only provides sead RTTI and a virtual destructor.
class ReactionPhysPtrArrayBase {
    SEAD_RTTI_BASE(ReactionPhysPtrArrayBase)
public:
    virtual ~ReactionPhysPtrArrayBase() = default;
};

}  // namespace ksys::reaction
