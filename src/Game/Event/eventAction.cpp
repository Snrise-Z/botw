#include "Game/Event/eventAction.h"

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/actSharpWeaponAddParam.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actAiParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Event/evtActionContext.h"
#include "KingSystem/Event/evtActor.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Event/evtEvent.h"
#include "evfl/Param.h"
#include "evfl/ResActor.h"

namespace uking::event {

// NON_MATCHING: semantically identical. The outlined function is larger than the original
// because clang does not devirtualise the sead::SafeStringBase::assureTerminationImpl_ calls
// emitted for the event action name comparisons; the original devirtualises them, which also
// results in a smaller stack frame. All control flow and logic is reproduced.
void Action::setupParams(ksys::evt::ActionContext& context, const evfl::ParamAccessor& params) {
    auto* parent = getParent();
    auto* proc = parent->getProcLink().getProc(nullptr);
    sead::DynamicCast<ksys::act::Actor>(proc);

    auto* event = parent->getManager()->getEvent();
    auto* actor = event->getBaseProcLink()->acquireActor();

    context.resetParams();

    auto& pack = context.mInlineParams;

    for (s32 i = 0; i < params.GetParamCount(); ++i) {
        sead::SafeString name(params.GetParamName(i).data());
        switch (params.GetParamType(i)) {
        case ore::ResMetaData::DataType::kInt:
            pack.addInt(params.GetInt(i), name, -1);
            break;
        case ore::ResMetaData::DataType::kBool:
            pack.addBool(params.GetBool(i), name, -1);
            if (name == "IsWaitFinish" && params.GetBool(i))
                context.mFlags |= 1;
            break;
        case ore::ResMetaData::DataType::kFloat:
            pack.addFloat(params.GetFloat(i), name, -1);
            break;
        case ore::ResMetaData::DataType::kString: {
            if (sead::SafeString(getResAction()->name.Get()->data()) == "Demo_AdvanceQuest" &&
                name == "QuestName") {
                const char* value = params.GetString(i).data();
                if (*value == '\0') {
                    pack.addPointer(const_cast<char*>(event->getEventName().cstr()), name,
                                    ksys::AIDefParamType::String, -1);
                    break;
                }
            }

            if (parent->getActorName().findIndex("Fader") != -1 && name == "DispMode") {
                if (sead::SafeString(params.GetString(i).data()) == "Auto") {
                    pack.addPointer(
                        const_cast<char*>(
                            event->hasFlag(ksys::evt::Event::Flag::_200000) ? "Logo" : "NoLogo"),
                        name, ksys::AIDefParamType::String, -1);
                    break;
                }
            }

            pack.addPointer(const_cast<char*>(params.GetString(i).data()), name,
                            ksys::AIDefParamType::String, -1);
            if (name == "MessageId")
                parent->setMessageId(params.GetString(i).data());
            else if (name == "ASKeyName")
                parent->setASKeyName(params.GetString(i).data());
            break;
        }
        case ore::ResMetaData::DataType::kFloatArray: {
            const auto get_component = [&](s32 component) {
                const auto range = params.GetFloatArray(i);
                return range.size() > component ? range.begin()[component] : range.begin()[0];
            };
            sead::Vector3f value{get_component(0), get_component(1), get_component(2)};
            pack.addVec3(value, name, -1);
            break;
        }
        case ore::ResMetaData::DataType::kActorIdentifier: {
            ore::StringView actor_name;
            ore::StringView actor_sub_name;
            params.FindActorIdentifier(&actor_name, &actor_sub_name, params.GetParamName(i));
            auto* target = parent->getManager()->getActorByName(
                sead::SafeString(actor_name.data()), sead::SafeString(actor_sub_name.data()));
            if (target)
                pack.addActor(target->getProcLink(), name, -1);
            break;
        }
        default:
            break;
        }
    }

    sead::SafeString action_name(getResAction()->name.Get()->data());
    if (action_name == "Demo_CameraAnim" || action_name == "Demo_EventPlayUiOPText" ||
        action_name == "Demo_FocusDistSetting" || action_name == "Demo_PlayAnimSetFrame" ||
        action_name == "Demo_PlayASForTimeline" ||
        action_name == "Demo_PlayASForTimelineWithSword" || action_name == "Demo_PlayASSetFrame" ||
        action_name == "Demo_PlayASSetFrameNotDriven" || action_name == "Demo_PlayUiActorName" ||
        action_name == "Demo_PlayUiBossHp" || action_name == "Demo_PlayUiBossHpDamage" ||
        action_name == "Demo_PlayUiScreen" || action_name == "Demo_PlayUiStaffRoll" ||
        action_name == "Demo_PlayUiStaffRollImage" || action_name == "Demo_PlayUiOneTimeAnim") {
        pack.addInt(context.mClipIndex, "ClipIndex", -1);
    } else if (action_name == "Demo_VariableFadeIn" || action_name == "Demo_VariableFadeOut" ||
               action_name == "Demo_SetBloodyMoonEnv") {
        pack.addFloat(context.mDuration, "Duration", -1);
        pack.addInt(context.mClipIndex, "ClipIndex", -1);
    } else if (action_name == "Demo_SetItemDataToPouch" ||
               action_name == "Demo_CheckAndCreateEquip") {
        act::WeaponModifierInfo* modifier = nullptr;
        if (actor && ksys::act::hasTag(actor, 0x9DC91BB3)) {
            auto* root_ai = actor->getRootAi();
            if (root_ai) {
                void* value = nullptr;
                if (root_ai->getAITreeVariable(&value, "SharpWeaponAddParam")) {
                    auto* base = static_cast<uking::AITreeVariableBase*>(value);
                    auto* param = sead::DynamicCast<SharpWeaponAddParam>(base);
                    if (param)
                        modifier = &param->mModifierInfo;
                }
            }
        }
        act::WeaponModifierInfo::addModifierParams(modifier, pack);
    } else if (action_name == "Demo_ChangeScene" || action_name == "Demo_FromCDungeonToMainField" ||
               action_name == "Demo_ToCDungeon") {
        context.mFlags |= 1;
    }
}

}  // namespace uking::event
