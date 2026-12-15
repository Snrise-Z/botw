#include "gsys/gsysMaskedProjLight.h"

#include <detail/aglFileIOMgr.h>
#include <detail/aglPrivateResource.h>
#include <filedevice/seadFileDevice.h>
#include <g3d/aglNW4FToNN.h>
#include <g3d/aglTextureDataInitializerG3D.h>
#include <heap/seadHeap.h>
#include <nn/g3d/g3d_ResFile.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglLightPrePass.h"

namespace gsys {

// NON_MATCHING: semantically identical; the compiler chooses different registers to hold the 100
// and -100 degree parameter defaults and orders the address computation of the following label
// slightly differently, so a few instructions differ in scheduling and register choice only.
MaskedProjLight::MaskedProjLight()
    : mLightIndex(-1), mPosition(sead::Vector3f::zero, "Position", "位置", this),
      mDirection(sead::Vector3f::ex, "Direction", "向き", this),
      mUp(sead::Vector3f::ey, "Up", "Up", this),
      mProjectionMode(0, "ProjectionMode", "投影モード", this), mNear(0.1f, "Near", "Near", this),
      mFar(1000.0f, "Far", "Far", this), mFovy(1.0f, "Fovy", "Fovy (perspective)", this),
      mAspect(1.0f, "Aspect", "Aspect (perspective)", this),
      mTop(100.0f, "Top", "Top (ortho)", this), mBottom(-100.0f, "Bottom", "Bottom (ortho)", this),
      mLeft(-100.0f, "Left", "Left (ortho)", this), mRight(-100.0f, "Right", "Right (ortho)", this),
      mDiffuseColor(sead::Color4f::cWhite, "DiffuseColor", "ディフューズカラー", this),
      mSpecularColor(sead::Color4f::cBlack, "SpecularColor", "スペキュラカラー", this),
      mIntensity(1.0f, "Intensity", "Intensity", this),
      mDistDamp(1.0f, "DistDamp", "距離減衰", this),
      mIsEnableSpecular(true, "IsEnableSpecular", "スペキュラ", this),
      mIsSpecColIsDiffCol(true, "IsSpecColIsDiffCol", "スペキュラ色をディフューズ色と同じにする",
                          this),
      mIsEnableTexture(true, "IsEnableTexture", "テクスチャ投影", this), mTemporarySampler(nullptr),
      mIsTempTextureLoaded(false), mTempTextureFile(nullptr) {}

MaskedProjLight::~MaskedProjLight() = default;

// NON_MATCHING: semantically identical; only the stack slots chosen for the colour and vector
// temporaries and the ordering of the surrounding loads and multiplications differ. The function
// is a few bytes shorter than the original for that reason.
void MaskedProjLight::setToLightPrePassImpl_(agl::lght::LightPrePass* pre_pass, s32 index,
                                             f32 diffuse_scale, f32 specular_scale) {
    mLightIndex = index;

    sead::Color4f specular;
    const f32 diffuse_power = mIntensity.ref() * mDiffuseColor.ref().a;
    sead::Color4f diffuse =
        mDiffuseColor.ref() *
        sead::Color4f(diffuse_power, diffuse_power, diffuse_power, diffuse_power) * diffuse_scale;

    if (mIsEnableSpecular.ref()) {
        if (mIsSpecColIsDiffCol.ref()) {
            const f32 specular_power = mIntensity.ref() * mSpecularColor.ref().a * specular_scale;
            specular = mSpecularColor.ref() * sead::Color4f(specular_power, specular_power,
                                                            specular_power, specular_power);
        } else {
            specular = diffuse;
        }
    } else {
        specular = sead::Color4f::cBlack;
    }

    if (mProjectionMode.ref() == 1) {
        agl::TextureSampler* sampler = nullptr;
        if (mIsEnableTexture.ref()) {
            if (mIsTempTextureLoaded)
                sampler = &mTextureSampler;
            else
                sampler = mTemporarySampler;
        }
        sead::Vector2f texture_scale(1.0f, 1.0f);
        pre_pass->setProjLight_Ortho(
            mLightIndex, mPosition.ref(), mDirection.ref(), mUp.ref(), diffuse, mNear.ref(),
            mFar.ref(), mTop.ref(), mBottom.ref(), mLeft.ref(), mRight.ref(), mDistDamp.ref(),
            mIsEnableSpecular.ref(), specular, sampler, false, sead::Vector2f::zero, texture_scale);
    } else if (mProjectionMode.ref() == 0) {
        agl::TextureSampler* sampler = nullptr;
        if (mIsEnableTexture.ref()) {
            if (mIsTempTextureLoaded)
                sampler = &mTextureSampler;
            else
                sampler = mTemporarySampler;
        }
        sead::Vector2f texture_scale(1.0f, 1.0f);
        pre_pass->setProjLight(mLightIndex, mPosition.ref(), mDirection.ref(), mUp.ref(), diffuse,
                               mNear.ref(), mFar.ref(), mFovy.ref(), mAspect.ref(), mDistDamp.ref(),
                               mIsEnableSpecular.ref(), specular, sampler, false,
                               sead::Vector2f::zero, texture_scale);
    }

    pre_pass->setProjLightShadowType(mLightIndex,
                                     mIsEnablePCF.ref() ?
                                         agl::lght::LightPrePass::ShadowType::PCF :
                                         agl::lght::LightPrePass::ShadowType::Normal,
                                     0.5f);
}

void MaskedProjLight::getLightInfo_(agl::lght::LightPrePass* pre_pass,
                                    agl::lght::LightPrePass::LightInfo* info) const {
    pre_pass->getProjLightInfo(mLightIndex, info);
}

void MaskedProjLight::setShadowMapImpl_(s32 index, agl::lght::LightPrePass* pre_pass,
                                        const agl::TextureSampler* sampler,
                                        const sead::Matrix44f& mtx) const {
    pre_pass->setProjLightShadowMap(mLightIndex, index, sampler, mtx, true);
}

void MaskedProjLight::drawDebugImpl_(agl::DrawContext*, const sead::Matrix34f&,
                                     const sead::Matrix44f&, s32) const {}

// A missing declaration for agl::utl::ParameterBase::genMessageParameter (it is hidden behind
// SEAD_DEBUG, which this build does not define) blocks this function for now; it is postponed.
#if 0
void MaskedProjLight::genMessageMaskedLight(sead::hostio::Context* context) {
    mIsEnableSpecular.genMessageParameter(context, mIsEnableSpecular.getMeta());
    mIsEnableTexture.genMessageParameter(context, mIsEnableTexture.getMeta());
    mPosition.genMessageParameter(context, mPosition.getMeta());
    mDirection.genMessageParameter(context, mDirection.getMeta());
    mUp.genMessageParameter(context, mUp.getMeta());
    mDiffuseColor.genMessageParameter(context, mDiffuseColor.getMeta());
    mSpecularColor.genMessageParameter(context, mSpecularColor.getMeta());
    mIsSpecColIsDiffCol.genMessageParameter(context, mIsSpecColIsDiffCol.getMeta());
    mIntensity.genMessageParameter(context, "Min=0");
    mNear.genMessageParameter(context, mNear.getMeta());
    mFar.genMessageParameter(context, mFar.getMeta());
    mDistDamp.genMessageParameter(context, "Min=0");

    if (mProjectionMode.ref() == 0) {
        mFovy.genMessageParameter(context, "Min=0.01, Max=3.14");
        mAspect.genMessageParameter(context, "Min=0.01");
    } else if (mProjectionMode.ref() == 1) {
        mTop.genMessageParameter(context, "Min=0.01");
        mBottom.genMessageParameter(context, "Max=-0.01");
        mRight.genMessageParameter(context, "Min=0.01");
        mLeft.genMessageParameter(context, "Max=-0.01");
    }
}
#endif

// Postponed: event->id handling is fine, but the else branch calls loadTempTextureFromFile,
// which is blocked by the missing agl::detail::FileIOMgr::getFileDevice() declaration.
#if 0
void MaskedProjLight::listenPropertyEventMaskedLight(sead::hostio::Reflexible*,
                                                     const sead::hostio::PropertyEvent* event) {
    if (event->mProperty == reinterpret_cast<void*>(1001)) {
        mIsTempTextureLoaded = false;
    } else if (event->mProperty == reinterpret_cast<void*>(1000)) {
        loadTempTextureFromFile();
    }
}

// Postponed: needs agl::detail::FileIOMgr::getFileDevice(); mFileDevice is private in lib/agl.
bool MaskedProjLight::loadTempTextureFromFile() {
    sead::Heap* heap = agl::detail::PrivateResource::instance()->getDebugHeap();

    sead::SafeString path = sead::SafeString::cEmptyString;
    if (!agl::detail::FileIOMgr::instance()->showDialog(
            reinterpret_cast<sead::hostio::FileInfo*>(&path), "Open", "ftxb", "ftxb", ""))
        return false;

    sead::HeapSafeString command(heap, path, 8);
    command.appendWithFormat(
        "File = %AGL_ROOT%/tools/bat/convertTempTexture.bat, NoWindow = True, WindowStyle = "
        "Hidden, WaitEnd = True, Arg = %AGL_ROOT%/tools/temporary/temp_proj_light.bfres %s, Dir "
        "= %s",
        path.cstr(), "%AGL_ROOT%/tools/temporary/");

    sead::FileDevice::LoadArg load_arg;
    load_arg.path = "%AGL_ROOT%/tools/temporary/temp_proj_light.bfres";
    load_arg.heap = heap;
    load_arg.alignment = 0x2000;

    u8* file = agl::detail::FileIOMgr::instance()->mFileDevice->tryLoad(load_arg);
    if (!file)
        return false;

    if (mTempTextureFile)
        delete mTempTextureFile;
    mTempTextureFile = file;
    mIsTempTextureLoaded = true;

    nn::g3d::ResFile* res_file = nn::g3d::ResFile::ResCast(file);
    agl::g3d::ResFile::Setup(res_file);
    agl::g3d::TextureDataInitializerG3D::initialize(
        &mTextureData, agl::g3d::ResFile::GetTexture(res_file, 0));
    mTextureSampler.applyTextureData(mTextureData);
    return true;
}
#endif

s32 MaskedProjLight::getTypeID() const {
    return sTypeInfo->id;
}

}  // namespace gsys
