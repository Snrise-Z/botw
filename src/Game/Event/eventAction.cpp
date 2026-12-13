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
#include "evfl/Action.h"
#include "evfl/Param.h"
#include "evfl/ResActor.h"

namespace uking::event {

Action::Action(const evfl::ResAction* action, ksys::evt::ActorBase* parent)
    : ActionBase(action, parent) {}

// NON_MATCHING: the redundant store of this class's vtable at the start of the destructor is
// optimised away by the compiler; the original binary still performs it.
Action::~Action() = default;

// NON_MATCHING: one extra instruction sets up the unused first argument of handleDemoActionName;
// the compiler of the original binary elided it.
void Action::invokeFlowchart(evfl::ActionDoneHandler& handler, const evfl::ActionArg& arg,
                             evfl::ActionDoneHandler& source) {
    ActionBase::invokeFlowchart(handler, arg, source);
    handleDemoActionName(nullptr, arg);
}

// NON_MATCHING: one extra instruction sets up the unused first argument of handleDemoActionName;
// the compiler of the original binary elided it.
void Action::onClipEnter(ksys::evt::ActionContext* context, const evfl::ActionArg& arg) {
    ActionBase::onClipEnter(context, arg);
    handleDemoActionName(nullptr, arg);
}

void Action::onClipLeave(ksys::evt::ActionContext* context, const evfl::ActionArg& arg) {
    ActionBase::onClipLeave(context, arg);
}

// NON_MATCHING: register allocation, instruction scheduling and a few equivalent addressing
// forms differ (the outlined function is 4228 bytes vs 4204 in the original); control flow,
// calls and logic are identical.
void Action::setupParams(ksys::evt::ActionContext& context, const evfl::ParamAccessor& params) {
    auto* parent = getParent();
    // The original performs (and discards) this cast; keep it for faithful codegen.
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
            pack.addInt(params.GetInt(i), name.cstr(), -1);
            break;
        case ore::ResMetaData::DataType::kBool:
            pack.addBool(params.GetBool(i), name.cstr(), -1);
            if (name == "IsWaitFinish" && params.GetBool(i))
                context.mFlags |= 1;
            break;
        case ore::ResMetaData::DataType::kFloat:
            pack.addFloat(params.GetFloat(i), name.cstr(), -1);
            break;
        case ore::ResMetaData::DataType::kString: {
            if (sead::SafeString(getResAction()->name.Get()->data()) == "Demo_AdvanceQuest" &&
                name == "QuestName") {
                const char* value = params.GetString(i).data();
                if (*value == '\0') {
                    pack.addPointer(const_cast<char*>(event->getEventName().cstr()), name.cstr(),
                                    ksys::AIDefParamType::String, -1);
                    break;
                }
            }

            if (parent->getActorName().findIndex("Fader") != -1 && name == "DispMode") {
                if (sead::SafeString(params.GetString(i).data()) == "Auto") {
                    pack.addPointer(
                        const_cast<char*>(
                            event->hasFlag(ksys::evt::Event::Flag::_200000) ? "Logo" : "NoLogo"),
                        name.cstr(), ksys::AIDefParamType::String, -1);
                    break;
                }
            }

            pack.addPointer(const_cast<char*>(params.GetString(i).data()), name.cstr(),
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
            pack.addVec3(value, name.cstr(), -1);
            break;
        }
        case ore::ResMetaData::DataType::kActorIdentifier: {
            ore::StringView actor_name;
            ore::StringView actor_sub_name;
            params.FindActorIdentifier(&actor_name, &actor_sub_name, params.GetParamName(i));
            auto* target = parent->getManager()->getActorByName(
                sead::SafeString(actor_name.data()), sead::SafeString(actor_sub_name.data()));
            if (target)
                pack.addActor(target->getProcLink(), name.cstr(), -1);
            break;
        }
        default:
            break;
        }
    }

    const char* action_name = getResAction()->name.Get()->data();
    if (sead::SafeString(action_name) == "Demo_CameraAnim" ||
        sead::SafeString(action_name) == "Demo_EventPlayUiOPText" ||
        sead::SafeString(action_name) == "Demo_FocusDistSetting" ||
        sead::SafeString(action_name) == "Demo_PlayAnimSetFrame" ||
        sead::SafeString(action_name) == "Demo_PlayASForTimeline" ||
        sead::SafeString(action_name) == "Demo_PlayASForTimelineWithSword" ||
        sead::SafeString(action_name) == "Demo_PlayASSetFrame" ||
        sead::SafeString(action_name) == "Demo_PlayASSetFrameNotDriven" ||
        sead::SafeString(action_name) == "Demo_PlayUiActorName" ||
        sead::SafeString(action_name) == "Demo_PlayUiBossHp" ||
        sead::SafeString(action_name) == "Demo_PlayUiBossHpDamage" ||
        sead::SafeString(action_name) == "Demo_PlayUiScreen" ||
        sead::SafeString(action_name) == "Demo_PlayUiStaffRoll" ||
        sead::SafeString(action_name) == "Demo_PlayUiStaffRollImage" ||
        sead::SafeString(action_name) == "Demo_PlayUiOneTimeAnim") {
        pack.addInt(context.mClipIndex, "ClipIndex", -1);
    } else if (sead::SafeString(action_name) == "Demo_VariableFadeIn" ||
               sead::SafeString(action_name) == "Demo_VariableFadeOut" ||
               sead::SafeString(action_name) == "Demo_SetBloodyMoonEnv") {
        pack.addFloat(context.mDuration, "Duration", -1);
        pack.addInt(context.mClipIndex, "ClipIndex", -1);
    } else if (sead::SafeString(action_name) == "Demo_SetItemDataToPouch" ||
               sead::SafeString(action_name) == "Demo_CheckAndCreateEquip") {
        act::WeaponModifierInfo* modifier = nullptr;
        if (actor && ksys::act::hasTag(actor, 0x9DC91BB3)) {
            auto* root_ai = actor->getRootAi();
            if (root_ai) {
                void* value = nullptr;
                if (root_ai->getAITreeVariable(&value, "SharpWeaponAddParam")) {
                    // getAITreeVariable(void**) hands back the address of the stored void* cell,
                    // so dereference it once to get the AI tree variable object.
                    auto* var = *static_cast<uking::AITreeVariableBase**>(value);
                    auto* param = sead::DynamicCast<SharpWeaponAddParam>(var);
                    modifier = param ? &param->mModifierInfo : nullptr;
                }
            }
        }
        act::WeaponModifierInfo::addModifierParams(modifier, pack);
    } else if (sead::SafeString(action_name) == "Demo_ChangeScene" ||
               sead::SafeString(action_name) == "Demo_FromCDungeonToMainField" ||
               sead::SafeString(action_name) == "Demo_ToCDungeon") {
        context.mFlags |= 1;
    }
}

}  // namespace uking::event
