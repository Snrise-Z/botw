#include <cstddef>

#include <gsys/gsysModelSceneFx.h>
#include <gsys/gsysOfxLensFlareRig.h>
#include <gsys/gsysOfxRig.h>

namespace gsys {

ModelSceneFx::CreateArg::CreateArg() : mNumViews(1) {}

static_assert(sizeof(OfxRig<OfxLensFlareImpl>::OfxObj) == 0x28, "OfxObj size mismatch");
static_assert(sizeof(OfxRig<OfxLensFlareImpl>::OfxHook) == 0x50, "OfxHook size mismatch");
static_assert(offsetof(OfxRig<OfxLensFlareImpl>, mPresetIndex) == 0x278,
              "OfxRig preset index offset mismatch");
static_assert(sizeof(ModelSceneFx::OfxResMgr<OfxLensFlareRig, OfxLensFlareImpl>) == 0x68,
              "OfxResMgr size mismatch");

template <typename Rig, typename Impl>
ModelSceneFx::OfxResMgr<Rig, Impl>::~OfxResMgr() {
    mFreeObjs.freeBuffer();
    mActiveObjs.freeBuffer();
    if (mObjArray) {
        delete[] mObjArray;
        mObjArray = nullptr;
        mNumObjs = 0;
    }

    mFreeHooks.freeBuffer();
    mActiveHooks.freeBuffer();
    if (mHookArray) {
        delete[] mHookArray;
        mHookArray = nullptr;
        mNumHooks = 0;
    }
}

template class ModelSceneFx::OfxResMgr<OfxLensFlareRig, OfxLensFlareImpl>;

}  // namespace gsys
