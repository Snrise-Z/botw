#include "KingSystem/XLink/xlinkActorEffects.h"

#include <xlink2/xlink2UserInstanceELink.h>
#include <xlink2/xlink2UserInstanceSLink.h>

#include <gsys/gsysModel.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Sound/sndActorVoice.h"
#include "KingSystem/Sound/sndInfoData.h"
#include "KingSystem/Sound/sndResourceList.h"
#include "KingSystem/Sound/sndResourceManager.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/XLink/XLink.h"
#include "KingSystem/XLink/xlinkActorXLinkInstanceBuilder.h"
#include "KingSystem/XLink/xlinkActorXLinkUser.h"
#include "KingSystem/XLink/xlinkInfoData.h"
#include "KingSystem/XLink/xlinkPropertyTable.h"
#include "KingSystem/ksys.h"

namespace ksys::xlink {

// The action slot names that are reported to the XLink tool. The names are grouped by slot kind;
// the AS group starts at index 1 because slot 0 always uses the "AS[0]" name.
static const char* const sActionSlotNamesAS[] = {
    "AS[0]", "AS[1]", "AS[2]", "AS[3]", "AS[4]", "AS[5]", "AS[6]", "AS[7]", "AS[8]", "AS[9]",
};
static const char* const sActionSlotNamesSkl[] = {
    "Skl[0]", "Skl[1]", "Skl[2]", "Skl[3]", "Skl[4]",
    "Skl[5]", "Skl[6]", "Skl[7]", "Skl[8]", "Skl[9]",
};
static const char* const sActionSlotNamesMat[] = {
    "Mat[0]",
    "Mat[1]",
};

// NON_MATCHING: the logic is identical; only code generation differs. The stack frame size,
// register allocation and the order in which the zero-initialised members are written differ, and
// the indoor-occlusion condition is reassociated; the calls, conditions and stored values are the
// same.
ActorEffects::ActorEffects(const ActorXLinkInstanceBuilder& builder) {
    if (builder.mActor != nullptr) {
        const sead::SafeString& profile = builder.mActor->getProfile();

        if (profile == "SoundSystemActor")
            mFlags |= u32(Flag::SoundSystemActor);

        const char* slink_user = act::InfoData::instance()->getSLinkUser(profile.cstr());
        const al::ByamlIter info = snd::InfoData::instance()->getInfo(slink_user);
        const bool in_door_occlusion = snd::InfoData::instance()->getMiscInDoorOcclusion(info);

        bool use_indoor_flags;
        if (snd::getEnvTypeForXlink() == 1)
            use_indoor_flags = in_door_occlusion && profile.findIndex("Enemy_GanonGrudge") == -1;
        else
            use_indoor_flags = in_door_occlusion;

        if (use_indoor_flags) {
            if (profile.findIndex("MapConst") != -1 || profile == "Guardian" ||
                profile == "GiantEnemy" || profile == "Dragon" || profile == "Sandworm")
                mFlags |= u32(Flag::LargeActor);
        } else {
            mFlags &= ~u32(Flag::IndoorOcclusion);
        }

        if (act::hasTag(builder.mActor, 0xf42c303))
            mFlags |= u32(Flag::SpecialTag);
    }

    mModel = builder.mModel;
    mActor = builder.mActor;
    mCategory = builder.mType;
}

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

// NON_MATCHING: the logic is identical; only code generation differs. The original recomputes the
// sleep mask after the initial check instead of keeping it in a register, and turns the final
// setIsActive call into a sibling call; the instruction scheduling and function size differ.
void ActorEffects::toggle(s32 reason) {
    // Re-read the bit index for every mask update, like the original: the mask is recomputed
    // instead of being kept in a register.
    const volatile s32 bit = reason;
    if (mSleepMask.isOffBit(bit))
        return;

    const u8 old_mask = mSleepMask;
    mSleepMask.resetBit(bit);
    if (old_mask == 0 || !mSleepMask.isZero())
        return;

    if (mELinkUserInstance != nullptr)
        mELinkUserInstance->setIsActive(true);
    if (mSLinkUserInstance != nullptr)
        mSLinkUserInstance->setIsActive(true);
}

void ActorEffects::initAfterActorConstruct(sead::Heap* heap) {
    if (mELinkUserInstance != nullptr)
        eft::System::instance()->mVfxResourceMgr.setupUserInstanceResource(heap,
                                                                           mELinkUserInstance);

    if (mSLinkUserInstance == nullptr)
        return;

    // Event actors (category 3) do not have their own SLink resource list.
    if (mCategory != 3) {
        // Default-initialise the list (not value-initialise it): its constructor already
        // initialises every member, and the original only stores the initial values once.
        mSLinkAssetInfoReader = new (heap) snd::ResourceList;
        snd::SoundMgr::instance()->getResourceManager()->loadBars(
            sead::SafeString(mSLinkUserInstance->getUserName()), mSLinkAssetInfoReader, heap,
            false);
        mSLinkUserInstance->setAssetInfoReader(mSLinkAssetInfoReader);

        // Only actors with a UMii model (NPCs) have a voice.
        if (mActor != nullptr) {
            mii::UMii* umii = mActor->mUMii;
            if (umii != nullptr) {
                auto* voice = new (heap) snd::ActorVoice();
                mVoice = voice;
                voice->init(heap, umii);
            }
        }
    }

    mSLinkUserInstance->setupResource(heap);
}

void ActorEffects::setSLinkAssetInfoReader(aal::IAssetInfoReadable* reader) {
    if (mSLinkUserInstance != nullptr)
        mSLinkUserInstance->setAssetInfoReader(reader);
}

void ActorEffects::prepareDelete() {
    mFlags |= u32(Flag::PreparingDelete);

    // Cut the XLink user's back-reference to the effects, as the effects are about to be
    // destroyed.
    mXLinkUser->mEffects = nullptr;

    if (mELinkUserInstance != nullptr) {
        mELinkUserInstance->fadeIfLoopEffect();
        // Bit 3 tells xlink2 that the effects are being faded out: no new events are emitted
        // while it is set.
        mELinkUserInstance->getBitFlag().setBit(3);
    }

    if (mSLinkUserInstance != nullptr) {
        mSLinkUserInstance->fadeIfLoopSound();
        stopSLinkSounds();
        mSLinkUserInstance->getBitFlag().setBit(3);
    } else {
        mFlags |= u32(Flag::NoSLinkUser);
    }
}

void ActorEffects::sleepELink() {
    if (mELinkUserInstance == nullptr)
        return;

    if (mELinkUserInstance->getBitFlag().isOnBit(1))
        return;

    mELinkUserInstance->postCalc();
    mELinkUserInstance->sleep();
}

void ActorEffects::resetELinkEvents() {
    if (mELinkUserInstance != nullptr)
        mELinkUserInstance->killAll();
}

void ActorEffects::sleep(s32 reason) {
    // Re-read the bit index for every mask update, like the original: the mask is recomputed
    // instead of being kept in a register.
    const volatile s32 bit = reason;
    if (mSleepMask.isOnBit(bit))
        return;

    if (mSleepMask.isZero()) {
        if (ksys::getSceneStatus() == 4) {
            mSleepMask.setBit(bit);
            sleep_();
        } else {
            XLink::sInstance->registerEffects(this);
        }
    }

    mSleepMask.setBit(bit);
}

void ActorEffects::sleep_() {
    if (mSleepMask.isZero())
        return;

    if (mELinkUserInstance != nullptr && !mELinkUserInstance->getBitFlag().isOnBit(1)) {
        mELinkUserInstance->postCalc();
        mELinkUserInstance->sleep();
    }

    if (mSLinkUserInstance == nullptr || mSLinkUserInstance->getBitFlag().isOnBit(1))
        return;

    // The voice sounds that are paused or virtualized are stopped before the SLink user instance
    // is put to sleep.
    stopSLinkSounds();
    mSLinkUserInstance->postCalc();
    mSLinkUserInstance->sleep();

    // Do not keep loading the voice's bars file while the effects are asleep.
    if (mVoice != nullptr && mVoice->getHandle().requestedLoad())
        mVoice->cancelLoad();
}

void ActorEffects::setMask(s32 reason) {
    // Re-read the bit index for every mask update, like the original: the mask is recomputed
    // instead of being kept in a register.
    const volatile s32 bit = reason;
    if (mSleepMask.isOnBit(bit))
        return;

    if (mSleepMask.isZero()) {
        mSleepMask.setDirect(static_cast<u8>(1 << bit));
        sleep_();
    }

    mSleepMask.setBit(bit);
}

bool ActorEffects::areUserInstancesIdle() {
    if (mELinkUserInstance && !mELinkUserInstance->getEventList()->isEmpty())
        return false;
    if (mSLinkUserInstance && !mSLinkUserInstance->getEventList()->isEmpty())
        return false;
    return true;
}

void ActorEffects::setPropertyValue(u32 property, f32 value, bool force) {
    if (mELinkUserInstance && (force || mELinkUserInstance->isPropertyAssigned(property)))
        mELinkUserInstance->setPropertyValue(property, value);

    if (mSLinkUserInstance && (force || mSLinkUserInstance->isPropertyAssigned(property)))
        mSLinkUserInstance->setPropertyValue(property, value);
}

/// Checks whether the action slot @a slot of the user instance @a instance has an action trigger
/// controller, i.e. whether the action slot exists in the XLink resource.
static bool hasActionTriggerCtrl(xlink2::UserInstance* instance, s32 slot) {
    auto* param = instance->getTriggerCtrlMgr().getParam();
    return param != nullptr && param->actionTriggerCtrlBuffer.isBufferReady() &&
           param->actionTriggerCtrlBuffer[slot] != nullptr;
}

void ActorEffects::prepareAIChangeMaybe(const char* name, const char* context) {
    // The action slots after the AS, Skl and Mat slots are the plain action slot ("Act") and the
    // AI action slot ("AI/Act"), in that order.
    const s32 act_slot = mNumActionSlotNames[0] + mNumActionSlotNames[1] + mNumActionSlotNames[2];
    const s32 ai_act_slot = act_slot + 1;

    // The AI action slot is named after the AI node and the action: "<context>/<name>".
    sead::FormatFixedSafeString<128> ai_action_name("%s/%s", context, name);

    mActionFrame = 0;
    mFrameOrigin = XLink::sInstance->mFrameTime;

    if (mELinkUserInstance != nullptr) {
        if (hasActionTriggerCtrl(mELinkUserInstance, act_slot))
            mELinkUserInstance->changeAction(name, 0, act_slot);

        if (hasActionTriggerCtrl(mELinkUserInstance, ai_act_slot))
            mELinkUserInstance->changeAction(ai_action_name.cstr(), static_cast<s32>(mActionFrame),
                                             ai_act_slot);
    }

    if (mSLinkUserInstance != nullptr) {
        if (hasActionTriggerCtrl(mSLinkUserInstance, act_slot))
            mSLinkUserInstance->changeAction(name, static_cast<s32>(mActionFrame), act_slot);

        if (hasActionTriggerCtrl(mSLinkUserInstance, ai_act_slot))
            mSLinkUserInstance->changeAction(ai_action_name.cstr(), static_cast<s32>(mActionFrame),
                                             ai_act_slot);
    }
}

// NON_MATCHING: the logic is identical; only code generation differs. The register allocation of
// the action slot name loops and the form of the loop induction variable differ; the table
// entries written and the calls are the same.
void ActorEffects::initCreateArg(const ActorXLinkInstanceBuilder& builder,
                                 xlink2::UserInstance::CreateArg* arg, sead::Heap* heap) {
    arg->rootMtx.setRawMtx(builder.mMtx, 0);
    arg->rootPos = builder.mRootPos;
    arg->scale = builder.mScale;

    if (builder.mModel != nullptr)
        arg->rootMtx.setRawMtx(&builder.mModel->getMatrix(), 0);

    if (mActionSlotNames == nullptr) {
        const s32 num_names =
            mNumActionSlotNames[0] + mNumActionSlotNames[1] + mNumActionSlotNames[2] + 2;
        mActionSlotNames = new (heap) const char*[num_names];

        s32 idx = mNumActionSlotNames[0];
        if (idx >= 1) {
            mActionSlotNames[0] = "AS[0]";
            for (s32 i = 1; i < mNumActionSlotNames[0]; ++i)
                mActionSlotNames[i] = sActionSlotNamesAS[i];
        }

        for (s32 i = 0; i < mNumActionSlotNames[1]; ++i)
            mActionSlotNames[idx + i] = sActionSlotNamesSkl[i];
        idx += mNumActionSlotNames[1];

        for (s32 i = 0; i < mNumActionSlotNames[2]; ++i)
            mActionSlotNames[idx + i] = sActionSlotNamesMat[i];
        idx += mNumActionSlotNames[2];

        mActionSlotNames[idx] = "Act";
        mActionSlotNames[idx + 1] = "AI/Act";
    }

    arg->numActionSlot =
        mNumActionSlotNames[0] + mNumActionSlotNames[1] + mNumActionSlotNames[2] + 2;
    arg->actionSlotNames = mActionSlotNames;
    arg->numLocalProperty =
        mPropertyTable != nullptr ? mPropertyTable->getNumPropertyDefinitions() : 0;
}

}  // namespace ksys::xlink
