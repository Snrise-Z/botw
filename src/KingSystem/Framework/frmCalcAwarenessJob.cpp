#include "KingSystem/Framework/frmCalcAwarenessJob.h"

#include "KingSystem/ActorSystem/Awareness/actAwareness.h"

namespace ksys::frm {

CalcAwarenessJob::~CalcAwarenessJob() = default;

void CalcAwarenessJob::invoke() {
    act::Awareness::instance()->calc();
}

}  // namespace ksys::frm
