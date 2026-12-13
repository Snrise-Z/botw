#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::snd {

/// An actor that manages the sound system for the current stage.
class SoundSystemActor : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(SoundSystemActor, ksys::act::Actor)
public:
    explicit SoundSystemActor(const CreateArg& arg) : Actor(arg) {}
    ~SoundSystemActor() override;

    static SoundSystemActor* construct(const CreateArg& arg, sead::Heap* heap);
};
KSYS_CHECK_SIZE_NX150(SoundSystemActor, 0x840);

}  // namespace ksys::snd
