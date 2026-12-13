#pragma once

#include <basis/seadTypes.h>
#include "aal/FxBase.h"
#include "aal/FxInitializeArg.h"
#include "aal/FxParamSetter.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class FxDelay : public FxBase {
public:
    SEAD_RTTI_OVERRIDE(FxDelay, FxBase)

    FxDelay();
    virtual ~FxDelay() = default;

    virtual void initialize(const FxInitializeArg& arg, const FxParamSetter& setter,
                            sead::Heap* heap);
    virtual void updateParam(const FxParamSetter& setter);

private:
    u8 _88[0x78];  // 0x88
};
static_assert(sizeof(FxDelay) == 0x100, "aal::FxDelay size mismatch");

}  // namespace aal
