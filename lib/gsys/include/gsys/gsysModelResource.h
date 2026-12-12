#pragma once

#include <basis/seadTypes.h>
#include <nn/g3d/g3d_ResFile.h>

namespace gsys {

/// A model resource extension that wraps a single model from a .bfres file.
class G3dResModelEx {
public:
    /// Returns the name of the wrapped model. The name in the file is prefixed with a two byte
    /// length, so the prefix is skipped.
    const char* getName() const {
        return *reinterpret_cast<const char* const*>(reinterpret_cast<const u8*>(mResModel) +
                                                     0x10) +
               2;
    }

private:
    u8 _0[0x10];
    nn::g3d::ResModel* mResModel;  // 0x10
};

/// A container for the models loaded from a .bfres file.
class ModelResource {
public:
    nn::g3d::ResFile* getResFile() const { return mResFile; }

    G3dResModelEx* getG3dResModelEx(int index) const;

    int getModelCount() const { return mResFile->mModelCount; }

private:
    u8 _0[0x38];
    nn::g3d::ResFile* mResFile;  // 0x38
    G3dResModelEx* mModels;      // 0x40
};

}  // namespace gsys
