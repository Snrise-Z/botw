#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/ArcResource.h"
#include "KingSystem/System/UI/ArcResourceMgrEui.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::ui {

class ArcResourceMgr : public eui::ArcResourceMgr {
public:
    ArcResourceMgr();
    ~ArcResourceMgr() override;

    void loadArchive(sead::Heap* heap, const sead::SafeString& path) override;

    using eui::ArcResourceMgr::findArcResource;
    virtual void findArcResource(const sead::SafeString& name) const;
};
KSYS_CHECK_SIZE_NX150(ArcResourceMgr, 0x20);

}  // namespace ksys::ui
