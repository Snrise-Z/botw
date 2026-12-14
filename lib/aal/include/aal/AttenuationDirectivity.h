#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

#include "aal/FixedNamedObj.h"

namespace aal {

class AttenuationDirectivityReader;

/// The directivity (cone) parameters of an attenuation component.
class AttenuationDirectivity : public FixedNamedObj<32>, public sead::hostio::Node {
public:
    AttenuationDirectivity(const sead::SafeStringBase<char>& name);
    ~AttenuationDirectivity() override;

    void setupFromResourceReader(const AttenuationDirectivityReader& reader);

    f32 calcConeReduction(f32 param) const;
    f32 calcConeFilter(f32 param) const;

    f32 getInnerConeAngleRad() const;
    f32 getOuterConeAngleRad() const;

private:
    f32 mInnerConeAngle;  // 0x58
    f32 mOuterConeAngle;  // 0x5c
    f32 mOuterReduction;  // 0x60
    f32 mOuterFilter;     // 0x64
    u64 _68;              // 0x68
    u64 _70;              // 0x70
};
KSYS_CHECK_SIZE_NX150(AttenuationDirectivity, 0x78);

}  // namespace aal
