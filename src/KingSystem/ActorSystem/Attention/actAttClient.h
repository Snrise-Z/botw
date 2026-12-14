#pragma once

#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/Attention/actAttCheck.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/Resource/Actor/resResourceAttClient.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

class AttClient {
public:
    AttClient();
    ~AttClient();

    bool init(Actor* actor, res::AttClientList::Client* client, sead::Heap* heap);

    void resetEnabled();
    void enable();
    void disable();
    void setEnabled(bool enabled);
    bool isEnabled() const;

    const sead::SafeString& getName() const;

    /// Returns the action code configured on this client's resource.
    AttActionCode getActionCode() const;

    void setCallback(void* callback);

    // Not part of this decompilation unit.
    void init_0();

private:
    enum class State {
        Normal = 0,
        ForceEnabled = 1,
        SystemControlled = 2,
    };

    /* 0x00 */ Actor* mActor = nullptr;
    /* 0x08 */ res::AttClientList::Client* mClient = nullptr;
    /* 0x10 */ AttPriorityType mPriorityType = AttPriorityType::Obj;
    /* 0x14 */ f32 mDistance = 0.0f;
    /* 0x18 */ f32 mRangeMin = 0.0f;
    /* 0x1c */ f32 mRangeMax = 1.0f;
    /* 0x20 */ f32 mSearchDistance = 0.0f;
    /* 0x28 */ void* mCallback = nullptr;
    /* 0x30 */ void* _30 = nullptr;
    /* 0x38 */ sead::Buffer<AttCheck> mChecks;
    /* 0x48 */ sead::Vector3f _48;
    /* 0x54 */ u32 _54 = 0;
    /* 0x58 */ u32 _58 = 0;
    /* 0x5c */ State mState = State::Normal;
    /* 0x60 */ bool mEnabled = true;
    /* 0x61 */ bool mRegistered = false;
    /* 0x62 */ bool mIsSpecialAction = false;
};
KSYS_CHECK_SIZE_NX150(AttClient, 0x68);

// Undecompiled helper that fills in the default attention range; see AttClient::init.
void setAttRange(f32* min, f32* max);

}  // namespace ksys::act
