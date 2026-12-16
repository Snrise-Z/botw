#include "Game/Actor/actArmorBase.h"

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPlayerArmors.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "gsys/gsysMaterialAnmSlot.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelAnimation.h"
#include "gsys/gsysModelUnit.h"

namespace uking::act {

ArmorBase::ArmorBase(const ksys::act::BaseProc::CreateArg& arg) : Actor(arg) {
    // Armor actors are easier on the job system than regular actors.
    mJobPriority = 0;

    // The torso armor the player starts the game with keeps its pre-calc and calc jobs.
    if (getName() != "Item_Conductor") {
        mJobHandlers[u32(ksys::act::JobType::PreCalc)] = nullptr;
        mJobHandlers[u32(ksys::act::JobType::Calc2)] = nullptr;
    }
}

// NON_MATCHING: codegen only: the compiler emits a call to the out-of-line BoneCopyActorBind
// destructor (its definition is in another translation unit) instead of inlining it, so the
// ActorBind base subobject teardown is not duplicated here. Every member is destroyed in the same
// order, and the deleting destructor and the this-adjusting thunks differ in the same way.
ArmorBase::~ArmorBase() = default;

ksys::act::BaseProc::InitResult ArmorBase::init_() {
    bool belt_visible = true;

    // The torso armor hides its belt while no weapon is out.
    if (getProfile() == "ArmorUpper" && !isAnyWeaponGuideFlagSet() &&
        getName() == "Armor_Default_Upper") {
        auto* model = mModel;
        const auto key = model->searchMaterial("Mt_Belt_B");
        model->getUnits()[key.model_unit_index]->mModelUnit->setMaterialVisible(key.material_index,
                                                                                false);
        belt_visible = false;
    }

    mBeltVisible = belt_visible;
    return ksys::act::BaseProc::InitResult::Ok;
}

bool ArmorBase::prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) {
    mBoneCopyActorBind.init(heap, mModel);
    return true;
}

void ArmorBase::onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) {
    mBoneCopyActorBind.reset();
}

ksys::act::Actor* ArmorBase::m31() {
    return getArmorWearerActor(this);
}

void ArmorBase::onEnterCalcInit() {}

void ArmorBase::preCalc() {
    if (getArmorWearerActor(this))
        syncWithWearer();
}

void ArmorBase::m70() {
    if (getProfile() != "ArmorExtra2")
        return;

    syncWithWearer();

    if (!isEventActive())
        return;

    auto* wearer = getArmorWearerActor(this);
    if (!wearer)
        return;

    if (wearer->getAiInhibitor())
        return;

    const auto* map_object = wearer->getMapObject();
    if (map_object && map_object->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))
        return;

    if (mXLink)
        mXLink->mFlags &= ~u32(ksys::xlink::ActorEffects::Flag::SyncedWithWearer);
}

void ArmorBase::postCalc() {
    if (getProfile() == "ArmorExtra2") {
        // Mirror the name of the wearer's torso armor.
        const sead::SafeString* name = &sead::SafeString::cEmptyString;
        {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (auto* wearer = getArmorWearerActor(this)) {
                if (auto* armors = wearer->getArmors()) {
                    ksys::act::acquireActor(&armors->getLink(1), &accessor);
                    if (accessor.hasProc())
                        name = &accessor.getName();
                }
            }
        }

        mOwnerName = *name;
        return;
    }

    if (auto* wearer = getArmorWearerActor(this))
        syncWithWearer();
    else
        handleModelFadeInOutAndFadeDelete();

    syncArmorASWithWearer(this);
    updateArmorUpperMantMaterials(this);

    if (!mBeltVisible && isAnyWeaponGuideFlagSet()) {
        auto* model = mModel;
        const auto key = model->searchMaterial("Mt_Belt_B");
        model->getUnits()[key.model_unit_index]->mModelUnit->setMaterialVisible(key.material_index,
                                                                                true);
        mBeltVisible = true;
    }

    updateArmorExtraHiddenFlagMaybe(this);
}

int ArmorBase::getCalcTiming() {
    return getProfile() == "ArmorExtra2" ? 0 : 1;
}

ksys::act::Chemical* ArmorBase::getChemicalStuff() {
    auto* wearer = getArmorWearerActor(this);
    if (!wearer)
        return nullptr;

    return wearer->getChemicalStuff();
}

// NON_MATCHING: codegen only: the material animation slot index is kept in a different register,
// the AnimationAccessKey validity test materialises the 0xffff mask instead of complementing the
// key, and one more callee-saved register is spilled.
void ArmorBase::applyDyeColor(const s32* index) {
    if (!mEnableDynamicColorChange)
        return;

    const u32 frame = *index;
    if (frame > 15)
        return;

    auto* model = mModel;
    mMaterialAnmFrame = frame;
    if (!model)
        return;

    auto* animation = model->getAnimation();
    if (!animation)
        return;

    auto& slots = animation->getMaterialAnmSlots();
    const s32 num = slots.size();
    if (num < 2)
        return;

    if (slots[num - 1].mKey.isValid())
        animation->setMaterialAnmFrame(num - 1, mMaterialAnmFrame);

    const s32 second = num - 2;
    if (slots[second > 0 ? second : 0].mKey.isValid())
        animation->setMaterialAnmFrame(second, mMaterialAnmFrame);

    model->applyAnimationTo(model, 2);
}

void ArmorBase::syncWithWearer() {
    Actor::x_57(getArmorWearerActor(this));

    if (getProfile() == "ArmorExtra2" && mXLink)
        mXLink->mFlags |= u32(ksys::xlink::ActorEffects::Flag::SyncedWithWearer);
}

bool ArmorBase::m86() {
    if (!getArmorWearerActor(this) || !getArmorWearerActor(this)->checkFlag(ActorFlag::IsSheathed))
        return Actor::m86();

    return false;
}

}  // namespace uking::act
