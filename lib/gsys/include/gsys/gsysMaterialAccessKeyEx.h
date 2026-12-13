#pragma once

#include "gsys/gsysMaterialAccessKey.h"
#include "gsys/gsysModelAccessKey.h"

namespace gsys {

class MaterialAccessKeyEx : public IModelAccesssHandle {
public:
    // NON_MATCHING: the compiler orders the invalid-key reset and the vtable stores differently.
    MaterialAccessKeyEx();
    ~MaterialAccessKeyEx() override;

    using IModelAccesssHandle::search;
    bool search(const Model* p_model, const MaterialAccessKey& key);

    bool isValid() const { return mKey.isValid(); }

    MaterialAccessKey& getKey() { return mKey; }
    const MaterialAccessKey& getKey() const { return mKey; }

protected:
    bool searchImpl_() override;
    void removeImpl_() override;

    MaterialAccessKey mKey;
};

}  // namespace gsys
