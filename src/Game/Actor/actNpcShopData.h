#pragma once

#include <prim/seadSafeString.h>

namespace ksys::res {
class Shop;
}

namespace uking::act {

/// @return whether the given shop table can create a make item list, taking porch materials into
/// account as requested.
bool canCreateMakeItemList(ksys::res::Shop* shop, const sead::SafeString& table_name,
                           bool include_porch_main_mat, bool include_porch_sub_mat);

}  // namespace uking::act
