#include "KingSystem/Resource/resModelResourceEntryPool.h"

namespace ksys::res {

ModelResourceEntryPool::ModelResourceEntryPool() = default;

ModelResourceEntryPool::~ModelResourceEntryPool() {
    if (_48) {
        delete[] _48;
        _48 = nullptr;
        _50 = 0;
        _54 = 0;
        _58 = 0;
    }
}

}  // namespace ksys::res
