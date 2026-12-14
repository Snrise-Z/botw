project(gsys CXX ASM)

add_library(gsys OBJECT
  include/gsys/gsysApplicationPackageInfo.h
  include/gsys/gsysEffectModelDrawMgr.h
  include/gsys/gsysEffectModelDrawUnit.h
  include/gsys/gsysG3dResMaterialEx.h
  include/gsys/gsysG3dResModelEx.h
  include/gsys/gsysG3dResShapeEx.h
  include/gsys/gsysGPUStressAnalyzer.h
  include/gsys/gsysGPUStressChecker.h
  include/gsys/gsysIModelMgrCallback.h
  include/gsys/gsysINamedObj.h
  include/gsys/gsysIProcessMeter.h
  include/gsys/gsysLightProbeMgr.h
  include/gsys/gsysLightResMgr.h
  include/gsys/gsysLightRigObj.h
  include/gsys/gsysMaskedProjLight.h
  include/gsys/gsysMaskedProjLight.h
  include/gsys/gsysMaskedSpotLight.h
  include/gsys/gsysMaterialAccessKey.h
  include/gsys/gsysMaterialAccessKeyEx.h
  include/gsys/gsysMemAllocator.h
  include/gsys/gsysMemBuffer.h
  include/gsys/gsysModel.h
  include/gsys/gsysModelAccessKey.h
  include/gsys/gsysModelAnimation.h
  include/gsys/gsysModelAnimationDebugInfo.h
  include/gsys/gsysModelAssignRenderInfo.h
  include/gsys/gsysModelAutoAnimation.h
  include/gsys/gsysModelCubeMapDrawer.h
  include/gsys/gsysModelDrawObj.h
  include/gsys/gsysModelDynamicEnvInfo.h
  include/gsys/gsysModelMgr.h
  include/gsys/gsysModelRenderStatistics.h
  include/gsys/gsysModelSceneBuffer.h
  include/gsys/gsysModelSceneComponent.h
  include/gsys/gsysModelSceneEnv.h
  include/gsys/gsysModelSceneFx.h
  include/gsys/gsysModelSceneGI.h
  include/gsys/gsysModelScenePfx.h
  include/gsys/gsysModelSceneShadow.h
  include/gsys/gsysModelSceneStatistics.h
  include/gsys/gsysModelSharedResource.h
  include/gsys/gsysModelViewData.h
  include/gsys/gsysModelViewInfo.h
  include/gsys/gsysModelNW.h
  include/gsys/gsysModelRenderContext.h
  include/gsys/gsysModelRenderQueue.h
  include/gsys/gsysModelRenderUnit.h
  include/gsys/gsysModelRenderUnitNodeArray.h
  include/gsys/gsysModelRenderUnitProcedural.h
  include/gsys/gsysModelRenderUnitSortNode.h
  include/gsys/gsysModelResource.h
  include/gsys/gsysIModelRigObj.h
  include/gsys/gsysModelRig.h
  include/gsys/gsysModelScene.h
  include/gsys/gsysModelSceneConfig.h
  include/gsys/gsysModelShaderArchive.h
  include/gsys/gsysModelShaderHolder.h
  include/gsys/gsysModelShaderProgram.h
  include/gsys/gsysModelShaderVariationKey.h
  include/gsys/gsysIModelProcedural.h
  include/gsys/gsysIModelScenePassCallback.h
  include/gsys/gsysIModelShaderCallback.h
  include/gsys/gsysIResourceEditor.h
  include/gsys/gsysIResourceEditorCallback.h
  include/gsys/gsysModelUnit.h
  include/gsys/gsysModelUnitDrawArray.h
  include/gsys/gsysOfxLensFlareRig.h
  include/gsys/gsysORUtil.h
  include/gsys/gsysParticleConfig.h
  include/gsys/gsysParticleMgr.h
  include/gsys/gsysPointLight.h
  include/gsys/gsysProcessMeter.h
  include/gsys/gsysRenderBufferContext.h
  include/gsys/gsysResourceEditor.h
  include/gsys/gsysShaderContext.h
  include/gsys/gsysShaderHolder.h
  include/gsys/gsysSnapshotTexture.h
  include/gsys/gsysSnapshotTextureList.h
  include/gsys/gsysSnapshotTextureMgr.h
  include/gsys/gsysSpotLight.h
  include/gsys/gsysSystemJob.h
  include/gsys/gsysSystemTask.h
  include/gsys/gsysViewer.h
  include/nn/g3d/AnimFrameCtrl.h
  include/nn/g3d/ResBoneVisibilityAnimData.h
  include/nn/g3d/ResMaterialAnimData.h
  include/nn/g3d/ResMaterialData.h
  include/nn/g3d/ResModelData.h
  include/nn/g3d/ResShaderArchive.h
  include/nn/g3d/ResShadingModel.h
  include/nn/g3d/ResShape.h
  include/nn/g3d/ResSkeletalAnimData.h
  include/nn/g3d/SkeletalAnimObj.h
  src/gsys/gsysApplicationPackageInfo.cpp
  src/gsys/gsysEffectModelDrawMgr.cpp
  src/gsys/gsysEffectModelDrawUnit.cpp
  src/gsys/gsysG3dResModelEx.cpp
  src/gsys/gsysG3dResShapeEx.cpp
  src/gsys/gsysGPUStressAnalyzer.cpp
  src/gsys/gsysIModelMgrCallback.cpp
  src/gsys/gsysIModelScenePassCallback.cpp
  src/gsys/gsysIModelShaderCallback.cpp
  src/gsys/gsysIResourceEditorCallback.cpp
  src/gsys/gsysLightProbeMgr.cpp
  src/gsys/gsysLightResMgr.cpp
  src/gsys/gsysMemAllocator.cpp
  src/gsys/gsysMemBuffer.cpp
  src/gsys/gsysModel.cpp
  src/gsys/gsysModelAccessKey.cpp
  src/gsys/gsysModelAnimation.cpp
  src/gsys/gsysModelAnimationDebugInfo.cpp
  src/gsys/gsysModelAssignRenderInfo.cpp
  src/gsys/gsysModelAutoAnimation.cpp
  src/gsys/gsysModelCubeMapDrawer.cpp
  src/gsys/gsysModelDrawObj.cpp
  src/gsys/gsysModelRenderContext.cpp
  src/gsys/gsysModelRenderQueue.cpp
  src/gsys/gsysModelRenderUnitNodeArray.cpp
  src/gsys/gsysModelRenderUnitProcedural.cpp
  src/gsys/gsysModelResource.cpp
  src/gsys/gsysModelScene.cpp
  src/gsys/gsysModelSceneBuffer.cpp
  src/gsys/gsysModelSceneComponent.cpp
  src/gsys/gsysModelSceneConfig.cpp
  src/gsys/gsysModelSceneEnv.cpp
  src/gsys/gsysModelSceneFx.cpp
  src/gsys/gsysModelSceneGI.cpp
  src/gsys/gsysModelScenePfx.cpp
  src/gsys/gsysModelSceneShadow.cpp
  src/gsys/gsysModelSceneStatistics.cpp
  src/gsys/gsysModelShaderHolder.cpp
  src/gsys/gsysModelShaderProgram.cpp
  src/gsys/gsysModelShaderVariationKey.cpp
  src/gsys/gsysModelSharedResource.cpp
  src/gsys/gsysModelUnit.cpp
  src/gsys/gsysORUtil.cpp
  src/gsys/gsysParticleConfig.cpp
  src/gsys/gsysPointLight.cpp
  src/gsys/gsysProcessMeter.cpp
  src/gsys/gsysRenderBufferContext.cpp
  src/gsys/gsysResourceEditor.cpp
  src/gsys/gsysShaderHolder.cpp
  src/gsys/gsysSnapshotTexture.cpp
  src/gsys/gsysSpotLight.cpp
  src/gsys/gsysSystemJob.cpp
  src/gsys/gsysSystemTask.cpp
  src/gsys/gsysViewer.cpp
)

target_compile_options(gsys PRIVATE -fno-exceptions)
target_compile_options(gsys PRIVATE -fno-strict-aliasing)
target_compile_options(gsys PRIVATE -Wno-invalid-offsetof)
target_include_directories(gsys PUBLIC include/ PRIVATE ../../src)

if(NOT TARGET sead)
  add_subdirectory(../sead)
endif()
target_link_libraries(gsys PUBLIC sead)

if(NOT TARGET agl)
  add_subdirectory(../agl)
endif()
target_link_libraries(gsys PUBLIC agl)

target_link_libraries(gsys PUBLIC nn_g3d)
