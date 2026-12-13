#pragma once

#include <basis/seadTypes.h>

namespace gsys {

class ModelResource;

class ModelCubeMapDrawer {
public:
    class CreateArg {
    public:
        CreateArg();
        virtual ~CreateArg();

        ModelResource* mModelResource;  // 0x8
        u32 mMaxModelNum;               // 0x10
        u32 mMaxRenderUnitNum;          // 0x14
    };

    // TODO: the rest of this class has not been decompiled yet.
};

}  // namespace gsys
