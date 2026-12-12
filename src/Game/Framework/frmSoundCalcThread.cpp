#include "Game/Framework/frmSoundCalcThread.h"

namespace ksys {

void createRegionLanguageMgr(sead::Heap* heap);

}  // namespace ksys

namespace uking::frm {

void SoundCalcThread::calc_(sead::MessageQueue::Element msg) {
    ksys::createRegionLanguageMgr(mHeap);
    quit(false);
}

}  // namespace uking::frm
