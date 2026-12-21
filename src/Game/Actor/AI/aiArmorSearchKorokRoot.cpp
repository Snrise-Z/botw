#include "Game/Actor/AI/aiArmorSearchKorokRoot.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectGenGroup.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

namespace {

constexpr const char* cNotFoundChildName = "未発見";
constexpr const char* cFoundChildName = "発見";

/// Unit config names of the objects that are related to a Korok.
constexpr const char* cHiddenKorokName = "Npc_HiddenKorok";
constexpr const char* cKorokSearchAreaName = "Area";
constexpr const char* cKorokGoalName = "FldObj_KorokGoal_A_01";
constexpr const char* cKorokStartingBlockName = "FldObj_KorokStartingBlock_A_01";
constexpr const char* cKorokPlantName = "Obj_Plant_Korok_A_01";
constexpr const char* cYabusameMatoName = "YabusameMato";

}  // namespace

ArmorSearchKorokRoot::ArmorSearchKorokRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ArmorSearchKorokRoot::~ArmorSearchKorokRoot() = default;

bool ArmorSearchKorokRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ArmorSearchKorokRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mFound = false;
    mFoundKorokIsNear = false;
    mSearchTimer = 0.0f;
    mFoundPos = sead::Vector3f::zero;

    changeChild(cNotFoundChildName, nullptr);
}

void ArmorSearchKorokRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ArmorSearchKorokRoot::loadParams_() {
    getStaticParam(&mSearchKorokDis_s, "SearchKorokDis");
    getStaticParam(&mSearchRefreshFrame_s, "SearchRefreshFrame");
}

void ArmorSearchKorokRoot::calc_() {
    if (uking::ui::isPauseMenuScreenNotClosed())
        return;

    if (mSearchTimer >= *mSearchRefreshFrame_s) {
        mFound = false;
        mSearchTimer = 0.0f;
        // The search is suspended while an event is running.
        if (!ksys::evt::Manager::instance()->hasActiveEvent())
            searchNearbyKorokObjects();
    } else {
        mSearchTimer += 30.0f * ksys::VFR::instance()->getDeltaTime();
    }

    if (isCurrentChild(cFoundChildName)) {
        // The Korok that was found is gone: wait for the current animation to end before going
        // back to the "not found" state, unless the Korok was so close that the effect is kept
        // alive for one more round.
        if (mFound)
            return;

        if (!mActor->getASList()->invokeSequenceFunction(0, 0, &ksys::as::Sequence::isFinished))
            return;

        if (mFoundKorokIsNear)
            mFoundKorokIsNear = false;
        else
            changeChild(cNotFoundChildName, nullptr);
    } else if (mFound) {
        // A Korok was found: switch to the "found" state once the animation of the current child
        // has finished.
        if (!mActor->getASList()->invokeSequenceFunction(0, 0,
                                                         &ksys::as::Sequence::isElementFinished))
            return;

        changeChild(cFoundChildName, nullptr);
    }
}

