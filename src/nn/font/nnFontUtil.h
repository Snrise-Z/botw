#pragma once

#include <nn/font/font_Util.h>

// The nnware font_Util.h only declares nn::font::detail::RuntimeTypeInfo; the helper template
// used to test an object's runtime type information is missing, so it is provided here with the
// same semantics as the original implementation.

namespace nn::font {

/// Returns true if the object's runtime type information derives from DerivedType.
template <typename DerivedType, typename Type>
inline bool IsDerivedFrom(const Type* obj) {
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
