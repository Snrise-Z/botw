#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelAccessKey.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {

namespace res {
class AttClientList;
}

namespace act {

class Actor;
class ActorParam;
class AttClient;

/// Per-actor attention system. This is only a partial definition; only the fields needed by
/// AttClient are modelled so far.
class ActorAttention {
public:
    /// Arguments used to create a new ActorAttention.
    struct InitArg {
        ActorParam* actor_param;
        sead::Heap* heap;
        Actor* actor;
    };

    ~ActorAttention();

    /// Enables every attention client.
    void enableAllClients();

    /// Disables every attention client.
    void disableAllClients();

    /// Returns the client with the given name, or nullptr if there is no such client.
    AttClient* getClientByName(const sead::SafeString& client);

    /// Enables the client with the given name.
    /// @return whether a client with that name was found.
    bool enableClient(const sead::SafeString& client);

    /// Disables the client with the given name.
    /// @return whether a client with that name was found.
    bool disableClient(const sead::SafeString& client);

    /// Returns whether the client with the given name exists and is enabled.
    bool isAttClientEnabled(const sead::SafeString& client) const;

    s32 getNumClients();

    /// Returns the attention client at @a idx, or nullptr if the index is out of range.
    AttClient* getClientByIdx(s32 idx) const;

    /// Allocates and initialises an ActorAttention for the actor described by @a arg.
    static ActorAttention* make(const InitArg& arg);

private:
    void init();

    /* 0x00 */ res::AttClientList* mAttClientList{};
    /* 0x08 */ Actor* mActor{};
    /* 0x10 */ s32 mNumClients{};
    /* 0x18 */ AttClient* mClients{};
    /* 0x20 */ gsys::BoneAccessKeyEx mBoneKey{};
    /* 0x58 */ f32 mRange = -1.0f;
};
KSYS_CHECK_SIZE_NX150(ActorAttention, 0x60);

}  // namespace act
}  // namespace ksys
