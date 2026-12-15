#include "aal/AssetType.h"

namespace aal {

int AssetType::findRelativeIndex_(ValueType value) {
    const ValueArray& array = getValueArray_();
    for (int i = 0, n = array.size(); i < n; ++i) {
        if (array[i] == value)
            return i;
    }
    return -1;
}

int AssetType::getArray_() {
    return getValueArray_()[mIdx];
}

}  // namespace aal
