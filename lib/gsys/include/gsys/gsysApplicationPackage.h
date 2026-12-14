#pragma once

#include <container/seadBuffer.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include <resource/seadArchiveRes.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysApplicationPackageInfo.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelShaderHolder.h"
#include "gsys/gsysParticleConfig.h"

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResShadingModel;
}  // namespace nn::g3d

namespace gsys {

/// The application package that provides the model scene configuration, shaders and the
/// particle configuration.
class ApplicationPackage : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ApplicationPackage)
public:
    ApplicationPackage();
    virtual ~ApplicationPackage();

    void initialize(sead::Heap* heap, sead::Heap* hio_heap);
    void setApplicationPackage(sead::ArchiveRes* res, sead::Heap* heap, sead::Heap* hio_heap);
    void setSystemModelShader(sead::ArchiveRes* res);

    nn::g3d::ResShadingModel* searchModelShader(const sead::SafeString& model,
                                                const sead::SafeString& material) const;
    nn::g3d::ResShadingModel* getInvalidModelShader() const;
    ParticleConfig* getParticleConfig() const;
    void searchAglShaderFile(void** sharcb, void** sharc, const sead::SafeString& name);
    void setupModelSceneConfig(const sead::SafeString& name);

    class Package : public sead::hostio::Node, public ApplicationPackageInfo {
    public:
        void initialize(sead::ArchiveRes* res, sead::ArchiveRes* minimum_res, sead::Heap* heap,
                        sead::Heap* hio_heap);
        void searchAglShaderFile(void** sharcb, void** sharc, const sead::SafeString& name);
        ~Package() override;

    private:
        struct AglShaderFile {
            void* sharc;   // 0x00
            void* sharcb;  // 0x08
        };

        ModelSceneConfigList mModelSceneConfigList;   // 0x4e0
        ModelShaderHolder mModelShaderHolder;         // 0x54648
        ParticleConfig mParticleConfig;               // 0x54668
        sead::Buffer<AglShaderFile> mAglShaderFiles;  // 0x54d20
    };

private:
    Package* mpPackage;                            // 0x28
    sead::ArchiveRes* mpSystemModelShaderArchive;  // 0x30
};

KSYS_CHECK_SIZE_NX150(ApplicationPackage, 0x38);
KSYS_CHECK_SIZE_NX150(ApplicationPackage::Package, 0x54d30);

}  // namespace gsys
