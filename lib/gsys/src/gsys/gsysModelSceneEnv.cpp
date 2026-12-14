#include <gsys/gsysModelSceneEnv.h>

#include <codec/seadHashCRC32.h>
#include <prim/seadMemUtil.h>

namespace gsys {

void ModelSceneEnv::PartsSet::interpolate(const Parts*, const Parts*, f32) const {}

void ModelSceneEnv::PartsSet::preprocess() const {}

void ModelSceneEnv::PartsSet::postprocess() const {}

void ModelSceneEnv::PartsSet::prepareBinary() const {}

void ModelSceneEnv::PartsSet::releaseBinary() const {}

void ModelSceneEnv::PartsSet::setup(const Parts*, const sead::SafeString&) const {}

bool ModelSceneEnv::PartsSet::save(sead::BufferedSafeString*, const Parts*,
                                   const sead::SafeString&) const {
    return false;
}

ModelSceneEnv::PartsSet::~PartsSet() = default;

ModelSceneEnv::PartsSetUserBin::~PartsSetUserBin() = default;

void ModelSceneEnv::PartsSetUserBin::setExtension(const sead::SafeString& extension) {
    mExtension.copy(extension);
    mBinName.format("b%s", extension.cstr());
    mExtensionHash = sead::HashCRC32::calcStringHash(mExtension.cstr());
    mBinNameHash = sead::HashCRC32::calcStringHash(mBinName.cstr());
}

ModelSceneEnv::PartsSetUserStr::~PartsSetUserStr() = default;

}  // namespace gsys
