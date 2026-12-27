#include "KingSystem/Sound/sndSceneBgmEmitter.h"

#include <aal/Arbiter.h>
#include <aal/Emitter.h>
#include <aal/SystemAccessor.h>

namespace ksys::snd {

SceneBgmEmitter::SceneBgmEmitter(sead::Heap*) {
    if (auto* arbiter = aal::SystemAccessor::getArbiter()) {
        mEmitter = arbiter->allocEmitter(nullptr, "Emitter");
        if (mEmitter)
            mEmitter->getSpatialSetting().setPositioned(false);
    }
}

SceneBgmEmitter::~SceneBgmEmitter() {
    if (mEmitter) {
        if (auto* arbiter = aal::SystemAccessor::getArbiter()) {
            arbiter->freeEmitter(mEmitter);
            mEmitter = nullptr;
        }
    }
}

}  // namespace ksys::snd
