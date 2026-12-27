#pragma once

#include <container/seadListImpl.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// Actor that emits ambient bird/insect sounds from a fixed point in the world.
class EnvSeEmitPoint : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(EnvSeEmitPoint, ksys::act::Actor)

public:
    explicit EnvSeEmitPoint(const CreateArg& arg) : Actor(arg) {}
    ~EnvSeEmitPoint() override;

    static EnvSeEmitPoint* construct(const CreateArg& arg, sead::Heap* heap);
    void preCalc() override;
    void setCulled(bool culled);
    void updateListenerDistance();

    enum class Kind : s32 { Invalid = -1, Insect, Bird };

    Kind mKind = Kind::Invalid;
    f32 mListenerDistance = 0.0f;
    /// The list culls emitters beyond the nearest four insects or six birds.
    bool mIsCulled = false;
    bool mHasSound = false;
    f32 mForestDensity = 0.0f;
    bool mIsInitialized = false;
    /// Copied from the per-kind flag when added to the list, cleared on removal.
    bool mListFlag = false;
    sead::ListNode mListNode;
};
KSYS_CHECK_SIZE_NX150(EnvSeEmitPoint, 0x860);
static_assert(offsetof(EnvSeEmitPoint, mIsCulled) == 0x844);
static_assert(offsetof(EnvSeEmitPoint, mHasSound) == 0x845);
static_assert(offsetof(EnvSeEmitPoint, mForestDensity) == 0x848);
static_assert(offsetof(EnvSeEmitPoint, mIsInitialized) == 0x84c);
static_assert(offsetof(EnvSeEmitPoint, mListNode) == 0x850);

}  // namespace ksys::snd
