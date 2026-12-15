#pragma once

#include <basis/seadTypes.h>
#include <nn/util/util_IntrusiveList.h>
#include "KingSystem/Utils/Types.h"

// Declaration for the (not yet decompiled) nn::ui2d group type used by eui::LayoutEx.

namespace nn::ui2d {

class Pane;

class Group {
public:
    /// A pane entry in a group's pane list.
    class PaneNode : public nn::util::IntrusiveListBaseNode<PaneNode> {
    public:
        Pane* mPane;  // 0x10
    };

    using PaneList =
        nn::util::IntrusiveList<PaneNode, nn::util::IntrusiveListBaseNodeTraits<PaneNode>>;

    Group(const char* name);
    virtual ~Group();

    void AppendPane(Pane* pane);

    const char* GetName() const { return mName; }

    nn::util::IntrusiveListNode mListNode;  // 0x08
    PaneList mPaneList;                     // 0x18
    const char* mName;                      // 0x28
    u8 _30[8];                              // 0x30
};
KSYS_CHECK_SIZE_NX150(Group, 0x38);

}  // namespace nn::ui2d
