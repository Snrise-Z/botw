#include "KingSystem/XLink/xlinkActorEffects.h"

#include <xlink2/xlink2UserInstanceELink.h>
#include <xlink2/xlink2UserInstanceSLink.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/XLink.h"
#include "KingSystem/XLink/xlinkInfoData.h"
#include "KingSystem/XLink/xlinkPropertyTable.h"

namespace ksys::xlink {

// NON_MATCHING: the logic is identical; only code generation differs. The compiler keeps the
// selected table index in a register and computes the flag-clearing mask where it is used, while
// the original stores the index on the stack and computes the mask earlier; only the stack frame
// layout, register allocation and value spilling differ.
void ActorEffects::init_(const al::ByamlIter& iter, PropertyTable** property_table) {
    auto* xlink = XLink::sInstance;
    mFlags |= u32(Flag::GeneralPropertyTable);

    s32 table_index;
    if (mCategory == 2) {
        table_index = 0;
    } else if (mCategory == 1) {
        table_index = 1;
    } else if (mActor != nullptr && mActor->getProfile() == "EnvSeEmitPoint") {
        table_index = 24;
    } else {
        const sead::SafeString table_name =
            InfoData::instance()->getXLinkSettingPropertyTableName(iter);
        mFlags |= u32(Flag::HasActorPropertyTable);

        if (table_name.compare("Player") == 0)
            table_index = 4;
        else if (table_name.compare("Guardian") == 0)
            table_index = 11;
        else if (table_name.compare("Golem") == 0)
            table_index = 12;
        else if (table_name.compare("GolemLittle") == 0)
            table_index = 13;
        else if (table_name.compare("SiteBoss") == 0)
            table_index = 14;
        else if (table_name.compare("Horse") == 0)
            table_index = 10;
        else if (table_name.compare("Biped") == 0)
            table_index = 3;
        else if (table_name.compare("BipedEnemy") == 0)
            table_index = 5;
        else if (table_name.compare("BipedEventCtrl") == 0)
            table_index = 7;
        else if (table_name.compare("Npc") == 0)
            table_index = 8;
        else if (table_name.compare("Quadruped") == 0)
            table_index = 9;
        else if (table_name.compare("Weapon") == 0)
            table_index = 16;
        else if (table_name.compare("Rod") == 0)
            table_index = 17;
        else if (table_name.compare("ChemicalWeapon") == 0)
            table_index = 18;
        else if (table_name.compare("Updraft") == 0)
            table_index = 21;
        else if (table_name.compare("FirePillar") == 0)
            table_index = 22;
        else if (table_name.compare("Camera") == 0)
            table_index = 19;
        else if (table_name.compare("EventCtrl") == 0)
            table_index = 20;
        else if (table_name.compare("AssassinSenior") == 0)
            table_index = 6;
        else if (table_name.compare("ChildDevice") == 0)
            table_index = 15;
        else if (table_name.compare("Reaction") == 0)
            table_index = 26;
        else if (table_name.compare("Environment") == 0)
            table_index = 27;
        else if (table_name.compare("ConstrainedActor") == 0)
            table_index = 23;
        else if (table_name.compare("RemainsEnv") == 0)
            table_index = 28;
        else if (table_name.compare("EnvSeEmitPoint") == 0)
            table_index = 24;
        else if (table_name.compare("Motorcycle") == 0)
            table_index = 25;
        else
            table_index = 2;
    }

    *property_table = xlink->mPropertyTables[table_index];

    if (table_index == 8)
        mFlags |= u32(Flag::Npc);
    else if (table_index == 23)
        mFlags |= u32(Flag::ConstrainedActor);
    else if (table_index == 24)
        mFlags &= ~(u32(Flag::GeneralPropertyTable) | u32(Flag::HasActorPropertyTable));
    else if (table_index == 26 || table_index == 27 || table_index == 28)
        mFlags &= ~u32(Flag::HasActorPropertyTable);
}

void ActorEffects::setSLinkAssetInfoReader(aal::IAssetInfoReadable* reader) {
    if (mSLinkUserInstance != nullptr)
        mSLinkUserInstance->setAssetInfoReader(reader);
}

void ActorEffects::resetELinkEvents() {
    if (mELinkUserInstance != nullptr)
        mELinkUserInstance->killAll();
}

}  // namespace ksys::xlink
