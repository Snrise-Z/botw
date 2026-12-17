#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::chm {
class Object;
}

namespace uking::action {

class ElectricCableEnergized : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ElectricCableEnergized, ksys::act::ai::Action)
public:
    explicit ElectricCableEnergized(const InitArg& arg);
    ~ElectricCableEnergized() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// The two chemical objects of the cable that get energized.
    ksys::chm::Object* mChemical0{};  // 0x20
    ksys::chm::Object* mChemical1{};  // 0x28
};
KSYS_CHECK_SIZE_NX150(ElectricCableEnergized, 0x30);

}  // namespace uking::action
