#include "KingSystem/Sound/sndSoundSystemActor.h"

#include <new>

#include "KingSystem/ActorSystem/actBaseProcJob.h"

namespace ksys::snd {

SoundSystemActor::~SoundSystemActor() = default;

SoundSystemActor* SoundSystemActor::construct(const CreateArg& arg, sead::Heap* heap) {
    auto* actor = new (heap, std::nothrow) SoundSystemActor(arg);
    if (actor) {
        actor->mJobHandlers[int(act::JobType::Calc1)] = nullptr;
        actor->mJobHandlers[int(act::JobType::Calc2)] = nullptr;
        actor->mJobPriority = 0xf;
    }

    return actor;
}

}  // namespace ksys::snd
