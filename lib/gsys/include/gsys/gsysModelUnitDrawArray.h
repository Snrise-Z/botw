#pragma once

#include <hostio/seadHostIONode.h>

namespace gsys {

// TODO
class ModelUnitDrawArray : public sead::hostio::Node {
public:
    struct CreateArg {
        CreateArg();

        u32 mNumDrawUnits;          // 0x0
        bool mCreateDrawObjs;       // 0x4
        bool mCreateLocalLightMap;  // 0x5
    };

    ModelUnitDrawArray();
    virtual ~ModelUnitDrawArray();

    void setSize(int size);
    int getSize() const { return mSize; }

private:
    friend class EffectModelDrawUnit;

    u8 _08[0x8];  // 0x08

public:
    /// The buffer of per-instance draw units that is currently bound.
    void* mDrawData;  // 0x10
    /// The number of draw units in the buffer.
    s32 mNumDrawUnits;  // 0x18

private:
    s32 mSize;  // 0x1c
};

}  // namespace gsys
