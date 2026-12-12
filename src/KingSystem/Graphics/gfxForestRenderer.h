#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace ksys::gfx {

class ForestRenderer {
public:
    void x_2();
    void x_3(const sead::SafeString& name, const sead::Vector3f& pos_a, const sead::Vector3f& pos_b,
             f32 distance);
    void x_4();
    void x_5();
    void x_6(const sead::SafeString& name, const sead::Vector3f& pos_a, const sead::Vector3f& pos_b,
             f32 distance, f32 arg);
    void x();

    s32 x_7(const sead::Vector3f& vec);

    s32 getState() const { return mState; }

private:
    u8 _0[0x54];  // 0x00
    s32 mState;   // 0x54
};

}  // namespace ksys::gfx
