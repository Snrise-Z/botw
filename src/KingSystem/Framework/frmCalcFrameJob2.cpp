#include "KingSystem/Framework/frmCalcFrameJob2.h"

#include "KingSystem/ActorSystem/actDebug.h"
#include "KingSystem/ksys.h"

namespace ksys::frm {

CalcFrameJob2::~CalcFrameJob2() = default;

void CalcFrameJob2::invoke() {
    auto* actor_debug = act::ActorDebug::instance();
    if (!actor_debug || actor_debug->hasFlag(act::ActorDebug::Flag::EnableQuestAndWorldCalc))
        CalcWorldMgr();
}

}  // namespace ksys::frm
