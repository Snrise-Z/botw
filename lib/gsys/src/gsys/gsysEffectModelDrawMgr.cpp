#include "gsys/gsysEffectModelDrawMgr.h"

#include <basis/seadNew.h>

#include <gsys/gsysModelDrawObj.h>

namespace gsys {

EffectModelDrawMgr::EffectModelDrawMgr()
    : mNumUnits(0), mNumDrawObjs(0), mFlags(0), mUnits(), mDrawObjs(nullptr) {}

EffectModelDrawMgr::~EffectModelDrawMgr() {
    ModelDrawObj::freeBuffer(mDrawObjs, mNumDrawObjs);
    if (mDrawObjs)
        operator delete(mDrawObjs);
    mUnits.freeBuffer();
}

bool EffectModelDrawMgr::initialize(int numUnits, int numDrawObjs, u32 numViews, sead::Heap* heap) {
    mNumUnits = numUnits;
    mNumDrawObjs = numDrawObjs;
    mFlags = 0;

    mUnits.tryAllocBuffer(numUnits, heap);

    ModelDrawObj::CreateArg arg;
    arg.mNumViews = numViews;
    arg.mNumRenderViews = 2;

    ModelDrawObj* draw_objs =
        static_cast<ModelDrawObj*>(operator new[](mNumDrawObjs * sizeof(ModelDrawObj), heap, 8));
    for (s32 i = 0; i < mNumDrawObjs; ++i)
        new (&draw_objs[i]) ModelDrawObj();

    mDrawObjs = draw_objs;
    ModelDrawObj::initialize(draw_objs, mNumDrawObjs, arg, heap);
    return true;
}

u32 EffectModelDrawMgr::addModel(EffectModelDrawUnit::CreateArg arg, sead::Heap* heap) {
    mMutex.lock();

    for (u32 id = 0; id < mNumUnits; ++id) {
        EffectModelDrawUnit& unit = mUnits[id];
        if (unit.mFlags & 5)
            continue;

        unit.mFlags |= 4;
        mMutex.unlock();

        bool initialized = mUnits[id].initialize(arg, heap);

        mMutex.lock();
        if (initialized) {
            mUnits[id].mFlags |= 1;
            mUnits[id].mFlags &= ~4u;
            mMutex.unlock();
            return id;
        }

        mUnits[id].mFlags &= ~1u;
        mUnits[id].mFlags &= ~4u;
        mMutex.unlock();
        return -1;
    }

    mMutex.unlock();
    return -1;
}

bool EffectModelDrawMgr::requestDeleteModel(u32 id) {
    if (mNumUnits <= id)
        return false;

    mMutex.lock();
    mUnits[id].mFlags |= 2;
    mMutex.unlock();
    return true;
}

bool EffectModelDrawMgr::execDeleteModel(u32 id) {
    mMutex.lock();

    bool deleted;
    if (mUnits[id].mFlags & 2) {
        if (mUnits[id].mFlags & 1) {
            mUnits[id].mFlags &= ~1u;
            mUnits[id].mFlags &= ~2u;
            mUnits[id].destroy();
            deleted = true;
        } else {
            deleted = false;
        }
    } else {
        deleted = true;
    }

    mMutex.unlock();
    return deleted;
}

void EffectModelDrawMgr::preCalc() {
    mMutex.lock();

    mFlags = 0;
    for (u32 i = 0; i < mNumUnits; ++i) {
        EffectModelDrawUnit& unit = mUnits[i];
        if ((unit.mFlags & 3) != 1)
            continue;

        unit.mNumInstances = 0;
        for (u32 j = 0; j < unit.mNumViews; ++j)
            unit.mViewInstanceCounts[j] = 0;
    }

    mMutex.unlock();
}

void EffectModelDrawMgr::postCalc() {
    mMutex.lock();

    for (u32 i = 0; i < mNumUnits; ++i) {
        EffectModelDrawUnit& unit = mUnits[i];
        if ((unit.mFlags & 3) == 1)
            unit.pushBack(this);
    }

    mMutex.unlock();
}

bool EffectModelDrawMgr::addInstance(u32 id, u32 view, const sead::Matrix34f& matrix,
                                     const sead::Vector3f& position,
                                     const agl::lght::LocalLightMapObj* light, u16 instance_value) {
    if (mNumUnits <= id)
        return false;

    mMutex.lock();
    if (mUnits[id].mFlags & 2) {
        mMutex.unlock();
        return false;
    }

    bool added = false;
    if (mUnits[id].mFlags & 1) {
        mDrawObjsMutex.lock();
        added = mUnits[id].addInstance(this, view, matrix, position, light, instance_value);
        mDrawObjsMutex.unlock();
    }

    mMutex.unlock();
    return added;
}

}  // namespace gsys
