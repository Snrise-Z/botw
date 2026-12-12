#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::behavior {

class CreateEaselBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CreateEaselBase, ksys::act::ai::Behavior)
public:
    explicit CreateEaselBase(const InitArg& arg);
    ~CreateEaselBase() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    /// Returns the actor to create. An empty string means that no actor should be created.
    virtual const char* getActorName();

    /// Whether the created actor should be woken up once its creation has completed.
    virtual bool shouldWakeCreatedActor();

protected:
    /* 0x28 */ const bool* mIsNoSystemDelete_s{};
    /* 0x30 */ sead::SafeString mActorName_s{};
    /* 0x40 */ const sead::Vector3f* mOffset_s{};
    /* 0x48 */ ksys::act::BaseProcHandle mHandle;
};
KSYS_CHECK_SIZE_NX150(CreateEaselBase, 0x58);

}  // namespace uking::behavior
