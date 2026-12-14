#pragma once

#include <prim/seadSafeString.h>

namespace sead {
class Heap;

namespace hostio {
class Node;
}
}  // namespace sead

namespace gsys::ORUtil {

// Icon names used by the object renderer debug tree.
enum class Icon {
    ModelScene3D = 0,
    Agl,
    GpuMonitor,
    Gsys,
    Hdr,
    Lunch,
    AntiAliasing,
    Effect,
    AreaEnv,
    ColorCorrect,
    CubeMapManager,
    Config,
    Scene,
    SceneSetting,
    SceneSettingOff,
    SceneSettingOn,
    Shadow,
    Snapshot,
    Tool,
    Fog,
    Bloom,
    Framebuffer,
    BakeEditor,
    PostEffect,
    MaterialEditor,
    LightAmbient,
    LightSpot,
    LightDirectional,
    LightPoint,
    LightHemisphere,
    Light,
    RendererDrc,
    RendererTv,
    Renderer,
    EnvObject,
    EnvSet,
    ProjectionPoint,
    DepthOfField,
    Bloom2,
    Nw3DEditor1,
    Nw3DEditor2,
    Nw3DEditor3,
    Nw3DEditor4,
    Nw3DEditor5,
    Nw3DEditor6,
};

enum class Category {
    Appli = 0,
    Detail,
    Editor,
    Model,
    Renderer,
    Resource,
    Scene,
    Screenshot,
    Terminal,
    Renderer2,
    Top,
};

enum class Attribute {
    Debug = 0,
    Folder,
    Setting,
    Debug2,
    Top,
};

void setNodeMeta(sead::hostio::Node* node, Category category, sead::Heap* heap);
void setNodeMeta(sead::hostio::Node* node, Category category, Attribute attr, sead::Heap* heap);
void setNodeMeta(sead::hostio::Node* node, Category category, const sead::SafeString& name,
                 sead::Heap* heap);
void setNodeMetaIcon(sead::hostio::Node* node, Icon icon, sead::Heap* heap);
void addNodeMeta(sead::hostio::Node* node, const sead::SafeString& name, sead::Heap* heap);

}  // namespace gsys::ORUtil
