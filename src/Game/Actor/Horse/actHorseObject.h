#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// An actor that is attached to a horse: it copies the horse's damage colour, ice ratio,
/// model opacity and visibility onto its own model and binds its bones to the horse's bones.
class HorseObject : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(HorseObject, ksys::act::Actor)
public:
    explicit HorseObject(const ksys::act::BaseProc::CreateArg& arg);
    ~HorseObject() override;

    static HorseObject* construct(const ksys::act::BaseProc::CreateArg& arg, sead::Heap* heap);

    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) override;
    ksys::act::Actor* getAttachedActor() override;
    bool shouldUnload(u32* out_reason) override;
    void onEnterCalcInit() override;
    void preCalc() override;
    void calc() override;
    void postCalc() override;
    bool handleActorMessage(const ksys::Message* message) override;

private:
    /// Shows or hides the material called @a name on the object's model.
    void setMaterialVisible(const char* name, bool visible);
    /// Applies the pending visibility state to the actor flags.
    void updateVisibilityState();

    /// Message that shows or hides the mane materials; the user data is used as the visible flag.
    static constexpr u32 cManeVisibilityMessage = 0x03800002;

    /// Link to the horse this object belongs to.
    // 0x840
    ksys::act::BaseProcLink mHorseLink;
    /// Binds the object's model bones to the horse's bones.
    // 0x850
    ksys::act::MultiBoneActorBind16 mMultiBoneBind;
    /// The horse's damage colour, which is applied to the object's model.
    // 0x1408
    sead::Color4u8 mDamageColor{};
    /// The ice ratio copied from the horse's chemical.
    // 0x140c
    f32 mIceRatio = 0.0f;
    /// Visibility state flags. Bit 0 requests clearing the fade-in create flag; bits 1 and 2
    /// request that the actor become visible or invisible respectively.
    // 0x1410
    u8 mFlags = 0;
};
KSYS_CHECK_SIZE_NX150(HorseObject, 0x1418);

}  // namespace uking::act
