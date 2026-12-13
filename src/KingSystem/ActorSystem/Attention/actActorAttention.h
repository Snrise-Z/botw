#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace ksys::act {

class AttClient;

/// Per-actor attention system. This is only a partial definition; only the fields
/// needed by AttClient are modelled so far.
class ActorAttention {
public:
    /// Returns whether the client with the given name exists and is enabled.
    bool isAttClientEnabled(const sead::SafeString& client) const;

    s32 getNumClients() const { return mNumClients; }

private:
    // TODO: model the remaining fields.
    /* 0x00 */ u8 _0[0x10];
    /* 0x10 */ s32 mNumClients;
    /* 0x14 */ u8 _14[4];
    /* 0x18 */ AttClient* mClients;
};

}  // namespace ksys::act
