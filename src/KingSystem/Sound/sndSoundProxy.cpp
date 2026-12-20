#include "KingSystem/Sound/sndSoundProxy.h"

#include <new>

#include "KingSystem/ActorSystem/actBaseProcJob.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Sound/sndSoundProxyMgr.h"

namespace ksys::snd {

SoundProxy::~SoundProxy() {
    SoundMgr::instance()->mSoundProxyMgr->remove(this);
}

bool SoundProxy::prepareInit_(sead::Heap* heap, PrepareArg& arg) {
    return true;
}

SoundProxy* SoundProxy::construct(const CreateArg& arg, sead::Heap* heap) {
    auto* proxy = new (heap, std::nothrow) SoundProxy(arg);
    if (!proxy)
        return nullptr;

    proxy->mJobPriority = 0xf;
    proxy->mJob1.bind(proxy, &SoundProxy::job1_2);
    proxy->getJobHandler(act::JobType::Calc2) = nullptr;

    SoundMgr::instance()->mSoundProxyMgr->add(proxy);
    return proxy;
}

}  // namespace ksys::snd
