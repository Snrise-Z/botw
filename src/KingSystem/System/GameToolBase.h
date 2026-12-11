#pragma once

#include <prim/seadRuntimeTypeInfo.h>

namespace ksys {

// FIXME: incomplete. Only the RTTI interface and the virtual destructor are modelled; the base's
// other virtual functions and its fields (where the derived GameTool's members start) are not
// decompiled yet.
class GameToolBase {
public:
    SEAD_RTTI_BASE(GameToolBase)

    virtual ~GameToolBase();
};

}  // namespace ksys
