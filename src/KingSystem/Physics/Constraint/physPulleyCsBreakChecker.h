#pragma once

#include "KingSystem/Physics/Constraint/physRangeLimitChecker.h"

namespace ksys::phys {

/// Checks whether a pulley constraint should break.
class PulleyCsBreakChecker : public RangeLimitChecker {
    SEAD_RTTI_OVERRIDE(PulleyCsBreakChecker, RangeLimitChecker)
public:
    ~PulleyCsBreakChecker() override;
};

}  // namespace ksys::phys
