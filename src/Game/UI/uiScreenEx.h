#pragma once

#include "KingSystem/System/UI/uiScreenBaseEx.h"

namespace sead {
class Heap;
template <typename T>
class SafeStringBase;
}  // namespace sead

namespace nn::ui2d {
class Pane;
}

namespace eui {
class LayoutEx;
class PartsEx;
}  // namespace eui

namespace uking::ui {

/// Base class of the game's UI screens. Not decompiled yet; only declared here so that the
/// screens can derive from it.
class ScreenEx : public ksys::ui::ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenEx, ksys::ui::ScreenBaseEx)

public:
    ScreenEx();
    ~ScreenEx() override;

    // The remaining virtual functions of ScreenEx have not been decompiled yet. They are only
    // declared so that the vtable layout -- and therefore the offsets of the secondary vtables
    // that the compiler-generated constructors reference -- matches the original.
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void setLayoutVisible(bool visible);
    virtual void m10();
    virtual void m11();
    virtual void onInitBeforeStageGen();
    virtual void m13();
    virtual void m14();
    virtual void onReloadFromGameData();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void onPlayerReset();
    virtual void m21();
    virtual void initializeImpl(sead::Heap* heap);
    virtual void onUpdate();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void onOpenStart();
    virtual void onOpenEnd();
    virtual void m29();
    virtual void onCloseEnd();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void m39();
    virtual void m40();
    virtual void m41();
    virtual void m42();
    virtual void m43();
    virtual void m44();
    virtual void m45();
    virtual void m46();
    virtual void m47();
    virtual void m48();
    virtual void m49();
    virtual void m50();
    virtual void m51();
    virtual void m52();
    virtual void m53();
    virtual void m54();
    virtual void m55();
    virtual void m56();
    virtual void m57();
    virtual void m58();
    virtual void m59();
    virtual void m60();
    virtual void m61();
    virtual void m62();
    virtual void m63();
    virtual void m64();
    virtual void m65();
    virtual void m66();
    virtual void m67();
    virtual void m68();
    virtual void m69();
    virtual void m70();
    virtual void m71();
    virtual void m72();
    virtual void m73();
    virtual void m74();
    virtual void m75();
    virtual void m76();
    virtual void m77();
    virtual void m78();
    virtual void m79();
    virtual void m80();
    virtual void m81();
    virtual void m82();

    /// Looks up the pane with the given path in the screen's layout and returns it cast to the
    /// requested type. @a out, if not null, receives the parent parts pane.
    nn::ui2d::Pane* findPartsPaneByPath(const sead::SafeStringBase<char>& path,
                                        nn::ui2d::Pane** out);

    /// Creates a parts layout of the given type from @a parts and adds it to this screen.
    eui::LayoutEx* createPartsLayout(sead::Heap* heap, s32 type, eui::LayoutEx* layout,
                                     const sead::SafeStringBase<char>& name, eui::PartsEx* parts,
                                     bool clone_buttons, bool clone_trace_gauge);

private:
    // The fields have not been decompiled yet. The class ends with a 400-entry pointer buffer
    // (used by an array) that reaches 0x3610, which is where the derived screens' fields start.
    u8 _300[0x3610 - 0x300];
};
KSYS_CHECK_SIZE_NX150(ScreenEx, 0x3610);

}  // namespace uking::ui
