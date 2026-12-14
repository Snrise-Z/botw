#include "KingSystem/System/UI/euiControlBase.h"

#include "KingSystem/System/UI/euiLayoutEx.h"

namespace eui {

ControlBase::ControlBase() : m_Link(), mPaneData(nullptr), mLayout(nullptr) {}

ControlBase::~ControlBase() {}

const char* ControlBase::getClassName() const {
    return "ControlBase";
}

void ControlBase::Update(f32) {}

}  // namespace eui
