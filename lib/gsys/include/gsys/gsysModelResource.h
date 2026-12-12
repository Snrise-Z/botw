#pragma once

#include <basis/seadTypes.h>
#include <nn/g3d/g3d_ResFile.h>

#include <gsys/gsysG3dResModelEx.h>

namespace gsys {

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
