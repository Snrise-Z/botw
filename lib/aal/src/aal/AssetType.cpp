#include "aal/AssetType.h"

#include <prim/seadEnum.h>

namespace aal {

// NON_MATCHING: the lazy array initialisation keeps more values in callee-saved registers; only
// register allocation differs.
int AssetType::findRelativeIndex_(ValueType value) {
    const ValueArray& array = getArray_();
    for (int i = 0, n = array.size(); i < n; ++i) {
        if (array[i] == value)
            return i;
    }
    return -1;
}

SEAD_ENUM_EX_VALUES(AssetType, 0, 1, 0xFF)

}  // namespace aal