// NON_MATCHING: pure codegen differences. The proc iteration loop is rotated so the first
// getNextProc call is peeled out of the loop; the 0.5 factor is hoisted out of the loop instead
// of being materialized inside the branch; and the stores to mFound and mFoundKorokIsNear are
// combined differently: the goal and flower branches write both flags with one store instead of
// only writing mFoundKorokIsNear in the shared break block. The calls, their order, the
// conditions and the values that end up in memory are identical.
void ArmorSearchKorokRoot::searchNearbyKorokObjects() {
    if (!ksys::gdt::Manager::instance())
        return;

    auto* mgr = ksys::act::BaseProcMgr::instance();
    auto* cs = mgr->lockProcMap();

    const auto filters = ksys::act::BaseProcMgr::ProcFilter::Initializing |
                         ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck;

    ksys::act::BaseProc* proc = nullptr;
    while (true) {
        proc = mgr->getNextProc(cs, proc, filters);
        if (!proc)
            break;

        auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
        if (!actor)
            continue;

        // A hidden Korok that can still be used: the player is close enough to it, and the group
        // it was placed with holds its flower but not the block it hides behind.
        if (proc->getName() == cHiddenKorokName && !actor->isWaitRevivalForUsed()) {
            const sead::Vector3f diff =
                mActor->getMtx().getTranslation() - actor->getMtx().getTranslation();
            if (diff.length() <= *mSearchKorokDis_s) {
                mFound = true;

                if (auto* link_data = actor->getMapObject()->getLinkData()) {
                    if (auto* gen_group = link_data->mGenGroup) {
                        ksys::map::NameMatchType match_type = ksys::map::NameMatchType::Equal;
                        if (gen_group->checkContainsObjWithName(cKorokStartingBlockName,
                                                                &match_type) ||
                            gen_group->checkContainsObjWithName(cKorokPlantName, &match_type))
                            mFound = false;
                    }
                }
            }

            if (mFound) {
                mFoundKorokIsNear = false;
                mFoundPos = actor->getMtx().getTranslation();
                break;
            }
            continue;
        }

        if (!proc->isCalc())
            continue;

        const sead::Vector3f diff =
            mActor->getMtx().getTranslation() - actor->getMtx().getTranslation();
        const f32 dist = diff.length();
        if (dist <= *mSearchKorokDis_s) {
            if (proc->getName() == cKorokSearchAreaName) {
                // The search area links to the object the Korok is looking for.
                auto* link_data = actor->getMapObject()->getLinkData();
                if (!link_data)
                    continue;

                auto* link = link_data->findLinkWithType(ksys::map::MapLinkDefType::BasicSig);
                if (!link)
                    continue;

                auto* linked_obj = link->other_obj;
                if (!linked_obj)
                    continue;

                auto* goal_link_data = linked_obj->getLinkData();
                if (!goal_link_data)
                    continue;

                auto* goal_link =
                    goal_link_data->findLinkWithType(ksys::map::MapLinkDefType::BasicSig);
                if (!goal_link)
                    continue;

                auto* goal_obj = goal_link->other_obj;
                if (!goal_obj)
                    continue;

                sead::FormatFixedSafeString<128> name(goal_obj->getUnitConfigName());
                if (name.isEmpty())
                    continue;

                if (name == cKorokGoalName) {
                    auto* goal_actor = goal_obj->tryGetActor(false);
                    if (goal_actor && !goal_actor->checkLinkBasicSig()) {
                        mFound = true;
                        mFoundKorokIsNear = false;
                    }
                }
            } else if (proc->getName() == cKorokGoalName) {
                // The goal of the Korok: it is still unsolved while its BasicSig is on but its
                // gimmick has not reported success yet.
                if (actor->checkLinkBasicSig() && !actor->checkGimmickSuccessSignal()) {
                    mFound = true;
                    mFoundKorokIsNear = false;
                }
            } else if (proc->getName() == cYabusameMatoName) {
                auto* link_data = actor->getMapObject()->getLinkData();
                if (!link_data)
                    continue;

                auto* link = link_data->findLinkWithType(ksys::map::MapLinkDefType::DeadUp);
                if (!link)
                    continue;

                auto* linked_obj = link->other_obj;
                if (!linked_obj)
                    continue;

                auto* target_link_data = linked_obj->getLinkData();
                if (!target_link_data)
                    continue;

                auto* target_link =
                    target_link_data->findLinkWithType(ksys::map::MapLinkDefType::BasicSigOnOnly);
                if (!target_link)
                    continue;

                auto* target = target_link->getObjectActor();
                if (!target)
                    continue;

                if (!target->isCalc())
                    continue;

                if (!target->checkLinkBasicSig()) {
                    mFound = true;
                    mFoundKorokIsNear = false;
                }
            } else if (proc->getName() == cKorokPlantName) {
                // The flower of a Korok that has not been uncovered yet.
                if (proc->isCalc() && !actor->checkLinkBasicSig()) {
                    mFound = true;
                    mFoundKorokIsNear = false;
                    if (!actor->getASList()->invokeSequenceFunction(0, 0,
                                                                    &ksys::as::Sequence::hasAnim) &&
                        dist <= *mSearchKorokDis_s * 0.5f)
                        mFoundKorokIsNear = true;
                }
            }

            if (mFound) {
                mFoundPos = actor->getMtx().getTranslation();
                break;
            }
        }
    }

    mgr->unlockProcMap();
}

}  // namespace uking::ai
