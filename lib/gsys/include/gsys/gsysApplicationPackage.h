#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <heap/seadDisposer.h>
#include <heap/seadHeap.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include <resource/seadArchiveRes.h>

#include <gsys/gsysApplicationPackageInfo.h>
#include <gsys/gsysModelSceneConfig.h>
#include <gsys/gsysModelShaderHolder.h>
#include <gsys/gsysParticleConfig.h>

namespace nn::g3d {
class ResShaderProgram;
}

namespace gsys {

/// The application package holds all the shared resources of the rendering system (shaders,
/// scene configuration and particle configuration).
class ApplicationPackage : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ApplicationPackage)

public:
    /// A loaded application package. The contained resources are looked up by name.
    class Package : public sead::hostio::Node, public ApplicationPackageInfo {
    public:
        /// A pair of agl shader files loaded from the package.
        struct AglShaderResource {
            const void* mSharc;   // 0x0
            const void* mSharcb;  // 0x8
        };

        Package() = default;
        virtual ~Package();

        void initialize(sead::ArchiveRes* res, sead::ArchiveRes* system_res, sead::Heap* heap,
                        sead::Heap* heap2);
        void searchAglShaderFile(void** sharc, void** sharcb, const sead::SafeString& name);

        /* 0x0004e0 */ ModelSceneConfigList mModelSceneConfigList;
        /* 0x054648 */ ModelShaderHolder mModelShaderHolder;
        /* 0x054668 */ ParticleConfig mParticleConfig;
        /* 0x054d20 */ sead::Buffer<AglShaderResource> mAglShaderResources;
    };
    static_assert(sizeof(Package) == 0x54d30, "Package size mismatch");

    ApplicationPackage() = default;
    virtual ~ApplicationPackage();

    void initialize(sead::Heap* heap, sead::Heap* hio_heap);
    void setApplicationPackage(sead::ArchiveRes* res, sead::Heap* heap, sead::Heap* heap2);

    nn::g3d::ResShaderProgram* searchModelShader(const sead::SafeString& shading_model_name,
                                                 const sead::SafeString& static_option_name) const;
    nn::g3d::ResShaderProgram* getInvalidModelShader() const;
    ParticleConfig* getParticleConfig() const;
    void searchAglShaderFile(void** sharc, void** sharcb, const sead::SafeString& name);
    void setSystemModelShader(sead::ArchiveRes* res);
    const ModelSceneConfig& setupModelSceneConfig(const sead::SafeString& config_name);

private:
    /* 0x28 */ Package* mPackage{};
    /* 0x30 */ sead::ArchiveRes* mSystemModelShader{};
};

static_assert(offsetof(ApplicationPackage::Package, mModelSceneConfigList) == 0x4e0,
              "Package::mModelSceneConfigList offset mismatch");
static_assert(offsetof(ApplicationPackage::Package, mModelShaderHolder) == 0x54648,
              "Package::mModelShaderHolder offset mismatch");
static_assert(offsetof(ApplicationPackage::Package, mParticleConfig) == 0x54668,
              "Package::mParticleConfig offset mismatch");
static_assert(offsetof(ApplicationPackage::Package, mAglShaderResources) == 0x54d20,
              "Package::mAglShaderResources offset mismatch");

}  // namespace gsys
