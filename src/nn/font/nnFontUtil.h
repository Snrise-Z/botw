#pragma once

#include <nn/font/font_Util.h>

// The nnware font_Util.h only declares nn::font::detail::RuntimeTypeInfo; the helper template
// used to test an object's runtime type information is missing, so it is provided here with the
// same semantics as the original implementation.

namespace nn::font {

/// Returns true if the object's runtime type information derives from DerivedType.
///
/// The original helper is an out-of-line function; keeping it out of line stops the compiler
/// from inlining the runtime type information lookup at every call site.
///
// NON_MATCHING: the compiler keeps the lookup of the target type information in a separate
// out-of-line function rather than folding it into this helper, so the guard for the type
// information's static object is arranged differently.
template <typename DerivedType, typename Type>
__attribute__((noinline)) bool IsDerivedFrom(const Type* obj) {
    if (obj == nullptr)
        return false;

    const detail::RuntimeTypeInfo* typeInfo = DerivedType::GetRuntimeTypeInfoStatic();
    for (const detail::RuntimeTypeInfo* current = obj->GetRuntimeTypeInfo(); current != nullptr;
         current = current->m_ParentTypeInfo) {
        if (current == typeInfo)
            return true;
    }

    return false;
}

}  // namespace nn::font
