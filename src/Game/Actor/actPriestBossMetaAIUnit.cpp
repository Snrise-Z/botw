#include "Game/Actor/actPriestBossMetaAIUnit.h"

#include <basis/seadNew.h>
#include "Game/Actor/AI/aiPriestBoss.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"

namespace uking::act {

const char* sActorNames[] = {
    "Priest_Boss_Normal",
    "Priest_Boss_ShadowClone",
    "Priest_Boss_ShadowClone_Real",
    "Priest_Boss_Giant",
    "Priest_Boss_IronBall",
    "Priest_Boss_AfterImage",
    "Priest_Boss_ShadowClone_Bullet",
    "Priest_Boss_FireArrow",
    "Priest_Boss_IceArrow",
    "Priest_Boss_ElectricArrow",
    "Grave",
};

ksys::MesTransceiverId sMainActorTransceiverId;

// NON_MATCHING: register allocation, inlining of the sead string helpers and an extra store of the
// base InstParamPack vtable while constructing the EntryActor array differ; the control flow, call
// sequence and logic are identical.
bool PriestBossMetaAIUnit::createPartsActors(sead::Heap* heap, const PartsActorCreateArg& arg) {
    mMainActorLink.acquire(arg.actor, false);
    sMainActorTransceiverId = *arg.actor->getMesTransceiverId();

    mEntries = new (heap, 8, std::nothrow) EntryActor[cNumEntries];
    mNumEntries = cNumEntries;

    for (s32 i = 0; i < cNumEntries; ++i) {
        EntryActor& entry = mEntries[i];
        sead::FormatFixedSafeString<256> name("Priest_Boss_");
        switch (i) {
        case 0:
            entry.type = 0;
            name.append("Normal");
            break;
        case 1:
            entry.type = 3;
            name.append("Giant");
            break;
        case 2:
            entry.type = 2;
            name.append("ShadowClone_Real");
            break;
        default:
            if (i - 2 <= 8) {
                entry.type = 1;
                name.appendWithFormat("ShadowClone_%d", i - 2);
            } else if (i - 11 <= 7) {
                entry.type = 4;
                name.appendWithFormat("IronBall_%d", i - 11);
            } else if (i - 19 <= 5) {
                entry.type = 5;
                entry.inst_params->add(i - 19, "Count");
                entry.inst_params->add(i - 19, "PatternID");
                name.appendWithFormat("AfterImage_%d", i - 19);
            } else {
                entry.type = 6;
                name.append("ShadowClone_Bullet_%d");
            }
            break;
        }

        if (entry.type <= 2) {
            entry.inst_params->add(*arg.equip_item1, "EquipItem1");
            entry.inst_params->add(*arg.equip_item2, "EquipItem2");
            entry.inst_params->add(mArrowName, "ArrowName");
        } else if (entry.type == 4) {
            entry.inst_params->add(*arg.actor_name, "ActorName");
        }

        entry.inst_params->addModelUser(name);
        entry.inst_params->addPosition(arg.pos);
    }

    for (s32 i = 0; i < mNumEntries; ++i) {
        EntryActor& entry = mEntries[i];
        auto* actor = ksys::act::ActorCreator::instance()->createActor(
            sActorNames[entry.type], ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            &entry.inst_params, true, false);
        if (!actor)
            return false;

        switch (entry.type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            if (auto* root_ai = actor->getRootAi()) {
                if (auto* priest_boss = findPriestBossAiInTree(this, root_ai))
                    priest_boss->setPriestBossMetaAIUnit(this);
            }
            break;
        default:
            break;
        }

        if (entry.type == 1)
            actor->clearFadeInCreate();

        if (entry.type == 3) {
            const auto* damage_param = actor->getParam()->getRes().mDamageParam;
            mGiantImpulseThresholdLv2 = damage_param->mImpulseThresholdLv2.ref();
            mGiantImpulseDamageLv2 = damage_param->mImpulseDamageLv2.ref();
            mGiantImpulseDamageLv3 = damage_param->mImpulseDamageLv3.ref();
            entry.base_proc_link.acquire(actor, false);
        }
    }

    _3e0 = 0;
    _3e8 = 0;
    _350 = 0;
    _358 = 0;
    return true;
}

}  // namespace uking::act
