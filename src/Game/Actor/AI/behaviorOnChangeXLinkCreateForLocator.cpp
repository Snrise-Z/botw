#include "Game/Actor/AI/behaviorOnChangeXLinkCreateForLocator.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/System/physStaticCompoundMgr.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::behavior {

OnChangeXLinkCreateForLocator::OnChangeXLinkCreateForLocator(const InitArg& arg)
    : OnChangeXLinkCreate(arg) {}

OnChangeXLinkCreateForLocator::~OnChangeXLinkCreateForLocator() {
    mLocators.freeBuffer();
}

void OnChangeXLinkCreateForLocator::enter() {
    OnChangeXLinkCreate::enter();
}

void OnChangeXLinkCreateForLocator::calc() {
    OnChangeXLinkCreate::calc();
}

void OnChangeXLinkCreateForLocator::leave() {
    OnChangeXLinkCreate::leave();
}

void OnChangeXLinkCreateForLocator::loadParams() {
    OnChangeXLinkCreate::loadParams();
    getS32(&mEmitSourceType, "EmitSourceType");
    getString(&mTargetLocaterName, "TargetLocaterName");
}

// NON_MATCHING: register allocation, loop codegen and instruction scheduling differ (the locator
// buffer pointers are kept in different registers, the buffer is re-initialised with vector stores
// instead of scalar stores, and the rotation/translation stores are ordered differently). The
// control flow, calls and computed values are identical.
bool OnChangeXLinkCreateForLocator::init_(sead::Heap* heap) {
    if (!OnChangeXLinkCreate::init_(heap))
        return false;

    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return true;

    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return true;

    const s32 num_objects = link_data->mObjects.size();
    ksys::map::Object** objects = link_data->mObjects.getBufferPtr();

    s32 num_matches = 0;
    for (s32 i = 0; i < num_objects; ++i) {
        auto* obj = objects[i];
        if (!obj)
            continue;

        sead::SafeString name(obj->getUnitConfigName());
        if (name.findIndex(mTargetLocaterName) != -1)
            ++num_matches;
    }

    if (num_matches > 0) {
        mHasLocators = true;
        mLocators.tryAllocBuffer(num_matches, heap);
    } else {
        mHasLocators = false;
        mLocators.tryAllocBuffer(1, heap);
    }

    for (s32 i = 0; i < mLocators.size(); ++i)
        mLocators[i] = Locator{};

    if (!mHasLocators)
        return true;

    s32 idx = 0;
    for (s32 i = 0; i < num_objects; ++i) {
        auto* obj = objects[i];
        if (!obj)
            continue;

        sead::SafeString name(obj->getUnitConfigName());
        if (name.findIndex(mTargetLocaterName) == -1)
            continue;

        Locator& loc = mLocators[idx];
        loc.actor_data_idx = obj->getActorDataIdx();
        loc.matrix.makeRT(obj->getRotate(), obj->getTranslate());

        if (obj->getMubinIter().isValid()) {
            s32 field_group = -1;
            obj->getMubinIter().tryGetParamIntByKey(&field_group, "FieldBodyGroup");
            ++field_group;

            if (field_group >= 0) {
                auto* map_mgr = ksys::map::PlacementMgr::instance()->mPlacementMapMgr;
                auto* pmap = &map_mgr->getMap(obj->getIdx());
                if (pmap != nullptr && (pmap->mMapKind == 1 || field_group > 0))
                    loc.field_body_group = pmap->getFieldBodyGroup(field_group);
            }
        }

        ++idx;
    }

    return true;
}

// NON_MATCHING: register allocation, stack frame layout and instruction scheduling differ (the
// locator count is reloaded differently, the actor-data array base and the effect/matrix
// temporaries are assigned to different stack slots, and the singleton is kept in a different
// register). The control flow, calls and emitted keys are identical.
void OnChangeXLinkCreateForLocator::emitXLink() {
    if (!mHasLocators)
        return;

    ksys::map::PlacementActors* pa = ksys::map::PlacementMgr::instance()->mPlacementActors;
    const s32 source_type = *mEmitSourceType;
    if (source_type == 1) {
        sead::FixedSafeString<64> key;
        for (s32 i = 0; i < mLocators.size(); ++i) {
            auto* effects = mActor->getXLink();
            if (!effects)
                continue;

            Locator& loc = mLocators[i];
            key.format(mKey.cstr());
            key.append(pa->mActorData[loc.actor_data_idx].mActorName);

            eft::Effect effect{};
            ksys::xlink::xlinkSearchAndEmit(effects, key.cstr(), ksys::xlink::SearchType::Both,
                                            &effect);

            sead::Matrix34f mtx = loc.matrix;
            if (loc.field_body_group) {
                if (auto* sc_mgr = ksys::phys::System::instance()->getStaticCompoundMgr())
                    mtx = sc_mgr->getTransformedMatrix(loc.field_body_group, mtx);
            }
            effect.setMtx(mtx);
        }
    } else if (source_type == 0) {
        for (s32 i = 0; i < mLocators.size(); ++i) {
            Locator& loc = mLocators[i];
            auto* holder = pa->mActorData[loc.actor_data_idx].mPlacementActor;
            if (!holder || !holder->mActorEffects)
                continue;

            eft::Effect effect{};
            ksys::xlink::xlinkSearchAndEmit(holder->mActorEffects, mKey.cstr(),
                                            ksys::xlink::SearchType::Both, &effect);

            sead::Matrix34f mtx = loc.matrix;
            if (loc.field_body_group) {
                if (auto* sc_mgr = ksys::phys::System::instance()->getStaticCompoundMgr())
                    mtx = sc_mgr->getTransformedMatrix(loc.field_body_group, mtx);
            }
            effect.setMtx(mtx);
        }
    }
}

}  // namespace uking::behavior
