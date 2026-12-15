#include "Game/Actor/AI/aiCloseSmallAttack.h"

namespace uking::ai {

CloseSmallAttack::CloseSmallAttack(const InitArg& arg) : CloseSmallAttackBase(arg) {}

CloseSmallAttack::~CloseSmallAttack() = default;

const char* CloseSmallAttack::getStepActionName() const {
    return "ステップ";
}

const char* CloseSmallAttack::getSmallAttackActionName() const {
    return "小攻撃";
}

}  // namespace uking::ai
