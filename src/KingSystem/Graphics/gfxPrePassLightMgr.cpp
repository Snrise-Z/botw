#include "KingSystem/Graphics/gfxPrePassLightMgr.h"
#include "KingSystem/Graphics/gfxLocationalLightMgr.h"

#include <basis/seadNew.h>

namespace ksys::gfx {

// NON_MATCHING: identical logic; the array allocation loops differ only in register
// allocation and instruction scheduling.
void PrePassLightMgr::initialize(agl::lght::LightPrePass* prePass, s32 lightMax, s32 viewNum,
                                 sead::Heap* heap) {
    mLightPrePass = prePass;
    mValidNum = 0;

    initPrepareImpl_(heap);

    if (lightMax >= 1) {
        auto* lights = new (heap, 8, std::nothrow) Light[lightMax];
        if (lights) {
            mLightMax = lightMax;
            mLights = lights;
        }
    }

    if (viewNum >= 1) {
        auto* drawLightNum = new (heap, 8, std::nothrow) u32[viewNum];
        if (drawLightNum) {
            mViewNum = viewNum;
            mDrawLightNum = drawLightNum;
        }
    }

    if (mLightMax == 0)
        return;

    agl::UniformBlock* declared = nullptr;
    for (u64 i = 0; i != mLightMax; ++i) {
        Light& light = mLights[i];
        if (viewNum >= 1) {
            auto* ubos = new (heap, 8, std::nothrow) Light::Ubo[viewNum];
            if (ubos) {
                light.mViewNum = viewNum;
                light.mUbos = ubos;
            }
        }

        setVisibleAll(i, true);
        initImpl_(light, heap);

        for (u64 v = 0; v != light.mViewNum; ++v) {
            agl::UniformBlock& block = light.mUbos[v].mBlock;
            if (declared == nullptr) {
                initViewUboImpl_(&block, heap);
                declared = &block;
            } else {
                block.declare(*declared);
            }
            block.create(heap, 2, 1);
        }
    }
}

// NON_MATCHING: identical logic; the destroy loops differ only in register allocation and
// induction-variable form.
void PrePassLightMgr::destroy() {
    for (u64 i = 0; i != mLightMax; ++i) {
        Light& light = mLights[i];

        Light::Ubo* ubo = light.mUbos;
        u64 num = light.mViewNum;
        for (u64 v = 0; v != num; ++v, ++ubo)
            ubo->mBlock.destroy();

        destroyImpl_(light);

        if (light.mUbos) {
            delete[] light.mUbos;
            light.mUbos = nullptr;
            light.mViewNum = 0;
        }
    }

    if (mDrawLightNum) {
        delete[] mDrawLightNum;
        mDrawLightNum = nullptr;
        mViewNum = 0;
    }

    if (mLights) {
        delete[] mLights;
        mLights = nullptr;
        mLightMax = 0;
    }
}

void PrePassLightMgr::calc() {
    if (mValidNum == 0)
        return;

    calcPrepareImpl_();

    u32 num = mValidNum;
    if (mLightMax < num)
        num = mLightMax;
    if (num == 0)
        return;

    Light* light = mLights;
    for (u32 i = 0; i != num; ++i) {
        if (isLightEnabled(i))
            calcImpl_(*light);
        ++light;
    }
}

// NON_MATCHING: identical logic; the per-light loop's light/Ubo pointer temporaries and the
// draw-light counter are allocated differently.
s32 PrePassLightMgr::calcView(s32 viewIndex, const agl::lght::LightPrePass::Context& context,
                              s32 bufferIndex) {
    u32* drawLightNum = getDrawLightNumRef(viewIndex);
    *drawLightNum = 0;

    if (mValidNum == 0)
        return 0;

    u32 num = mValidNum;
    if (mLightMax < num)
        num = mLightMax;
    if (num == 0)
        return 0;

    const u8 bufferIndex8 = static_cast<u8>(bufferIndex);
    for (u32 i = 0; i != num; ++i) {
        if (!isLightEnabled(i))
            continue;

        const s32 result = calcViewImpl_(mLights[i], viewIndex, context);
        Light::Ubo* node = getLight(i)->getUbo(viewIndex);

        // A set bit 0 marks the light as invalid for the update/draw passes.
        if (result & 1)
            node->mFlag &= ~1;
        else
            node->mFlag |= 1;

        if (!(result & 1))
            continue;

        Light::Ubo* target = mLights[i].getUbo(viewIndex);
        target->mBlock.mViewIndex = bufferIndex8;
        const agl::GPUMemAddrBase addr(target->mBlock.mMemAddr, target->mBlock.mViewStride *
                                                                    bufferIndex8 *
                                                                    target->mBlock.mStride);
        target->mBlock.mGpuAddr = addr.getAlignmentAddress();
        ++*drawLightNum;
    }

    return *drawLightNum;
}

void PrePassLightMgr::updateGPU() const {
    if (mValidNum == 0)
        return;

    updateGpuPrepareImpl_();

    u32 num = mValidNum;
    if (mLightMax < num)
        num = mLightMax;
    if (num == 0)
        return;

    const Light* light = mLights;
    for (u32 i = 0; i != num; ++i) {
        if (isLightEnabled(i))
            updateGpuImpl_(*light);
        ++light;
    }
}

// NON_MATCHING: identical logic; the per-light loop's light/Ubo pointer temporaries and the
// GPUMemAddr setup are allocated differently.
void PrePassLightMgr::updateViewGPU(s32 viewIndex,
                                    const agl::lght::LightPrePass::Context& context) const {
    if (mValidNum == 0)
        return;

    if (*getDrawLightNumRef(viewIndex) == 0)
        return;

    updateViewGpuPrepareImpl_(viewIndex, context);

    u32 num = mValidNum;
    if (mLightMax < num)
        num = mLightMax;
    if (num == 0)
        return;

    for (u32 i = 0; i != num; ++i) {
        if (!isLightEnabled(i))
            continue;
        if (!isVisible(i, viewIndex))
            continue;

        const Light::Ubo* node = getLight(i)->getUbo(viewIndex);
        if (node->mFlag & 1)
            continue;

        updateViewGpuImpl_(mLights[i], viewIndex, context);
        updateUBO_(mLights[i], viewIndex, context);

        const Light::Ubo* target = mLights[i].getUbo(viewIndex);
        agl::GPUMemAddrBase addr(target->mBlock.mMemAddr, target->mBlock.mViewStride *
                                                              target->mBlock.mViewIndex *
                                                              target->mBlock.mStride);
        addr.flushCPUCache(target->mBlock.mSize);
    }
}

// NON_MATCHING: identical logic; the per-light loop's light/Ubo pointer temporaries are
// allocated differently.
void PrePassLightMgr::draw(agl::DrawContext* drawContext, s32 viewIndex,
                           const agl::lght::LightPrePass::Context& context,
                           agl::lght::LightPrePass::CallbackArg& callbackArg) const {
    if (mValidNum == 0)
        return;

    if (*getDrawLightNumRef(viewIndex) == 0)
        return;

    drawPrepareImpl_(viewIndex, context, callbackArg);

    u32 num = mValidNum;
    if (mLightMax < num)
        num = mLightMax;
    if (num == 0)
        return;

    for (u32 i = 0; i != num; ++i) {
        if (!isLightEnabled(i))
            continue;
        if (!isVisible(i, viewIndex))
            continue;

        const Light::Ubo* node = getLight(i)->getUbo(viewIndex);
        if (node->mFlag & 1)
            continue;

        drawImpl_(drawContext, mLights[i], viewIndex, context, callbackArg);
    }
}

// NON_MATCHING: identical logic; the per-light loop's light/Ubo pointer temporaries are
// allocated differently.
void PrePassLightMgr::drawDebug(agl::DrawContext* drawContext, s32 viewIndex,
                                const agl::lght::LightPrePass::Context& context) const {
    u32 num = mValidNum;
    if (mLightMax < num)
        num = mLightMax;
    if (num == 0)
        return;

    for (u32 i = 0; i != num; ++i) {
        if (!isLightEnabled(i))
            continue;
        if (!isVisible(i, viewIndex))
            continue;

        const Light::Ubo* node = getLight(i)->getUbo(viewIndex);
        if (node->mFlag & 1)
            continue;

        drawDebugImpl_(drawContext, mLights[i], viewIndex, context);
    }
}

// NON_MATCHING: identical logic; the per-light loop's light/Ubo pointer temporaries are
// allocated differently.
void PrePassLightMgr::drawDebugTest(agl::DrawContext* drawContext, s32 viewIndex,
                                    const agl::lght::LightPrePass::Context& context) const {
    u32 num = mValidNum;
    if (mLightMax < num)
        num = mLightMax;
    if (num == 0)
        return;

    for (u32 i = 0; i != num; ++i) {
        if (!isLightEnabled(i))
            continue;
        if (!isVisible(i, viewIndex))
            continue;

        const Light::Ubo* node = getLight(i)->getUbo(viewIndex);
        if (node->mFlag & 1)
            continue;

        drawDebugTestImpl_(drawContext, mLights[i], viewIndex, context);
    }
}

s32 PrePassLightMgr::getDrawLightNum(s32 viewIndex) const {
    return *getDrawLightNumRef(viewIndex);
}

void PrePassLightMgr::genMessage(sead::hostio::Context* context) {
    // The unused label is built in its own scope so the loop can reuse its stack slot, as the
    // original does.
    {
        sead::FormatFixedSafeString<256> name("Min=0, Max=%d", mLightMax - 1);
    }

    genMessagePrepareImpl_(context);

    u32 num = mValidNum;
    if (mLightMax < num)
        num = mLightMax;
    Light* light = mLights;
    for (u32 i = 0; i != num; ++i) {
        sead::FormatFixedSafeString<256> group("GroupHeader = %d", i);
        genMessageImpl_(context, *light, i);
        ++light;
    }
}

void PrePassLightMgr::listenPropertyEvent(const sead::hostio::PropertyEvent* event) {
    listenPropertyEventPrepareImpl_(event);

    u32 num = mValidNum;
    if (mLightMax < num)
        num = mLightMax;
    Light* light = mLights;
    for (u32 i = 0; i != num; ++i) {
        listenPropertyEventImpl_(event, *light, i);
        ++light;
    }
}

}  // namespace ksys::gfx
