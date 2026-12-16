#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Base class of DropData.
///
/// The base class only provides the RTTI machinery: its typeinfo is a plain Root typeinfo, it has
/// no data members of its own and no member function of its own is emitted. The original's name
/// for it therefore cannot be recovered from the binary (sead typeinfos do not store class names
/// and the class has no symbols), so the name used here is a placeholder.
class DropDataBase {
    SEAD_RTTI_BASE(DropDataBase)
};
KSYS_CHECK_SIZE_NX150(DropDataBase, 0x8);

}  // namespace uking::act
