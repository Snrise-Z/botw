#include "KingSystem/Framework/frmCalcFrameJob1.h"

#include "KingSystem/ActorSystem/actDebug.h"
#include "KingSystem/ksys.h"

namespace ksys::frm {

CalcFrameJob1::~CalcFrameJob1() = default;

void CalcFrameJob1::invoke() {
    CalcAttentionAndVibration();
    CalcPlayReportAndStatsMgr();

    auto* actor_debug = act::ActorDebug::instance();
    if (!actor_debug || actor_debug->hasFlag(act::ActorDebug::Flag::EnableQuestAndWorldCalc))
        CalcQuestAndEventAndActorDeleteOrPreload();
}

}  // namespace ksys::frm
