#include "KingSystem/Framework/frmFramework.h"

#include "Game/Framework/frmMethodTreeMgr.h"
#include "KingSystem/System/SystemState.h"

namespace ksys::frm {

sead::MethodTreeMgr* Framework::createMethodTreeMgr_(sead::Heap* heap) {
    return new (heap, 8) uking::MethodTreeMgr();
}

Framework* Framework::instance() {
    return sSystemState.framework;
}

}  // namespace ksys::frm