#include "KingSystem/Framework/frmLODJob.h"

#include "KingSystem/ActorSystem/actLODMgr.h"

namespace ksys::frm {

void LODJob::invoke() {
    act::LODMgr::instance()->calc();
}

}  // namespace ksys::frm
