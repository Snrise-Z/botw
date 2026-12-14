#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// A polymorphic descriptor holding a resource path together with a few state flags.
///
/// NOTE: the original class derives from a sead RTTI base, so its
/// checkDerivedRuntimeTypeInfo() (0x7101200990) walks that base's type info. As the base is not
/// identified yet, this model only declares the class's own RTTI; that function is therefore left
/// undecompiled in data/uking_functions.csv.
///
/// The flags below are only written (by the constructors and by ModelCreator::init); no decompiled
/// function reads them, so their individual meaning is unknown. mIsEnabled is enabled by both
/// constructors and cleared by ModelCreator::init right after it has loaded the UMii construction
/// info and netfp; the remaining flags keep their offset-based names.
class ResourcePath {
    SEAD_RTTI_BASE(ResourcePath)
public:
    ResourcePath();

    bool _8 = true;          // 0x8
    bool mIsEnabled = true;  // 0x9
    bool _a = false;         // 0xa
    bool _b = true;          // 0xb

    sead::SafeString mPath;  // 0x10
};
KSYS_CHECK_SIZE_NX150(ResourcePath, 0x20);

}  // namespace ksys::res
