#include "aal/AssetType.h"

namespace aal {

int AssetType::findRelativeIndex_(ValueType value) {
    const ValueArray& array = getArray_();
    for (int i = 0, n = array.size(); i < n; ++i) {
        if (array[i] == value)
            return i;
    }
    return -1;
}

}  // namespace aal
