#pragma once

#include <nn/font/font_Util.h>

#include <type_traits>

namespace nn::ui2d {

/// If obj is an instance of the class pointed to by the type T (or a class derived from it),
/// returns obj cast to T. Otherwise returns nullptr.
template <typename T, typename Base>
T DynamicCast(Base* obj) {
    using ClassType = typename std::remove_pointer<T>::type;

    const nn::font::detail::RuntimeTypeInfo* target_type_info =
        ClassType::GetRuntimeTypeInfoStatic();
    if (obj == nullptr)
        return nullptr;

    for (const nn::font::detail::RuntimeTypeInfo* type_info = obj->GetRuntimeTypeInfo();
         type_info != nullptr; type_info = type_info->m_ParentTypeInfo) {
        if (type_info == target_type_info)
            return static_cast<T>(obj);
    }

    return nullptr;
}

}  // namespace nn::ui2d
