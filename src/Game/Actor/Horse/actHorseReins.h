#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A removable part of a horse (reins, mane/rope or saddle) that another actor can hold.
class HorseReins : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(HorseReins, ksys::act::Actor)
public:
    explicit HorseReins(const CreateArg& arg);
    ~HorseReins() override;

    static HorseReins* construct(const CreateArg& arg, sead::Heap* heap);

    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    void onPreDeleteStart_(PrepareArg& arg) override;
    ksys::act::Actor* getAttachedActor() override;
    bool shouldUnload(u32* out_reason) override;
    void onEnterCalcInit() override;
    void preCalc() override;
    void calc() override;
    void postCalc() override;

    enum Flag : u8 {
        BindLeft = 1 << 0,
        BindRight = 1 << 1,
        ClearFadeIn = 1 << 2,
        HideAfterCalc = 1 << 3,
        ShowRequested = 1 << 4,
        HideRequested = 1 << 5,
    };

    /// Link to the horse this part belongs to.
    ksys::act::BaseProcLink mHorseLink;
    /// Link to the actor that is currently holding this part.
    ksys::act::BaseProcLink mAttachedActorLink;
    /// Last values copied from the horse to the equipment model.
    sead::Color4u8 mDamageColor{};
    f32 mIceRatio{};
    sead::BitFlag8 mFlags{BindLeft | BindRight};
};
KSYS_CHECK_SIZE_NX150(HorseReins, 0x870);

/// Returns the horse that the equipment actor @a horse_reins belongs to, or null if there is none.
/// (0x7100e7ba64)
ksys::act::Actor* getEquipmentOwnerHorseMaybe(HorseReins* horse_reins);
/// Links @a horse_reins to @a horse, or releases the link if @a horse is null. (0x7100e7bc10)
void setEquipmentOwnerHorseMaybe(HorseReins* horse_reins, ksys::act::Actor* horse);

}  // namespace uking::act
