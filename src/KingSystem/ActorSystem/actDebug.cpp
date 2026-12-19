#include "KingSystem/ActorSystem/actDebug.h"

#include <common/aglDrawContext.h>
#include <gfx/seadTextWriter.h>
#include <lyr/aglRenderInfo.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorTemplate.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actDebugModelMgr.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLinkTag.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Map/mapProperties.h"

namespace ksys::act {

SEAD_SINGLETON_DISPOSER_IMPL(ActorDebug)

const char* ActorDebug::getNullStr(HashUnused*) {
    return &sead::SafeString::cNullChar;
}

// Empty in the original; the name is inferred from the call sites that hand it the map
// properties of the stage that is being loaded.
void ActorDebug::setMapProperties(map::MapProperties* map_props) {}

// NON_MATCHING: identical logic, call order and effects; the compiler allocates registers and
// schedules the string comparisons, the profile selection and the distance computation
// differently, and it emits the infinity-guarded sine/cosine block inline instead of
// out-of-line, so the function is a little smaller.
void ActorDebug::drawScene(agl::lyr::RenderInfo* renderInfo) {
    mModelMgr->updateFrustumCulling();

    auto* mgr = BaseProcMgr::instance();

    if (mFlags.isOn(Flag::DrawLinkTagInfo)) {
        sead::TextWriter::setupGraphics(renderInfo->getDrawContext());

        const auto filters = BaseProcMgr::ProcFilter::SkipAccessCheck;
        auto* cs = mgr->lockProcMap();
        for (auto* proc = mgr->getNextProc(cs, nullptr, filters); proc != nullptr;
             proc = mgr->getNextProc(cs, proc, filters)) {
            if (!mNameFilter.isEmpty() && proc->getName().findIndex(mNameFilter) == -1)
                continue;

            if (!mFlags.isOn(Flag::IgnoreLinkTagFilter)) {
                if (!proc->isCalc())
                    continue;
                if (proc->getName().findIndex("LinkTag") != -1)
                    continue;
                if (proc->shouldSkipJobPush(JobType::PreCalc))
                    continue;
                if (proc->getJobHandler(JobType::PreCalc) == nullptr &&
                    proc->getJobHandler(JobType::Calc1) == nullptr)
                    continue;
            }

            if (mProfileId >= 0) {
                sead::SafeString profile;
                auto* actor = sead::DynamicCast<Actor>(proc);
                auto* link = sead::DynamicCast<map::LinkTag>(proc);
                if (actor)
                    profile = actor->getProfile();
                else if (link)
                    profile = "LinkTag";

                const sead::SafeString profile_name =
                    ActorTemplate::instance()->getProfileName(mProfileId);
                if (profile != profile_name)
                    continue;
            }

            printLinkTagInfo(renderInfo, proc, nullptr);
        }
        mgr->unlockProcMap();
    }

    if (mFlags.isOn(Flag::DrawAllLinkTagInfo)) {
        const auto filters = BaseProcMgr::ProcFilter::SkipAccessCheck;
        auto* cs = mgr->lockProcMap();
        sead::TextWriter::setupGraphics(renderInfo->getDrawContext());

        for (auto* proc = mgr->getNextProc(cs, nullptr, filters); proc != nullptr;
             proc = mgr->getNextProc(cs, proc, filters)) {
            if (auto* actor = sead::DynamicCast<Actor>(proc)) {
                if (actor->getModel() != nullptr)
                    continue;
                if (actor->getMtx().getTranslation().length() <= 0.0f)
                    continue;
                if (actor->getProfile() == "Camera" || actor->getName() == "DebugAttacker")
                    continue;
            } else if (!sead::DynamicCast<map::LinkTag>(proc)) {
                continue;
            }

            printLinkTagInfo(renderInfo, proc, nullptr);
        }

        for (auto* proc = mgr->getNextProc(cs, nullptr, filters); proc != nullptr;
             proc = mgr->getNextProc(cs, proc, filters)) {
            if (auto* actor = sead::DynamicCast<Actor>(proc)) {
                if (actor->getModel() != nullptr)
                    continue;
                if (actor->getMtx().getTranslation().length() <= 0.0f)
                    continue;
                if (actor->getProfile() == "Camera" || actor->getName() == "DebugAttacker")
                    continue;
            } else if (auto* link = sead::DynamicCast<map::LinkTag>(proc)) {
                if (link->mObject == nullptr)
                    continue;

                // The original only evaluates the sine/cosine of infinite components.
                const sead::Vector3f rot = link->mObject->getRotate();
                if (rot.x == sead::Mathf::infinity() || rot.x == -sead::Mathf::infinity())
                    sead::Mathf::sin(rot.x);
                if (rot.y == sead::Mathf::infinity() || rot.y == -sead::Mathf::infinity())
                    sead::Mathf::sin(rot.y);
                if (rot.z == sead::Mathf::infinity() || rot.z == -sead::Mathf::infinity())
                    sead::Mathf::sin(rot.z);
                if (rot.x == sead::Mathf::infinity() || rot.x == -sead::Mathf::infinity())
                    sead::Mathf::cos(rot.x);
                if (rot.y == sead::Mathf::infinity() || rot.y == -sead::Mathf::infinity())
                    sead::Mathf::cos(rot.y);
                if (rot.z == sead::Mathf::infinity() || rot.z == -sead::Mathf::infinity())
                    sead::Mathf::cos(rot.z);
            }
        }

        mgr->unlockProcMap();
    }

    if (mFlags.isOn(Flag::CountFarModels)) {
        auto* placement_mgr = map::PlacementMgr::instance();
        auto& results = placement_mgr->mTraverseResults[1 - placement_mgr->mTraverseResultIdx];

        s32 count = 0;
        for (s32 i = 0; i < results.pre_actors.size(); ++i) {
            auto* obj = results.pre_actors.unsafeAt(i);
            const f32 dx = placement_mgr->mCameraPos.x - obj->getTranslate().x;
            const f32 dz = placement_mgr->mCameraPos.z - obj->getTranslate().z;
            const f32 bound = obj->getActorData().mBoundingForTraverse;
            if (bound > 0.0f &&
                sead::Mathf::sqrt(dx * dx + dz * dz) / bound > mFarModelDistanceRatio)
                ++count;
        }
        for (s32 i = 0; i < results.actors.size(); ++i) {
            auto* obj = results.actors.unsafeAt(i);
            const f32 dx = placement_mgr->mCameraPos.x - obj->getTranslate().x;
            const f32 dz = placement_mgr->mCameraPos.z - obj->getTranslate().z;
            const f32 bound = obj->getActorData().mBoundingForTraverse;
            if (bound > 0.0f &&
                sead::Mathf::sqrt(dx * dx + dz * dz) / bound > mFarModelDistanceRatio)
                ++count;
        }
        mFarModelCount = count;
    }
}

}  // namespace ksys::act
