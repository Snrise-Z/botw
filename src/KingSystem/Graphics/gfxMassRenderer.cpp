#include "KingSystem/Graphics/gfxMassRenderer.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelRenderData.h>
#include <gsys/gsysModelScene.h>
#include <gsys/gsysModelUnit.h>
#include "KingSystem/ActorSystem/actDebug.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Framework/frmDebugStatusMgr.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace ksys::gfx {

namespace {
// Default (empty) string used while checking the active event.
sead::SafeString sEmptySafeString;
}  // namespace

// NON_MATCHING: the initialisation stores are emitted in a different order and grouped
// differently (the original fills the slot area with a single bulk zeroing); the fields and the
// values written are identical.
MassRenderer::MassRenderer() {
    for (auto& slot : mSlots)
        slot.mCameraPos = sead::Vector3f::zero;
}

// NON_MATCHING: the free-list relinking loop is laid out differently (the original peels the
// first iteration and re-reads the group count); the same nodes are relinked and the same fields
// are reset.
MassRenderer::~MassRenderer() {
    if (mSlotState < 0) {
        mObjects.freeBuffer();

        for (auto& slot : mSlots) {
            if (slot.mModel != nullptr) {
                gsys::Model::destroy(slot.mModel);
                slot.mModel = nullptr;
            }
        }
    }

    if (mWorkHeap != nullptr)
        dispose(true);

    if (mGroupPool.mGroups.isBufferReady()) {
        Group* node = mGroupPool.mFree;
        for (s32 i = 0; i < mGroupPool.mGroups.size(); ++i) {
            Group* next = mGroupPool.mGroups.unsafeAt(i);
            next->next = node;
            node = next;
        }
        mGroupPool.mFree = node;

        mGroupPool.mGroups = sead::PtrArray<Group>();
        delete[] reinterpret_cast<u8*>(mGroupPool.mWork);
        mGroupPool.mFree = nullptr;
        mGroupPool.mWork = nullptr;
    }
}

/// Compares two objects by their actor data index, descending.
static s32 compareObjects(const void* lhs, const void* rhs) {
    auto* a = static_cast<const map::Object*>(lhs);
    auto* b = static_cast<const map::Object*>(rhs);
    if (a == nullptr)
        return 1;
    if (b == nullptr)
        return -1;
    return static_cast<s32>(b->getActorDataIdx()) - static_cast<s32>(a->getActorDataIdx());
}

// NON_MATCHING: instruction scheduling and register allocation differ throughout (and the
// original divides by three with an unsigned multiply); the filtering, sorting and grouping of the
// objects is identical.
void MassRenderer::setup(const sead::PtrArray<map::Object>& objects,
                         const sead::Vector3f& camera_pos, f32 fade) {
    if (mWorkHeap == nullptr)
        return;

    mCS2.lock();

    if (mObjects.capacity() < objects.size()) {
        u32 flag = mFlags & 1;

        auto* debug = frm::DebugStatusMgr::instance();
        if (debug != nullptr && debug->isField20())
            flag = flag != 0 && !debug->isField22();

        auto* event = evt::Manager::instance()->getActiveEvent();
        bool is_demo = false;
        if (event != nullptr) {
            const sead::SafeString& name = event->getEventName();
            is_demo = name == "Demo122_0" || name == "Demo110_0" || name == "Demo119_0" ||
                      name == "Demo116_0";
        }

        if (!is_demo && flag != 0) {
            sead::SafeString name = sEmptySafeString;
            if (event != nullptr)
                name = event->getEventName();
        }
    }

    mObjects.clear();
    for (s32 i = 0; i < objects.size(); ++i) {
        auto* obj = objects.unsafeAt(i);
        if (obj == nullptr)
            continue;
        if (mObjects.isFull())
            break;
        if (obj->getFlags0().isOn(map::Object::Flag0::UnderGodForest))
            continue;
        mObjects.pushBack(obj);
    }

    s32 (*cmp)(const void*, const void*) = compareObjects;
    sortObjects(cmp);

    // Return every group node to the free list.
    for (s32 i = 0; i < mGroupPool.mGroups.size(); ++i) {
        Group* node = mGroupPool.mGroups.unsafeAt(i);
        node->next = mGroupPool.mFree;
        mGroupPool.mFree = node;
    }
    mGroupPool.mGroups.clear();

    // Build the groups of objects that share an actor data entry.
    if (mObjects.size() != 0) {
        u16 actor_data_idx = mObjects.unsafeAt(0)->getActorDataIdx();
        u16 start = 0;
        for (s32 i = 1; i < mObjects.size(); ++i) {
            map::Object* obj = mObjects.unsafeAt(i);
            if (obj != nullptr && obj->getActorDataIdx() != actor_data_idx) {
                addGroup(actor_data_idx, start, static_cast<u16>(i));
                actor_data_idx = obj->getActorDataIdx();
                start = static_cast<u16>(i);
            }
        }
        addGroup(actor_data_idx, start, static_cast<u16>(mObjects.size()));
    }

    mCS.lock();
    const s32 current = mDrawIndex;
    const s32 next = (static_cast<u32>(current) + 1) % 3;
    mNextIndex = current;
    mCS.unlock();

    Slot& slot = mSlots[next];
    slot.mCameraPos = camera_pos;
    slot.mFade = fade;

    slot.mModel->clear();

    const s32 bitmask_size = slot.mBitmask.size();
    slot.mFlags = 0;
    for (s32 i = 0; i < bitmask_size; ++i)
        slot.mBitmask.getBufferPtr()[i] = 0;

    // Register the model units of the current slot in the new slot's bitmask.
    gsys::Model* current_model = mSlots[current].mModel;
    for (s32 i = 0; i < current_model->getUnits().size(); ++i) {
        gsys::ModelInfo* info = mSlots[current].mModel->getUnits().unsafeAt(i);
        gsys::ModelUnit* unit = info->mModelUnit;
        const u32 id = static_cast<u32>(unit->getRenderData()->mRenderIndex);
        const u32 idx = id & 0x7fffffff;

        DrawData* data = idx < static_cast<u32>(mSlots[current].mData.size()) ?
                             mSlots[current].mData.getBufferPtr() + idx :
                             mSlots[current].mData.getBufferPtr();
        if ((id & 0x80000000) != 0)
            continue;
        if (data->mValue1 <= data->mValue0)
            continue;

        const u32 word_idx = idx >> 5;
        u32* words = mSlots[next].mBitmask.getBufferPtr();
        u32* word =
            word_idx < static_cast<u32>(mSlots[next].mBitmask.size()) ? words + word_idx : words;
        *word |= 1u << (idx & 0x1f);
    }

    mCS2.unlock();
}

