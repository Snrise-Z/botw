#pragma once

#include <container/seadBuffer.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterList.h>
#include <utility/aglParameterObj.h>
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/Utils/ParamIO.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

class ASResource;

class AS : public ParamIO, public Resource {
    SEAD_RTTI_OVERRIDE(AS, Resource)
public:
    AS();
    ~AS() override;
    AS(const AS&) = delete;
    auto operator=(const AS&) = delete;

    void doCreate_(u8*, u32, sead::Heap*) override;
    bool needsParse() const override { return true; }
    bool parse_(u8* data, size_t size, sead::Heap* heap) override;
    void finalize_() override;

    const sead::Buffer<ASResource*>& getElementResources() const { return mElementResources; }
    const auto& getRandomRateMin() const { return *mRandomRateMin; }
    const auto& getRandomRateMax() const { return *mRandomRateMax; }
    const auto& getForbidPartialDemoAs() const { return *mForbidPartialDemoAS; }
    const auto& getUseIk() const { return *mUseIK; }

    ASResource* getFirstResource() const;
    float getRandomRate() const;

private:
    friend class ASList;

    sead::Buffer<ASResource*> mElementResources;
    agl::utl::ParameterList mElementsList;

    agl::utl::ParameterObj mCommonParams;
    agl::utl::Parameter<f32> mRandomRateMin;
    agl::utl::Parameter<f32> mRandomRateMax;
    agl::utl::Parameter<bool> mForbidPartialDemoAS;
    agl::utl::Parameter<bool> mUseIK;
    // Highest priority in the resource tree (from ASResource::getPriority), clamped to 0xff.
    u8 mPriority{};  // 0x3b8
    // Number of asset resources in the resource tree (from ASResource::getNumAssets), clamped to
    // 0xff.
    u8 mAssetCount{};  // 0x3b9
    // Bit 0: the tree contains a sequence with a playback rate (FloatArray value) below 1.0.
    u8 mHasPartialPlayback{};  // 0x3ba
    // Bitmask of the asset resource types used by the tree; see ASList::addAS_.
    u8 mAssetTypeFlags{};  // 0x3bb
    sead::Heap* mHeap{};   // 0x3c0
};
KSYS_CHECK_SIZE_NX150(AS, 0x3c8);

}  // namespace ksys::res
