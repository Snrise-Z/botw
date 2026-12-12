#include "KingSystem/Framework/frmCalcView1Job.h"

#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/ksys.h"

namespace ksys::frm {

void CalcView1Job::invoke() {
    CalcView1();

    auto* sound_mgr = snd::SoundMgr::instance();
    if (sound_mgr)
        sound_mgr->calc();
}

}  // namespace ksys::frm