void MassRenderer::addGroup(u16 actor_data_idx, u16 start, u16 end) {
    if (mGroupPool.mGroups.isFull())
        return;

    Group* node = mGroupPool.mFree;
    if (node != nullptr)
        mGroupPool.mFree = node->next;

    node->mActorDataIdx = actor_data_idx;
    node->mStart = start;
    node->mEnd = end;
    node->mProcessed = false;
    mGroupPool.mGroups.pushBack(node);
}

// NON_MATCHING: the stack frame is smaller, the group loops are unrolled differently and the
// reconstruction of the slot's instance data uses a different division sequence; the same groups
// are processed and the same slot is bound.
bool MassRenderer::update(map::PlacementMgr* mgr) {
    if (mWorkHeap == nullptr)
        return false;

    mCS2.lock();

    s32 count = mGroupPool.mGroups.size();
    if (count >= 1) {
        bool slot_ready = false;
        s32 slot = -1;

        for (s32 i = 0; i < count; ++i) {
            Group* group = mGroupPool.mGroups.unsafeAt(i);
            if (group->mProcessed)
                continue;

            const map::ActorData& data = mgr->mPlacementActors->mActorData[group->mActorDataIdx];
            if (!data.mFlags.isOnBit(map::ActorData::Flag::MassRendererReady) ||
                !data.mFlags.isOnBit(map::ActorData::Flag::MassRendererModelReady))
                continue;

            if (!slot_ready) {
                mCS.lock();
                mNextIndex = mDrawIndex;
                slot = (static_cast<u32>(mDrawIndex) + 1) % 3;
                mCS.unlock();

                mSlots[slot].mModel->clear();
                mSlots[slot].mFlags = 0;

                for (s32 j = 0; j < mGroupPool.mGroups.size(); ++j) {
                    Group* other = mGroupPool.mGroups.unsafeAt(j);
                    if (other->mProcessed)
                        buildInstances(slot, mgr, other);
                }
                slot_ready = true;
            }

            buildInstances(slot, mgr, group);
            group->mProcessed = true;
        }

        if (!slot_ready) {
            if (mSlots[mNextIndex].mFlags == 0) {
                mCS2.unlock();
                return false;
            }

            mCS.lock();
            mNextIndex = mDrawIndex;
            slot = (static_cast<u32>(mDrawIndex) + 1) % 3;
            mCS.unlock();

            mSlots[slot].mModel->clear();
            mSlots[slot].mFlags = 0;

            for (s32 j = 0; j < mGroupPool.mGroups.size(); ++j) {
                Group* other = mGroupPool.mGroups.unsafeAt(j);
                if (other->mProcessed)
                    buildInstances(slot, mgr, other);
            }
        }

        mSlots[slot].mModel->bindToModelScene();
        mCS.lock();
        mNextIndex = slot;
        mCS.unlock();
        mCS2.unlock();
        return true;
    }

    mCS.lock();
    s32 slot = (static_cast<u32>(mDrawIndex) + 1) % 3;
    mNextIndex = mDrawIndex;
    mCS.unlock();

    if (mSlots[slot].mModel->getUnits().size() != 0) {
        mSlots[slot].mModel->clear();
        mSlots[slot].mFlags = 0;

        for (s32 j = 0; j < mGroupPool.mGroups.size(); ++j) {
            Group* other = mGroupPool.mGroups.unsafeAt(j);
            if (other->mProcessed)
                buildInstances(slot, mgr, other);
        }
    }

    if (mSlots[(static_cast<u32>(slot) + 1) % 3].mModel->getUnits().size() < 1) {
        mCS2.unlock();
        return false;
    }

    mSlots[slot].mModel->bindToModelScene();
    mCS.lock();
    mNextIndex = slot;
    mCS.unlock();
    mCS2.unlock();
    return true;
}

void MassRenderer::requestDraw(map::PlacementMgr* mgr, bool flag) {
    if (flag) {
        if (mDrawIndex != mNextIndex && mScene->isPrepared())
            updateDrawBuffers();
    }

    mFlags = mScene->getFadeValue() > 0.0f ? (mFlags | static_cast<u32>(Flags::Fading)) :
                                             (mFlags & ~static_cast<u32>(Flags::Fading));

    auto* debug = act::ActorDebug::instance();
    if (debug != nullptr && debug->hasFlag(act::ActorDebug::Flag::DisableMassRendererDraw))
        return;

    mSlots[mDrawIndex].mModel->requestDraw();
}

}  // namespace ksys::gfx
