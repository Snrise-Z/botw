#pragma once

#include <heap/seadHeap.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace act {
class Actor;
}  // namespace act

namespace res {
class AS;
class ASResource;
}  // namespace res

namespace as {

/// Base class for the elements that make up an animation sequence.
class Element {
    SEAD_RTTI_BASE(Element)
public:
    /// Context passed to the element factories and constructors.
    struct InitArg {
        void* _0;           // 0x00
        sead::Heap* heap;   // 0x08
        res::AS* resource;  // 0x10
        act::Actor* actor;  // 0x18
    };

    Element();
    virtual ~Element() = default;

    virtual f32 m4();
    virtual void m5();
    virtual s32 m6();
    virtual bool m7();
    virtual bool m8(const InitArg& arg);
    virtual bool m9(const InitArg& arg, res::ASResource* resource, f32 value);
    virtual bool m10(const InitArg& arg, res::ASResource* resource, f32 value) = 0;
    virtual void m11(const InitArg& arg, res::ASResource* resource, f32 value);
    virtual void m12(const InitArg& arg, res::ASResource* resource, f32 value);
    virtual void m13(const InitArg& arg, res::ASResource* resource, f32 value);
    virtual void m14();
    virtual void m15(const InitArg& arg, res::ASResource* resource, f32 value);
    virtual void m16(const InitArg& arg, res::ASResource* resource, f32 value);
    virtual void m17();
    virtual f32 m18();
    virtual void m19(const InitArg& arg, res::ASResource* resource, f32 value);
    virtual void m20(const InitArg& arg, res::ASResource* resource, f32 value);
    virtual void m21(const InitArg& arg, res::ASResource* resource, f32 value);
    virtual void m22(const InitArg& arg, res::ASResource* resource);
    virtual s64 m23(const InitArg& arg, res::ASResource* resource);
    virtual void* m24(const InitArg& arg, res::ASResource* resource);
    virtual void* m25(const InitArg& arg, res::ASResource* resource);
    virtual void* m26(const InitArg& arg, res::ASResource* resource);
    virtual void* m27(const InitArg& arg, res::ASResource* resource);
    virtual void m28(const InitArg& arg, res::ASResource* resource, f32 value);
    virtual void m29(const InitArg& arg, res::ASResource* resource, f32 value);
    virtual s64 m30();
    virtual s64 m31(const InitArg& arg, res::ASResource* resource);
    virtual bool m32();
    virtual s64 m33();
    virtual void m34();
    virtual void m35(const InitArg& arg, res::ASResource* resource);
    virtual void m36();
    virtual bool m37();
};

// The parameter lists of these virtuals are provisional: only the order and the return types
// matter until the base classes are decompiled.

}  // namespace as
}  // namespace ksys
