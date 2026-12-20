#include "KingSystem/ActorSystem/actDebug.h"

#include <common/aglDrawContext.h>
#include <gfx/seadTextWriter.h>
#include <lyr/aglRenderInfo.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorReset.h"
#include "KingSystem/ActorSystem/actActorTemplate.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actDebugBoard.h"
#include "KingSystem/ActorSystem/actDebugModelMgr.h"
#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Graphics/aglRenderer.h"
#include "KingSystem/Graphics/gsysLayer3D.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLinkTag.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Map/mapProperties.h"

namespace ksys::act {

SEAD_SINGLETON_DISPOSER_IMPL(ActorDebug)

// NON_MATCHING: the same members are initialised with the same values, but the compiler schedules
// the stores in a different order; the three unnamed progress handlers are stored as delegates of
// the only delegate signature that could be recovered (ActorTag*), so their tables differ too.
ActorDebug::ActorDebug() {
    mFlags.set(Flag::Default);
    mPickedProcLink.reset();
    mProfileBitmap.fill(~0u);
    mTagName = sead::SafeString::cEmptyString;
}

void ActorDebug::init(sead::Heap* heap) {
    mBoard = new (heap) ActorDebugBoard(cBoardEntryCount, heap);
    mHeap = heap;
    mModelMgr = new (heap) DebugModelMgr;
}

// NON_MATCHING: the debug camera's layer and actor are looked up with the same calls in the same
// order, but the compiler keeps the renderer and the two verified casts in different registers, so
// the number of type checks and the position of the null checks differ slightly.
void ActorDebug::postCalc() {
    if (auto* proc = mDebugCameraProcLink.getProc(nullptr, nullptr)) {
        if (sead::DynamicCast<Actor>(proc)) {
            auto* renderer = agl::lyr::Renderer::instance();
            if (renderer->getDebugCameraState() == agl::lyr::Renderer::cDebugCameraState_Disabled) {
                mDebugCameraProcLink.reset();
            } else {
                auto* actor =
                    sead::DynamicCast<Actor>(mDebugCameraProcLink.getProc(nullptr, nullptr));
                auto* layer = renderer->getLayer(1);
                if (layer != nullptr && sead::DynamicCast<gsys::Layer3D>(layer) != nullptr &&
                    layer->isEnabled()) {
                    const sead::Vector3f pos =
                        actor->getMtx().getTranslation() + sead::Vector3f::ey * 1.3f;
                    layer->setBoundDebugCameraAt(pos);
                }
            }
        }
    }

    if (mRequest == Request::Clear) {
        mRequest = Request::None;
    } else if (mRequest == Request::DeleteAllActors) {
        deleteAllActors(0, sead::SafeString::cEmptyString, false, sead::Vector3f::zero, false);
        mRequest = Request::None;
    }

    mModelMgr->update();
}

void ActorDebug::__auto1() {
    mBoard->update();
}

const char* ActorDebug::getNullStr(HashUnused*) {
    return &sead::SafeString::cNullChar;
}

// Empty in the original; the name is inferred from the call sites that hand it the map
// properties of the stage that is being loaded.
void ActorDebug::setMapProperties(map::MapProperties* map_props) {}

// NON_MATCHING: the same calls, format strings and messages are emitted in the same order, but the
// compiler assigns different registers to the two casts and to the text writer, so the schedule
// and the code size differ slightly.
void ActorDebug::printLinkTagInfo(agl::lyr::RenderInfo* renderInfo, BaseProc* proc,
                                  const char* str) {
    static const char* const sStateNames[] = {"Init", "Calc", "Sleep", "Delete"};

    sead::FixedSafeString<128> text;
    text.format("%s", proc->getName().cstr());

    auto* actor = sead::DynamicCast<Actor>(proc);
    auto* link_tag = sead::DynamicCast<map::LinkTag>(proc);

    if (mProfileId >= 0) {
        if (actor)
            text.appendWithFormat("\n%s", actor->getProfile().cstr());
        else if (link_tag)
            text.appendWithFormat("\nLinkTag");
    }

    if (mFlags.isOn(Flag::DrawDispDistance)) {
        map::Object* obj = nullptr;
        if (actor)
            obj = actor->getMapObject();
        else if (link_tag)
            obj = link_tag->mObject;

        f32 disp;
        f32 load;
        if (obj) {
            disp = obj->getDispDistance(false, false);
            load = obj->getLoadDistance(false);
        } else {
            disp = map::getActorTraverseDist(proc->getName(), 1.0f);
            load = map::getActorTraverseDistPlus100(proc->getName(), 1.0f);
        }

        text.appendWithFormat("\n[%s] disp:%3.1f load:%3.1f", sStateNames[u8(proc->getState())],
                              disp, load);
    }

    if (str)
        text.appendWithFormat("\n%s", str);
}

// NON_MATCHING: the same profiles are compared and the same bitmap bit is tested, but the compiler
// materialises the string for the profile name on the stack and keeps the calls to the (empty)
// termination helper instead of folding them away, so the function is slightly larger.
bool ActorDebug::isProfileEnabled(const char* profile) const {
    if (mEnableAllProfiles)
        return true;

    const sead::SafeString profile_name(profile);
    const auto* tmpl = ActorTemplate::instance();
    for (s32 i = 0; i < tmpl->getNumProfiles(); ++i) {
        if (profile_name.isEqual(tmpl->getProfileName(i)))
            return (mProfileBitmap[i / 32] & (1 << (i % 32))) != 0;
    }
    return false;
}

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
