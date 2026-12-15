#include "aal/IAssetList.h"

namespace aal {

bool IAssetList::isDirty() const {
    return false;
}

void IAssetList::clearDirty() {}

}  // namespace aal
