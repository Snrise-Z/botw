#include "KingSystem/Sound/sndBarslistArchive.h"

#include <basis/seadNew.h>
#include <resource/seadResource.h>
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::snd {

BarslistArchive::BarslistArchive() = default;

BarslistArchive::~BarslistArchive() {
    delete mRoot;
}

void BarslistArchive::loadRes(sead::Heap* heap) {
    loadBarslistInfo_(heap);
}

al::ByamlIter BarslistArchive::getBarslist(const sead::SafeString& name) const {
    const auto iter = mRoot->getIterByKey(name.cstr());
    return al::ByamlIter{iter};
}

s32 BarslistArchive::getNumFiles(const al::ByamlIter& list) const {
    return list.getSize();
}

void BarslistArchive::loadBarslistInfo_(sead::Heap* heap) {
    res::LoadRequest request;
    request.mRequester = "snd::BarslistArchive";
    request.mIsOnDemandLoad = true;
    mHandle.load("Sound/ResourceList/BarslistInfo.byml", &request);

    auto* resource = sead::DynamicCast<sead::DirectResource>(mHandle.getResource());
    delete mRoot;
    mRoot = new (heap, 8) al::ByamlIter(resource->getRawData());
}

}  // namespace ksys::snd
