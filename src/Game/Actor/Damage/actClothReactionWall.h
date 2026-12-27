#pragma once

#include "Game/Actor/Damage/actClothReactionSubUnit.h"

namespace uking::act {

class ClothReactionWall : public ClothReactionSubUnit {
public:
    void deactivate() override;
    ~ClothReactionWall() override;
    void resetBone() override;
    void calc() override;

private:
    /* 0xe0 */ sead::Vector3f mCurrentPos{0.0f, -1.0f, 0.0f};
    /* 0xec */ f32 mMoveSpeed = 10.0f;
    /* 0xf0 */ bool mHasContact = false;
    /* 0xf4 */ f32 mContactOffset = 0.0f;
};
KSYS_CHECK_SIZE_NX150(ClothReactionWall, 0xf8);

}  // namespace uking::act
