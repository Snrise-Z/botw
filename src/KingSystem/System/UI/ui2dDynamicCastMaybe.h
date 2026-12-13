#pragma once

#include <nn/font/font_Util.h>
#include <type_traits>

namespace nn::ui2d {

/// If obj is an instance of the class pointed to by the type T (or a class derived from it),
/// returns obj cast to T. Otherwise returns nullptr.
template <typename T, typename Base>
T DynamicCastMaybe(Base* obj) {
    using ClassType = typename std::remove_pointer<T>::type;

    const auto* targetTypeInfo = ClassType::GetRuntimeTypeInfoStatic();
    if (obj == nullptr)
        return nullptr;

    for (const auto* typeInfo = obj->GetRuntimeTypeInfo(); typeInfo != nullptr;
         typeInfo = typeInfo->m_ParentTypeInfo) {
        if (typeInfo == targetTypeInfo)
            return static_cast<T>(obj);
    }

    return nullptr;
}

}  // namespace nn::ui2d
