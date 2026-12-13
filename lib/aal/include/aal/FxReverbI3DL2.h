#pragma once

#include <basis/seadTypes.h>
#include "aal/FxBase.h"
#include "aal/FxInitializeArg.h"
#include "aal/FxParamSetter.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class FxReverbI3DL2 : public FxBase {
public:
    SEAD_RTTI_OVERRIDE(FxReverbI3DL2, FxBase)

    FxReverbI3DL2();
    virtual ~FxReverbI3DL2() = default;

    virtual void initialize(const FxInitializeArg& arg, const FxParamSetter& setter,
                            sead::Heap* heap);
    virtual void updateParam(const FxParamSetter& setter);

private:
    u8 _88[0x100];  // 0x88
};
static_assert(sizeof(FxReverbI3DL2) == 0x188, "aal::FxReverbI3DL2 size mismatch");

}  // namespace aal
