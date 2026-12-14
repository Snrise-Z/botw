#include "KingSystem/System/UI/euiControlCreator.h"

#include <cstring>
#include <new>

#include "KingSystem/System/UI/euiBoxCursorControl.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiCheckButton.h"
#include "KingSystem/System/UI/euiCheckKeepButton.h"
#include "KingSystem/System/UI/euiDecisionButton.h"
#include "KingSystem/System/UI/euiDragButton.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiNormalButton.h"
#include "KingSystem/System/UI/euiSelectButton.h"
#include "KingSystem/System/UI/euiTraceGaugeControl.h"
#include "KingSystem/System/UI/euiTwoTouchCheckKeepButton.h"
#include "KingSystem/System/UI/euiUniteButton.h"

namespace eui {

namespace {

/// Allocates a block of memory in the layout's memory pool. The SDK header declares
/// nn::ui2d::Layout::AllocateMemory as returning void, but it returns the allocated memory.
void* allocateLayoutMemory(size_t size, size_t alignment) {
    typedef void (*AllocateDeclared)(size_t, size_t);
    typedef void* (*AllocateFunction)(size_t, size_t);
    AllocateFunction allocate = reinterpret_cast<AllocateFunction>(
        static_cast<AllocateDeclared>(&nn::ui2d::Layout::AllocateMemory));
    return allocate(size, alignment);
}

/// Allocates a control of the given type in the layout's memory and constructs it in place.
/// Returns null when the allocation fails.
template <typename T>
T* createControl() {
    void* memory = allocateLayoutMemory(sizeof(T), 4);
    if (memory == nullptr)
        return nullptr;
    return new (memory) T;
}

/// Same as createControl, but the caller keeps the (possibly null) pointer, which lets it run
/// its initialize step unconditionally like the original does.
template <typename T>
T* createControlShared() {
    T* control = static_cast<T*>(allocateLayoutMemory(sizeof(T), 4));
    if (control != nullptr)
        control = new (control) T;
    return control;
}

}  // namespace

ControlCreator::ControlCreator(ButtonGroup* button_group, ControlList* control_list,
                               ControlList* anim_control_list)
    : mButtonGroup(button_group), mControlList(control_list), mAnimControlList(anim_control_list) {}

ControlCreator::~ControlCreator() {}

ControlBase* ControlCreator::CreateControl(nn::gfx::Device*, nn::ui2d::Layout* layout,
                                           const nn::ui2d::ControlSrc& src) {
    return CreateControlImpl_(src, layout);
}

// NON_MATCHING: the compiler duplicates the initialize call of the BoxCursor and TraceGauge
// branches into their allocation-failure paths instead of branching to the shared call.
ControlBase* ControlCreator::CreateControlImpl_(const nn::ui2d::ControlSrc& src,
                                                nn::ui2d::Layout* layout) {
    AnimButton* button = nullptr;

    if (strcmp("NormalButton", src.mName) == 0) {
        button = createControl<NormalButton>();
    } else if (strcmp("DecisionButton", src.mName) == 0) {
        button = createControl<DecisionButton>();
    } else if (strcmp("SelectButton", src.mName) == 0) {
        button = createControl<SelectButton>();
    } else if (strcmp("CheckButton", src.mName) == 0) {
        button = createControl<CheckButton>();
    } else if (strcmp("DragButton", src.mName) == 0) {
        button = createControl<DragButton>();
    } else if (strcmp("CheckKeepButton", src.mName) == 0) {
        button = createControl<CheckKeepButton>();
    } else if (strcmp("TwoTouchCheckKeepButton", src.mName) == 0) {
        button = createControl<TwoTouchCheckKeepButton>();
    } else if (strcmp("UniteButton", src.mName) == 0) {
        button = createControl<UniteButton>();
    } else if (strcmp("BoxCursor", src.mName) == 0) {
        BoxCursorControl* control = createControlShared<BoxCursorControl>();
        control->initialize(src, static_cast<LayoutEx*>(layout));
        if (control != nullptr)
            mControlList->push_back(*control);
        return control;
    } else if (strcmp("TraceGauge", src.mName) == 0) {
        TraceGaugeControl* control = createControlShared<TraceGaugeControl>();
        control->initialize(src, static_cast<LayoutEx*>(layout));
        if (control != nullptr)
            mControlList->push_back(*control);
        return control;
    } else {
        return nullptr;
    }

    button->Build(src, static_cast<LayoutEx*>(layout));
    if (button != nullptr)
        InsertButtonToButtonGroup_(button);
    return button;
}

// NON_MATCHING: nn::util::IntrusiveList's reverse-iterator helpers are out of line in this
// repository, so the backward walk is compiled as calls instead of the original inline node
// walk, and the insert is not duplicated for the individual exit paths.
void ControlCreator::InsertButtonToButtonGroup_(AnimButton* button) {
    ControlList& buttons = mButtonGroup->mButtons;
    auto it = buttons.rbegin();
    while (it != buttons.rend()) {
        AnimButton* existing = static_cast<AnimButton*>(&*it);
        if (existing->getLayout()->mParentLayout != button->getLayout())
            break;
        ++it;
    }
    buttons.insert(it.base(), *button);
}

}  // namespace eui
