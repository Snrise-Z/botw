#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

class SeadController;

class Controller : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(Controller)

public:
    Controller() = default;
    virtual ~Controller();

    // Name comes from the function list; the purpose is not clear yet.
    void __auto0(s64 value, bool enabled);

    void addSeadController(SeadController* controller);
    void removeSeadController(SeadController* controller);

private:
    // The component classes below are only modelled so that the default constructor of Controller
    // (inlined into createInstance) is reproduced. Their own constructors live elsewhere.
    class ComponentA {
    public:
        ComponentA();
        virtual ~ComponentA() = default;

    private:
        u8 _8[0x58 - 8];
    };

    class ComponentB {
    public:
        ComponentB();
        virtual ~ComponentB() = default;

    private:
        u8 _8[0x10 - 8];
    };

    class ComponentBase {
    public:
        virtual ~ComponentBase() = default;

    private:
        u32 _8 = 0;
    };

    class ComponentC : public ComponentBase, public sead::ListImpl {
    public:
        ComponentC() = default;
        ~ComponentC() override = default;

    private:
        u32 _24 = 0xffffffff;  // 0x24
    };

    void* _28 = nullptr;        // 0x28
    u32 _30 = 0;                // 0x30
    ComponentA mComponentA;     // 0x38
    ComponentB mComponentB;     // 0x90
    ComponentC mComponentC;     // 0xa0
    sead::CriticalSection mCS;  // 0xc8
    void* _108 = nullptr;       // 0x108
    void* _110 = nullptr;       // 0x110
    f32 _118 = 150.0f;          // 0x118
    f32 _11c = 15.0f;           // 0x11c
    f32 _120 = 270.0f;          // 0x120
    u32 _124 = 0;               // 0x124
    f32 _128 = 31.0f;           // 0x128
    u32 _12c = 2;               // 0x12c
    u16 _130 = 0;               // 0x130
    u8 _132 = 0;                // 0x132
    u8 _133 = 1;                // 0x133
    u8 _134 = 1;                // 0x134
    u8 _135 = 1;                // 0x135
    u32 _138 = 0;               // 0x138
};
KSYS_CHECK_SIZE_NX150(Controller, 0x140);

}  // namespace ksys::frm
