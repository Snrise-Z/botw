#include "Game/Actor/Horse/actHorseObject.h"

#include <gsys/gsysMaterialAccessKey.h>
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadVector.h>

#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

HorseObject::HorseObject(const ksys::act::BaseProc::CreateArg& arg) : ksys::act::Actor(arg) {}

HorseObject::~HorseObject() = default;

HorseObject* HorseObject::construct(const ksys::act::BaseProc::CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) HorseObject(arg);
}

bool HorseObject::prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) {
    return true;
}

void HorseObject::onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) {}

ksys::act::Actor* HorseObject::getAttachedActor() {
    return sead::DynamicCast<ksys::act::Actor>(mHorseLink.getProc(nullptr, nullptr));
}

bool HorseObject::shouldUnload(u32* out_reason) {
    if (mHorseLink.hasProc())
        return false;

    return shouldUnloadBecauseOfDistance(out_reason);
}

void HorseObject::onEnterCalcInit() {
    if (mFlags & 1)
        clearFadeInCreate();

    mFlags = 0;
    mMultiBoneBind.reset();
    setModelBindInfo(&mMultiBoneBind);

    mDamageColor = {};
    ksys::gfx::UkingModelRenderOptionsMgr::instance()->setDamageColor(
        getModel(), sead::Color4f(0.0f, 0.0f, 0.0f, 0.0f));

    mIceRatio = 0.0f;
    ksys::gfx::UkingModelRenderOptionsMgr::instance()->setIceRatio(getModel(), 0.0f);
}

// NON_MATCHING: only the instruction scheduling and register allocation differ; the binding
// calls, the wind selection and the damage colour conversion are ordered differently but the
// calls, conditions and values stored are identical.
void HorseObject::preCalc() {
    if (!getModel())
        return;

    auto* horse = sead::DynamicCast<ksys::act::Actor>(mHorseLink.getProc(nullptr, nullptr));
    if (!horse) {
        if (mMultiBoneBind.getEntries()->isReady(this))
            mMultiBoneBind.reset();
    } else {
        if (!horse->getModel())
            return;

        if (!mMultiBoneBind.getEntries()->isReady(this)) {
            mMultiBoneBind.getEntries()->bind(horse, sead::SafeString("Root"), this,
                                              sead::SafeString(""), sead::Matrix34f::ident, true);
            mMultiBoneBind.update(horse, this, mMultiBoneBind.getCount() != 0,
                                  mMultiBoneBind.getEntries(), true);
        }

        if (mPhysics) {
            auto* physics = mPhysics;
            if (auto* rideable = horse->getRideable()) {
                // Bits 18 and 19 of the rideable's flags mark the ride states that keep the
                // cloth from being simulated with the gear animation.
                if (rideable->mASController.mASRequestFlags & 0x8) {
                    physics->enableModelEffect();
                } else if (rideable->mFlags.isBitOn(18) || rideable->mFlags.isBitOn(19)) {
                    physics->disableModelEffect();
                    physics->setClothWindFlags(false, true);
                } else {
                    physics->disableModelEffect();
                    physics->setClothWindFlags(true, true);
                }
            }

            // Copy the wind acting on the horse's chemical to the cloth so the mane reacts to
            // the same wind.
            if (auto* chemical = horse->getChemicalStuff()) {
                physics->setClothWindEnabled(true);
                const sead::Vector3f* wind = (chemical->mFlags & (1u << 24)) ?
                                                 &sead::Vector3f::zero :
                                                 &chemical->mWindVelocity;
                physics->setClothWindVelocity(*wind);
            } else {
                physics->setClothWindEnabled(false);
            }
        }

        if (auto* chemical = horse->getChemicalStuff()) {
            // Bit 16 of the material attribute marks materials that have an ice ratio.
            if ((chemical->mMaterial->attribute.ref() & (1u << 16)) &&
                chemical->mIceRatio != mIceRatio) {
                mIceRatio = chemical->mIceRatio;
                ksys::gfx::UkingModelRenderOptionsMgr::instance()->setIceRatio(getModel(),
                                                                               mIceRatio);
            }
        }

        if (horse->checkDerivedRuntimeTypeInfo(HorseBase::getRuntimeTypeInfoStatic())) {
            auto* horse_base = static_cast<HorseBase*>(horse);
            if (!(mDamageColor == horse_base->mDamageColor)) {
                mDamageColor = horse_base->mDamageColor;
                ksys::gfx::UkingModelRenderOptionsMgr::instance()->setDamageColor(
                    getModel(), sead::Color4f(mDamageColor.r / 255.0f, mDamageColor.g / 255.0f,
                                              mDamageColor.b / 255.0f, mDamageColor.a / 255.0f));
            }
        }

        setModelOpacity(horse->getModelOpacity());
        setModelEffectAmount(horse->getModelEffectAmount());
    }

    updateVisibilityState();
}

void HorseObject::calc() {
    auto* horse = sead::DynamicCast<ksys::act::Actor>(mHorseLink.getProc(nullptr, nullptr));
    if (horse)
        setModelOpacity(horse->getModelOpacity());

    updateVisibilityState();
}

void HorseObject::postCalc() {}

// NON_MATCHING: register allocation only; the validity check of the material key and the return
// value are kept in different registers.
bool HorseObject::handleActorMessage(const ksys::Message* message) {
    if (message->getType().value == cManeVisibilityMessage) {
        const bool visible = message->getUserData() == nullptr;
        setMaterialVisible("Mt_Hair", visible);
        setMaterialVisible("Mt_Hair_Ribbon_", visible);
        setMaterialVisible("Mt_PlantFlowerAlpine_A", visible);
        return true;
    }

    return false;
}

void HorseObject::setMaterialVisible(const char* name, bool visible) {
    auto* model = getModel();
    const gsys::MaterialAccessKey key = model->searchMaterial(name);
    if (key.isValid())
        model->getUnits()[key.model_unit_index]->mModelUnit->setMaterialVisible(key.material_index,
                                                                                visible);
}

void HorseObject::updateVisibilityState() {
    if ((mFlags & 0x6) == 0x6) {
        mFlags &= 0xf9;
    } else if (!(mFlags & 0x2)) {
        if (!(mFlags & 0x4))
            return;
        mActorFlags2.set(ActorFlag2::Invisible);
        mFlags &= 0xfb;
    } else {
        mActorFlags2.reset(ActorFlag2::Invisible);
        mFlags &= 0xfd;
    }
}

}  // namespace uking::act
