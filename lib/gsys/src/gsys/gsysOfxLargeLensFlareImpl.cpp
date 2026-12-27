#include "gsys/gsysOfxLensFlareRig.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Graphics/aglFxOccludedEffectMgr.h"

namespace agl::env {

template EnvObj* EnvObj::TypeToID<gsys::OfxLargeLensFlareImpl>::createInstance(sead::Heap*);
template EnvObj* EnvObj::TypeToID<gsys::OfxLargeLensFlareImpl::Preset>::createInstance(sead::Heap*);

}  // namespace agl::env

namespace agl::fx {

/// Returns the Ofx instance of type T with the given index, or nullptr if there is none.
// NON_MATCHING: the compiler defers the type array bounds clamp until after the negative-index
// check instead of performing it before the branch.
template <typename T>
T* OccludedEffectMgr::getOfx(int index) {
    s32 type_index = -1;
    for (s32 i = 0; i < mNumOfxTypes; ++i) {
        if (mOfxType[i] == T::sTypeInfo->id) {
            type_index = i;
            break;
        }
    }

    const s32& type = mOfxType[type_index];
    agl::env::EnvObj* obj = nullptr;
    if (index >= 0)
        obj = mpEnvObjBuffer->getObject(type, index);
    return sead::DynamicCast<T>(obj);
}

// The other occluded lens flare effects are looked up through this template as well, so their
// instantiations live next to the large lens flare's.
template gsys::OfxLensFlareImpl* OccludedEffectMgr::getOfx<gsys::OfxLensFlareImpl>(int);
template gsys::OfxLargeLensFlareImpl* OccludedEffectMgr::getOfx<gsys::OfxLargeLensFlareImpl>(int);
template agl::fx::OfxLensFlare* OccludedEffectMgr::getOfx<agl::fx::OfxLensFlare>(int);
template agl::fx::OfxLensFlareDynamic* OccludedEffectMgr::getOfx<agl::fx::OfxLensFlareDynamic>(int);

}  // namespace agl::fx

namespace gsys {

const agl::env::TypeInfo* OfxLargeLensFlareImpl::sTypeInfo = nullptr;
const agl::env::TypeInfo* OfxLargeLensFlareImpl::Preset::sTypeInfo = nullptr;

s32 OfxLargeLensFlareImpl::Preset::getTypeID() const {
    return sTypeInfo->id;
}

s32 OfxLargeLensFlareImpl::Preset::getMaxElementNum() const {
    return 20;
}

OfxLargeLensFlareImpl::~OfxLargeLensFlareImpl() = default;

s32 OfxLargeLensFlareImpl::getTypeID() const {
    return sTypeInfo->id;
}

s32 OfxLargeLensFlareImpl::getMaxElementNum() const {
    return 20;
}

}  // namespace gsys
