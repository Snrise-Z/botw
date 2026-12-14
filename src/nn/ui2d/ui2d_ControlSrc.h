#pragma once

namespace nn::ui2d {

class ResExtUserData;

/// The control source data that a control is built from. Only the lookups the decompiled code
/// needs are declared here; the methods are provided by the original library.
class ControlSrc {
public:
    /// Name of the control that this source describes.
    const char* mName;  // 0x00

    const ResExtUserData* FindExtUserDataByName(const char* name) const;
    const char* FindFunctionalAnimName(const char* name) const;
    const char* FindFunctionalPaneName(const char* name) const;
};

}  // namespace nn::ui2d
