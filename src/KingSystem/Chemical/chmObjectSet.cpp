#include "KingSystem/Chemical/chmObjectSet.h"

#include "KingSystem/Chemical/chmSystem.h"

namespace ksys::chm {

ObjectSet::ObjectSet() = default;

ObjectSet::~ObjectSet() {
    System::checkDebugDestroy(this);
    update(false);
    mBodies.freeBuffer();
    mBodies2.freeBuffer();
    mNumBodies2 = 0;
}

}  // namespace ksys::chm
