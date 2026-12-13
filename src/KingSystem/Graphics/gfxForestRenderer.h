#pragma once

#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {
class ModelScene;
}

namespace ksys::gfx {

class ForestRenderer : public sead::hostio::Node {
public:
    ForestRenderer();
    virtual ~ForestRenderer();

    void init(sead::Heap* heap, gsys::ModelScene* scene);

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
    u8 _0[0x54 - sizeof(sead::hostio::Node)];
    s32 mState;  // 0x54
    u8 _58[0x238 - 0x58];
};
KSYS_CHECK_SIZE_NX150(ForestRenderer, 0x238);

}  // namespace ksys::gfx
