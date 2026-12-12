#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/ArcResourceMgrEui.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
namespace res {
class Handle;
}
namespace ui {

class ArcResourceMgr;

class ArcResource : public eui::ArcResourceMgr::ArcResource {
public:
    ArcResource(eui::ArcResourceMgr* mgr, const sead::SafeString& name, u8* data,
                res::Handle* handle)
        : eui::ArcResourceMgr::ArcResource(mgr, name, data) {
        mHandle = handle;
    }

    void init(ArcResourceMgr* mgr, const sead::SafeString& name, u8* data, res::Handle* handle);

    res::Handle* mHandle;  // 0xa0
};
KSYS_CHECK_SIZE_NX150(ArcResource, 0xA8);

}  // namespace ui
}  // namespace ksys
