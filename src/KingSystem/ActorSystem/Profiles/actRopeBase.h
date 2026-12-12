#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class RopeBase : public Actor {
    SEAD_RTTI_OVERRIDE(RopeBase, Actor)

public:
    explicit RopeBase(const CreateArg& arg);
    ~RopeBase() override;

    void enableContactLayer(phys::ContactLayer layer);

    void actorHpStuff() override;

    virtual void m148() {}
    virtual void m149() {}
    virtual void m150();

private:
    // 0x840
    u8 _840[0x80];
    // 0x8c0
    BaseProcLink mRopeActorLinks[2];
    // 0x8e0
    u8 _8e0[0xf0];
    // 0x9d0
    BaseProcHandle mHandle;
    // 0x9e0
    u8 _9e0[0x20];
};
KSYS_CHECK_SIZE_NX150(RopeBase, 0xa00);

}  // namespace ksys::act
