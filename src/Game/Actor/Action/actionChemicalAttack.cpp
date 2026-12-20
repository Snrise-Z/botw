#include "Game/Actor/Action/actionChemicalAttack.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Terrain/teraSystem.h"
#include "KingSystem/Terrain/terrain.h"

namespace uking::action {

ChemicalAttack::ChemicalAttack(const InitArg& arg) : EmitAttackBase(arg) {}

ChemicalAttack::~ChemicalAttack() = default;

bool ChemicalAttack::init_(sead::Heap* heap) {
    return EmitAttackBase::init_(heap);
}

void ChemicalAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    EmitAttackBase::enter_(params);

    if (auto* chemical = mActor->getChemicalStuff())
        chemical->setElementEnabled(true);
}

void ChemicalAttack::leave_() {
    EmitAttackBase::leave_();

    if (auto* chemical = mActor->getChemicalStuff())
        chemical->setElementEnabled(false);
}

void ChemicalAttack::loadParams_() {
    EmitAttackBase::loadParams_();
    getStaticParam(&mIsUseMyRange_s, "IsUseMyRange");
    getStaticParam(&mAttackType_s, "AttackType");
}

void ChemicalAttack::calc_() {
    EmitAttackBase::calc_();

    auto* terrain = ksys::tera::Terrain::instance();
    if (!terrain || !(terrain->mFlags & 2))
        return;

    terrain->getGrass()->requestReaction(mActor->getMtx().getTranslation(), mScaleBase, 0.0f);
}

f32 ChemicalAttack::getRange() {
    if (*mIsUseMyRange_s)
        return mActor->getParam()->getRes().mGParamList->getAttack()->mRange.ref();

    return *mRange_m;
}

u32 ChemicalAttack::getAttackType() {
    switch (*mAttackType_s) {
    case 0:
        return 0x800;
    case 1:
        return 0x2000;
    default:
        return 0x800;
    }
}

u32 ChemicalAttack::getAttackAttr() {
    u32 attr = 0;

    if (auto* chemical = mActor->getChemicalStuff()) {
        const u32 material_attribute = chemical->mMaterial->attribute.ref();

        // A burning element, an element whose material has attribute bit 15 set and an element
        // that still has energy each get their own attack attribute bit.
        if (chemical->mElementState == ksys::act::ElementState::Burning)
            attr = 0x200;
        else if (material_attribute & 0x8000)
            attr = 0x400;
        else if ((material_attribute & 0x108) == 0x108 &&
                 !(chemical->mElementFlags & ksys::act::ElementFlag_EnergyDisabled))
            attr = 0x800;
        else if (chemical->mEnergyDensity > 0.0f)
            attr = 0x800;
    }

    return EmitAttackBase::getAttackAttr() | attr;
}

}  // namespace uking::action
