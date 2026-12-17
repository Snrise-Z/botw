#include "KingSystem/Quest/qstStep.h"
#include <basis/seadNew.h>
#include <codec/seadHashCRC32.h>
#include <memory>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Quest/qstActorData.h"
#include "KingSystem/Quest/qstIndicator.h"

namespace ksys::qst {

Step::ActLink::ActLink(const InitArg& arg, sead::Heap* heap)
    : link(), display_distance_mode(arg.display_distance_mode), disable_clipping(), is_aoc(),
      name(arg.name), name_hash(), conditional_timelines(), heap(heap), default_timeline(),
      unique_name(arg.unique_name) {
    name_hash = sead::HashCRC32::calcStringHash(name);

    if (arg.proc)
        link.acquire(arg.proc, false);

    if (arg.default_timeline)
        default_timeline = new (this->heap) al::ByamlIter(*arg.default_timeline);

    conditional_timelines = arg.conditional_timelines ?
                                new (this->heap) al::ByamlIter(*arg.conditional_timelines) :
                                new (this->heap) al::ByamlIter();

    disable_clipping = arg.disable_clipping;
    is_aoc = arg.is_aoc;
}

Step::ActLink::~ActLink() {
    unlink();

    if (conditional_timelines) {
        delete conditional_timelines;
        conditional_timelines = nullptr;
    }

    if (default_timeline) {
        delete default_timeline;
        default_timeline = nullptr;
    }
}

// NON_MATCHING: regalloc
Step::Step(const u8** iter_data, sead::Heap* heap) : heap(heap) {
    if (*iter_data != nullptr) {
        iter = new (heap, std::nothrow_t()) al::ByamlIter(*iter_data);
    }
}

Step::~Step() {
    if (actor_data) {
        delete actor_data;
        actor_data = nullptr;
    }
    if (indicator_info) {
        delete indicator_info;
        indicator_info = nullptr;
    }
    if (iter) {
        delete iter;
        iter = nullptr;
    }
    links.freeBuffer();
}

bool Step::isActorLinked(act::Actor* actor) const {
    for (int i = 0; i < links.size(); ++i) {
        if (!links[i]->link.hasProc())
            continue;
        if (links[i]->link.hasProcById(actor))
            return true;
    }
    return false;
}

// NON_MATCHING: same logic; the compiler shares the duplicated SafeString name comparison
// blocks and places the temporaries in different stack slots, so the function is laid out
// slightly differently.
bool Step::tryLinkActor(act::Actor* actor, const sead::SafeString& name) const {
    if (actor == nullptr)
        return false;
    if (!state)
        return true;

    for (int i = 0; i < links.size(); ++i) {
        sead::SafeString actName(actor->getName());
        sead::SafeString uniqName(actor->getUniqueName());
        if (actName != links[i]->name)
            continue;

        if (uniqName != links[i]->unique_name)
            continue;

        if (links[i]->linkActor(actor, name)) {
            return true;
        }
    }
    return false;
}

bool Step::acquireIndicatorActor(act::Actor* actor) const {
    if (indicator_info == nullptr)
        return false;
    return indicator_info->acquireActor(actor);
}

// NON_MATCHING: the SafeString temporaries used for the bool/s32 string comparisons are
// optimized away and the remaining locals get different stack slots; the logic is identical.
bool Step::init(al::ByamlIter* step_iter, al::ByamlIter* dep_flags_iter,
                [[maybe_unused]] const sead::SafeString& quest_name) {
    auto* gdm = gdt::Manager::instance();

    if (!step_iter->isValid())
        return false;
    if (!dep_flags_iter->isValid())
        return false;

    sead::FixedSafeString<32> key;
    has_step_start_event = false;

    key = "Name";
    if (!step_iter->tryGetStringByKey(&name, key.cstr()))
        return false;

    key = "UpdateStep";
    if (!step_iter->tryGetBoolByKey(&update_step, key.cstr()))
        return false;

    key = "AttentionOff";
    if (!step_iter->tryGetBoolByKey(&attention_off, key.cstr()))
        return false;

    key = "NextFlag";
    if (!step_iter->tryGetStringByKey(&next_flag_name, key.cstr()))
        return false;

    next_flag = gdm->getBoolHandle(next_flag_name);

    al::ByamlIter dep_iter;
    for (int i = 0; i < dep_flags_iter->getSize(); ++i) {
        if (!dep_flags_iter->tryGetIterByIndex(&dep_iter, i))
            continue;
        if (!dep_iter.isValid())
            break;

        const char* dep_next_flag;
        if (!dep_iter.tryGetStringByKey(&dep_next_flag, "NextFlag"))
            continue;
        if (sead::SafeString(dep_next_flag) != sead::SafeString(next_flag_name))
            continue;

        const char* dep_flag_value;
        if (!dep_iter.tryGetStringByKey(&dep_flag_value, "DependencyFlag"))
            continue;

        const char* dep_flag_type_value;
        if (!dep_iter.tryGetStringByKey(&dep_flag_type_value, "DependencyFlagType"))
            continue;

        if (sead::SafeString(dep_flag_type_value) == "bool") {
            dep_flag = gdm->getBoolHandle(dep_flag_value);
            dep_flag_name = dep_flag_value;
            dep_flag_type = 0;
        } else if (sead::SafeString(dep_flag_type_value) == "s32") {
            dep_flag = gdm->getS32Handle(dep_flag_value);
            dep_flag_name = dep_flag_value;
            dep_flag_type = 2;
        }
    }

    key = "MessageName";
    step_iter->tryGetStringByKey(&message_name, key.cstr());

    al::ByamlIter actors_iter;
    al::ByamlIter actor_iter;
    al::ByamlIter timeline_iter;
    al::ByamlIter conditional_iter;

    if (step_iter->tryGetIterByKey(&actors_iter, "Actors")) {
        for (int i = 0; i < actors_iter.getSize(); ++i) {
            if (!actors_iter.tryGetIterByIndex(&actor_iter, i))
                continue;

            if (actor_iter.tryGetIterByKey(&timeline_iter, "DefaultTimeline")) {
                if (hasStepStartEvent(&timeline_iter)) {
                    has_step_start_event = true;
                    return true;
                }
            }

            if (actor_iter.tryGetIterByKey(&conditional_iter, "ConditionalTimelines")) {
                for (int j = 0; j < conditional_iter.getSize(); ++j) {
                    if (!conditional_iter.tryGetIterByIndex(&timeline_iter, i)) {
                        if (hasStepStartEvent(&timeline_iter)) {
                            has_step_start_event = true;
                            return true;
                        }
                    }
                }
            }
        }
    }

    return true;
}

bool Step::initActorData([[maybe_unused]] Quest* quest, sead::BufferedSafeString* out_message) {
    if (actor_data != nullptr) {
        // The photo object has already been created.
        out_message->format("写真対象は既に作成されています。");
        return false;
    }

    actor_data = new (heap, std::nothrow_t()) ActorData(heap);
    if (actor_data == nullptr) {
        // Due to insufficient memory, photo data could not be created.
        out_message->format("メモリ不足のため、写真情報を作成できませんでした。");
        return false;
    }
    return actor_data->init(iter, out_message);
}

// NON_MATCHING: the original sets up the unused quest name as a third argument to
// Indicator::init, keeping the quest pointer live in a register across the call. Indicator::init
// ignores that argument, so only the argument setup, the saved register and the frame size
// differ.
bool Step::initIndicator([[maybe_unused]] Quest* quest, sead::BufferedSafeString* out_message) {
    if (indicator_info != nullptr) {
        // The indicator information has already been created.
        out_message->format("光点情報は既に作成されています。");
        return false;
    }

    indicator_info = new (heap, std::nothrow_t()) Indicator(this, heap);
    if (indicator_info == nullptr) {
        // Due to insufficient memory, indicator information could not be created.
        out_message->format("メモリ不足のため、光点情報を作成できませんでした。");
        return false;
    }
    return indicator_info->init(iter, out_message);
}

// NON_MATCHING: same logic; the string comparison loop keeps its temporaries in different
// registers, which slightly changes the function layout.
bool Step::hasStepStartEvent(al::ByamlIter* iter) {
    al::ByamlIter evt_iter;
    al::ByamlIter trg_iter;
    const char* value;

    if (!iter->tryGetIterByKey(&evt_iter, "TriggerEvents"))
        return false;

    for (int i = 0; i < evt_iter.getSize(); ++i) {
        if (evt_iter.tryGetIterByIndex(&trg_iter, i) && trg_iter.isValid() &&
            trg_iter.tryGetStringByKey(&value, "Trigger")) {
            if (sead::SafeString("StepStart") == value)
                return true;
        }
    }
    return false;
}

}  // namespace ksys::qst
