#include "gsys/gsysOfxLensFlareRig.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Graphics/aglFxOccludedEffectMgr.h"

namespace agl::env {

template EnvObj* EnvObj::TypeToID<gsys::OfxLargeLensFlareImpl>::createInstance(sead::Heap*);
template EnvObj* EnvObj::TypeToID<gsys::OfxLargeLensFlareImpl::Preset>::createInstance(sead::Heap*);
// Postponed: gsys::OfxLargeLensFlareRig is still a placeholder in gsysOfxLensFlareRig.h; its own
// task turns it into an OfxRig-derived class, at which point its createInstance can be instantiated
// here. template EnvObj* EnvObj::TypeToID<gsys::OfxLargeLensFlareRig>::createInstance(sead::Heap*);

}  // namespace agl::env

namespace agl::fx {

/// Returns the Ofx instance of type T with the given index, or nullptr if there is none.
// NON_MATCHING: the compiler schedules the bounds clamp of mOfxType after the negative-index
// branch and hoists the buffer pointer load above it, whereas the original performs the clamp
// before the branch. The control flow and all values are identical.
template <typename T>
T* OccludedEffectMgr::getOfx(int index) {
    s32 type_index = -1;
    for (s32 i = 0; i < mNumOfxTypes; ++i) {
        if (mOfxType[i] == T::sTypeInfo->id) {
            type_index = i;
            break;
        }
    }

    agl::env::EnvObj* obj = nullptr;
    if (index >= 0)
        obj = mpEnvObjBuffer->getObject(mOfxType[type_index], index);
    return sead::DynamicCast<T>(obj);
}

// The other occluded lens flare effects are looked up through this template as well, so their
// instantiations live next to the large lens flare's.
template gsys::OfxLargeLensFlareImpl* OccludedEffectMgr::getOfx<gsys::OfxLargeLensFlareImpl>(int);
template agl::fx::OfxLensFlare* OccludedEffectMgr::getOfx<agl::fx::OfxLensFlare>(int);
template agl::fx::OfxLensFlareDynamic* OccludedEffectMgr::getOfx<agl::fx::OfxLensFlareDynamic>(int);

}  // namespace agl::fx

namespace gsys {

OfxLargeLensFlareImpl::~OfxLargeLensFlareImpl() = default;

s32 OfxLargeLensFlareImpl::getTypeID() const {
    return sTypeInfo->id;
}

s32 OfxLargeLensFlareImpl::getMaxElementNum() const {
    return 20;
}

}  // namespace gsys
