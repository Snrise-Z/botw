#pragma once

#include <basis/seadTypes.h>
#include <common/aglDrawContext.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Graphics/aglLightPrePass.h"
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
namespace hostio {
class Context;
class PropertyEvent;
}  // namespace hostio
}  // namespace sead

namespace ksys::gfx {

class LocationalLightMgr;

class PrePassLightMgr : public sead::hostio::Node {
public:
    // Expanded from SEAD_RTTI_OVERRIDE: LocationalLightMgr embeds this class and declares the
    // RTTI helpers that form the base of its type-info chain. Defining these helpers after
    // LocationalLightMgr breaks the header include cycle.
    static const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfoStatic();
    static bool checkDerivedRuntimeTypeInfoStatic(const sead::RuntimeTypeInfo::Interface* typeInfo);

    virtual bool
    checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* typeInfo) const {
        return checkDerivedRuntimeTypeInfoStatic(typeInfo);
    }

    virtual const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo() const {
        return getRuntimeTypeInfoStatic();
    }

public:
    struct Light;

    virtual void initialize(agl::lght::LightPrePass* prePass, s32 lightMax, s32 viewNum,
                            sead::Heap* heap);
    virtual void destroy();
    virtual void calc();
    virtual s32 calcView(s32 viewIndex, const agl::lght::LightPrePass::Context& context,
                         s32 bufferIndex);
    virtual void updateGPU() const;
    virtual void updateViewGPU(s32 viewIndex,
                               const agl::lght::LightPrePass::Context& context) const;
    virtual void draw(agl::DrawContext* drawContext, s32 viewIndex,
                      const agl::lght::LightPrePass::Context& context,
                      agl::lght::LightPrePass::CallbackArg& callbackArg) const;
    virtual void drawDebug(agl::DrawContext* drawContext, s32 viewIndex,
                           const agl::lght::LightPrePass::Context& context) const;
    virtual void drawDebugTest(agl::DrawContext* drawContext, s32 viewIndex,
                               const agl::lght::LightPrePass::Context& context) const;
    virtual s32 getLightType() const;
    virtual sead::SafeString getLabel() const;
    virtual void setValidNum(s32 num);
    virtual s32 getValidNum() const;
    virtual s32 getLightMax() const;
    virtual s32 getDrawLightNum(s32 viewIndex) const;
    virtual void enableLight(s32 index, bool enabled);
    virtual bool isLightEnabled(s32 index) const;
    virtual void setVisible(s32 index, s32 viewIndex, bool visible);
    virtual void setVisibleDirect(s32 index, u32 visible);
    virtual void setVisibleAll(s32 index, bool visible);
    virtual bool isVisible(s32 index, s32 viewIndex) const;
    virtual void genMessage(sead::hostio::Context* context);
    virtual void listenPropertyEvent(const sead::hostio::PropertyEvent* event);

    virtual void initPrepareImpl_(sead::Heap* heap);
    virtual void initImpl_(Light& light, sead::Heap* heap);
    virtual void initViewUboImpl_(agl::UniformBlock* ubo, sead::Heap* heap);
    virtual void destroyImpl_(Light& light);
    virtual void destroyFinishImpl_();
    virtual void calcPrepareImpl_();
    virtual void calcImpl_(Light& light);
    virtual bool calcViewImpl_(Light& light, s32 viewIndex,
                               const agl::lght::LightPrePass::Context& context);
    virtual void updateGpuPrepareImpl_() const;
    virtual void updateGpuImpl_(const Light& light) const;
    virtual void updateViewGpuPrepareImpl_(s32 viewIndex,
                                           const agl::lght::LightPrePass::Context& context) const;
    virtual void updateViewGpuImpl_(const Light& light, s32 viewIndex,
                                    const agl::lght::LightPrePass::Context& context) const;
    virtual void updateUBO_(const Light& light, s32 viewIndex,
                            const agl::lght::LightPrePass::Context& context) const;
    virtual void drawPrepareImpl_(s32 viewIndex, const agl::lght::LightPrePass::Context& context,
                                  agl::lght::LightPrePass::CallbackArg& callbackArg) const;
    virtual void drawImpl_(agl::DrawContext* drawContext, const Light& light, s32 viewIndex,
                           const agl::lght::LightPrePass::Context& context,
                           agl::lght::LightPrePass::CallbackArg& callbackArg) const;
    virtual void drawDebugImpl_(agl::DrawContext* drawContext, const Light& light, s32 viewIndex,
                                const agl::lght::LightPrePass::Context& context) const;
    virtual void drawDebugTestImpl_(agl::DrawContext* drawContext, const Light& light,
                                    s32 viewIndex,
                                    const agl::lght::LightPrePass::Context& context) const;
    virtual void genMessagePrepareImpl_(sead::hostio::Context* context);
    virtual void genMessageImpl_(sead::hostio::Context* context, Light& light, s32 index);
    virtual void listenPropertyEventPrepareImpl_(const sead::hostio::PropertyEvent* event);
    virtual void listenPropertyEventImpl_(const sead::hostio::PropertyEvent* event, Light& light,
                                          s32 index);

    struct Light {
        struct Ubo {
            u32 mFlag = 0;             // 0x00
            agl::UniformBlock mBlock;  // 0x08
        };
        KSYS_CHECK_SIZE_NX150(Ubo, 0x80);

        Ubo* getUbo(s32 viewIndex) {
            return static_cast<u32>(viewIndex) < mViewNum ? &mUbos[viewIndex] : mUbos;
        }
        const Ubo* getUbo(s32 viewIndex) const {
            return static_cast<u32>(viewIndex) < mViewNum ? &mUbos[viewIndex] : mUbos;
        }

        u16 mEnabled = 0;       // 0x00
        u32 mVisibleFlags = 0;  // 0x04
        u32 mViewNum = 0;       // 0x08
        Ubo* mUbos = nullptr;   // 0x10
    };
    KSYS_CHECK_SIZE_NX150(Light, 0x18);

private:
    u32* getDrawLightNumRef(s32 viewIndex) {
        return static_cast<u32>(viewIndex) < mViewNum ? &mDrawLightNum[viewIndex] : mDrawLightNum;
    }
    const u32* getDrawLightNumRef(s32 viewIndex) const {
        return static_cast<u32>(viewIndex) < mViewNum ? &mDrawLightNum[viewIndex] : mDrawLightNum;
    }

    Light* getLight(u32 index) { return index < mLightMax ? &mLights[index] : mLights; }
    const Light* getLight(u32 index) const { return index < mLightMax ? &mLights[index] : mLights; }

    agl::lght::LightPrePass* mLightPrePass;  // 0x08
    u32 mLightMax = 0;                       // 0x10
    Light* mLights = nullptr;                // 0x18
    u32 mValidNum;                           // 0x20
    u32 _24;                                 // 0x24 (not touched by any decompiled function)
    u32 mViewNum = 0;                        // 0x28
    u32* mDrawLightNum = nullptr;            // 0x30
};

}  // namespace ksys::gfx
