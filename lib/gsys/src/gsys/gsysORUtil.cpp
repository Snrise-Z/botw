#include "gsys/gsysORUtil.h"

#include <heap/seadHeap.h>
#include <hostio/seadHostIONode.h>

namespace gsys::ORUtil {

static const char* const sIconName[] = {
    "3Dモデルシーン",
    "agl",
    "ＧＰＵモニタ",
    "GSYS",
    "HDR",
    "Lunch",
    "アンチエイリアス",
    "エフェクト",
    "エリア環境",
    "カラコレ",
    "キューブマップマネージャ",
    "コンフィグ",
    "シーン",
    "シーン設定",
    "シーン設定_OFF",
    "シーン設定_ON",
    "シャドウ",
    "スナップショット",
    "ツール",
    "フォグ",
    "ブルーム",
    "フレームバッファ",
    "ベイクエディタ(メガネ)",
    "ポストエフェクト",
    "マテリアルエディタ",
    "ライト(アンビエント)",
    "ライト(スポット)",
    "ライト(ディレクショナル)",
    "ライト(ポイントライト)",
    "ライト(半球)",
    "ライト",
    "レンダラー(DRC)",
    "レンダラー(TV)",
    "レンダラー",
    "環境オブジェクト",
    "環境セット",
    "投影点",
    "被写界深度",
    "ブルーム",
    "NW_3DEditor1",
    "NW_3DEditor2",
    "NW_3DEditor3",
    "NW_3DEditor4",
    "NW_3DEditor5",
    "NW_3DEditor6",
};

static const char* const sCategoryNameShort[] = {
    "appli", "detail", "editor", "model", "rndr", "rsrc", "scene", "ss", "terminal", "rndr", "top",
};

static const char* const sAttributeName[] = {
    "debug",
    "folder",
    "setting",
    "debug",
};

static const char* const sCategoryName[] = {
    "appli", "detail",     "editor",   "model",    "renderer", "resource",
    "scene", "screenshot", "terminal", "renderer", "top",
};

void setNodeMetaIcon(sead::hostio::Node* node, Icon icon, sead::Heap* heap) {
    if (heap == nullptr)
        return;

    sead::FixedSafeString<1024> meta;
    meta.format("Icon=%%AGL_ROOT%%\\..\\gsys\\tools\\icons\\%s.png",
                sIconName[static_cast<u32>(icon)]);
#ifdef SEAD_DEBUG
    node->setNodeMeta(meta);
#endif
}

void setNodeMeta(sead::hostio::Node* node, Category category, sead::Heap* heap) {
    if (heap == nullptr)
        return;

    sead::FixedSafeString<1024> meta;
    sead::FormatFixedSafeString<1024> name("top\\top_%s",
                                           sCategoryName[static_cast<u32>(category)]);
    meta.format("Icon=%%AGL_ROOT%%\\..\\gsys\\tools\\icons\\%s.png", name.cstr());
#ifdef SEAD_DEBUG
    node->setNodeMeta(meta);
#endif
}

// NON_MATCHING: the compiler emitted the identical meta formatting code twice instead of merging
// the shared tail of both branches, and placed the temporary strings in different stack slots.
void setNodeMeta(sead::hostio::Node* node, Category category, Attribute attr, sead::Heap* heap) {
    if (heap == nullptr)
        return;

    if (attr == Attribute::Top) {
        sead::FixedSafeString<1024> meta;
        sead::FormatFixedSafeString<1024> name("top\\top_%s",
                                               sCategoryName[static_cast<u32>(category)]);
        meta.format("Icon=%%AGL_ROOT%%\\..\\gsys\\tools\\icons\\%s.png", name.cstr());
#ifdef SEAD_DEBUG
        node->setNodeMeta(meta);
#endif
    } else {
        sead::FormatFixedSafeString<1024> sub("%s_%s",
                                              sCategoryNameShort[static_cast<u32>(category)],
                                              sAttributeName[static_cast<u32>(attr)]);
        sead::FixedSafeString<1024> meta;
        sead::FormatFixedSafeString<1024> name("%s\\%s", sCategoryName[static_cast<u32>(category)],
                                               sub.cstr());
        meta.format("Icon=%%AGL_ROOT%%\\..\\gsys\\tools\\icons\\%s.png", name.cstr());
#ifdef SEAD_DEBUG
        node->setNodeMeta(meta);
#endif
    }
}

void setNodeMeta(sead::hostio::Node* node, Category category, const sead::SafeString& name,
                 sead::Heap* heap) {
    if (heap == nullptr)
        return;

    sead::FixedSafeString<1024> meta;
    sead::FormatFixedSafeString<1024> full("%s\\%s", sCategoryName[static_cast<u32>(category)],
                                           name.cstr());
    meta.format("Icon=%%AGL_ROOT%%\\..\\gsys\\tools\\icons\\%s.png", full.cstr());
#ifdef SEAD_DEBUG
    node->setNodeMeta(meta);
#endif
}

void addNodeMeta(sead::hostio::Node* node, const sead::SafeString& name, sead::Heap* heap) {
    if (heap == nullptr)
        return;

    sead::FixedSafeString<1024> iconMeta;
    iconMeta.format("Icon=%%AGL_ROOT%%\\..\\gsys\\tools\\icons\\%s.png", name.cstr());
    sead::FormatFixedSafeString<1024> meta("%s,%s", sead::SafeString::cEmptyString.getStringTop(),
                                           iconMeta.cstr());
#ifdef SEAD_DEBUG
    node->setNodeMeta(meta);
#endif
}

}  // namespace gsys::ORUtil
