// Factory creation functions for behaviors. The make<T> instantiations are listed
// explicitly so that their symbols are emitted; the behavior factory table that
// references them will be added when all behavior classes have been decompiled.

#include "KingSystem/ActorSystem/actAiBehavior.h"

#include "Game/Actor/AI/behaviorAcceptLSwordDamageDCCallback.h"
#include "Game/Actor/AI/behaviorActorFlagSetterAttensionNotice.h"
#include "Game/Actor/AI/behaviorAirWallMaterialSpecify.h"
#include "Game/Actor/AI/behaviorAnimalCounterFlagOn.h"
#include "Game/Actor/AI/behaviorAssassinBossBgmControl.h"
#include "Game/Actor/AI/behaviorAwarenessScale.h"
#include "Game/Actor/AI/behaviorBattleTensionUp.h"
#include "Game/Actor/AI/behaviorBossBgm.h"
#include "Game/Actor/AI/behaviorBossBgmDamaged.h"
#include "Game/Actor/AI/behaviorCameraTalkFlag.h"
#include "Game/Actor/AI/behaviorChangeEnableNearTrigger.h"
#include "Game/Actor/AI/behaviorChangeEnemyNoticeUIState.h"
#include "Game/Actor/AI/behaviorCharacterControllerFormChange.h"
#include "Game/Actor/AI/behaviorCutGrass.h"
#include "Game/Actor/AI/behaviorDieEye.h"
#include "Game/Actor/AI/behaviorDisableForbidJob.h"
#include "Game/Actor/AI/behaviorDisableGiantArmorWeakPoint.h"
#include "Game/Actor/AI/behaviorEmitCreateDeleteEffect.h"
#include "Game/Actor/AI/behaviorEmitGanonHalfLifeDamageSe.h"
#include "Game/Actor/AI/behaviorEmitInterest.h"
#include "Game/Actor/AI/behaviorEnemyFrontNeckRotate.h"
#include "Game/Actor/AI/behaviorEyeBlink.h"
#include "Game/Actor/AI/behaviorFadeLeaf.h"
#include "Game/Actor/AI/behaviorFootstepSilencer.h"
#include "Game/Actor/AI/behaviorForceConfront.h"
#include "Game/Actor/AI/behaviorForceSealSilentKill.h"
#include "Game/Actor/AI/behaviorGuardTgtControl.h"
#include "Game/Actor/AI/behaviorHideLifeGage.h"
#include "Game/Actor/AI/behaviorHorseSwitchAttRideBehavior.h"
#include "Game/Actor/AI/behaviorInvalidateCondition.h"
#include "Game/Actor/AI/behaviorLynelGearAttackCollision.h"
#include "Game/Actor/AI/behaviorNoSensorBombLandNoise.h"
#include "Game/Actor/AI/behaviorNoSensorHoldNoise.h"
#include "Game/Actor/AI/behaviorNoSensorWaterInNoise.h"
#include "Game/Actor/AI/behaviorOctarockConstraint.h"
#include "Game/Actor/AI/behaviorOctarockHideForm.h"
#include "Game/Actor/AI/behaviorOffSmallRagdollReaction.h"
#include "Game/Actor/AI/behaviorOnChangeXLinkCreateAtTarget.h"
#include "Game/Actor/AI/behaviorOnChangeXLinkCreateForLocator.h"
#include "Game/Actor/AI/behaviorOnTrgGuardOffTargetXLinkCreate.h"
#include "Game/Actor/AI/behaviorPartsMagneFollowRatioChanger.h"
#include "Game/Actor/AI/behaviorPlayASWithBurnState.h"
#include "Game/Actor/AI/behaviorPlayerHoldNoise.h"
#include "Game/Actor/AI/behaviorPlayerMoveNoise.h"
#include "Game/Actor/AI/behaviorPlayerParasailAltitude.h"
#include "Game/Actor/AI/behaviorPlayerSlipXLinkEventBehavior.h"
#include "Game/Actor/AI/behaviorPlayerTriggerNoise.h"
#include "Game/Actor/AI/behaviorPosControl.h"
#include "Game/Actor/AI/behaviorRagdollSmallDamageIdxChanger.h"
#include "Game/Actor/AI/behaviorReduceUpwardVelocity.h"
#include "Game/Actor/AI/behaviorRemoveNavMeshObj.h"
#include "Game/Actor/AI/behaviorRumbleController.h"
#include "Game/Actor/AI/behaviorSandwormTeraShapeChanger.h"
#include "Game/Actor/AI/behaviorSetAcceptOnlyBombDCCallback.h"
#include "Game/Actor/AI/behaviorSetAllOneDamageDCCallback.h"
#include "Game/Actor/AI/behaviorSetAnimalSupportNormalCalc.h"
#include "Game/Actor/AI/behaviorSetAttension.h"
#include "Game/Actor/AI/behaviorSetAttensionASEvent.h"
#include "Game/Actor/AI/behaviorSetBasicThrownEnemyDCCallback.h"
#include "Game/Actor/AI/behaviorSetCollisionImpulseScale.h"
#include "Game/Actor/AI/behaviorSetDefenselessDCCallback.h"
#include "Game/Actor/AI/behaviorSetEnableResetToInitialState.h"
#include "Game/Actor/AI/behaviorSetForceSmallRagdoll.h"
#include "Game/Actor/AI/behaviorSetGuardJustDamageCallback.h"
#include "Game/Actor/AI/behaviorSetIgnoreDrownDCCallBack.h"
#include "Game/Actor/AI/behaviorSetIgnoreMultiDamageDCCallback.h"
#include "Game/Actor/AI/behaviorSetIgnoreReboundDCCallback.h"
#include "Game/Actor/AI/behaviorSetInfRotSpeedToSpineController.h"
#include "Game/Actor/AI/behaviorSetIsAffectWeak.h"
#include "Game/Actor/AI/behaviorSetJustAvoidHit1DamageDCCB.h"
#include "Game/Actor/AI/behaviorSetLocalBoneOffsetRandom.h"
#include "Game/Actor/AI/behaviorSetMotionType.h"
#include "Game/Actor/AI/behaviorSetPopPoolDamageAttrDCCallback.h"
#include "Game/Actor/AI/behaviorSetStaticSystemGroupHandler.h"
#include "Game/Actor/AI/behaviorSetThroughArrow.h"
#include "Game/Actor/AI/behaviorSetThroughCloseWeapon.h"
#include "Game/Actor/AI/behaviorSetTransBoneForAnimeDriven.h"
#include "Game/Actor/AI/behaviorSetWindForceScale.h"
#include "Game/Actor/AI/behaviorSwarmPatternCross.h"
#include "Game/Actor/AI/behaviorSwarmPatternDisc.h"
#include "Game/Actor/AI/behaviorSwarmPatternDoubleRing.h"
#include "Game/Actor/AI/behaviorSwarmPatternMovingSphere.h"
#include "Game/Actor/AI/behaviorSyncASFrameToAnimalUnit.h"
#include "Game/Actor/AI/behaviorTriggerNoise.h"
#include "Game/Actor/AI/behaviorViewLastAttackerPos.h"
#include "Game/Actor/AI/behaviorWeaponChemicalReset.h"
#include "Game/Actor/AI/behaviorXLinkCreateModelTracks.h"
#include "Game/Actor/AI/behaviorXLinkCreateToParts.h"
#include "Game/Actor/AI/behaviorYunBoIconInfo.h"

namespace ksys::act::ai {

template Behavior*
BehaviorFactory::make<uking::behavior::SetEnableResetToInitialState>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetWindForceScale>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetAnimalSupportNormalCalc>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetIgnoreReboundDCCallback>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AnimalCounterFlagOn>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::XLinkCreateModelTracks>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::LynelGearAttackCollision>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::XLinkCreateToParts>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::DieEye>(const Behavior::InitArg& arg,
                                                                  sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetAllOneDamageDCCallback>(const Behavior::InitArg& arg,
                                                                  sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::BossBgmDamaged>(const Behavior::InitArg& arg,
                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayerSlipXLinkEventBehavior>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EnemyFrontNeckRotate>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::GuardTgtControl>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::RagdollSmallDamageIdxChanger>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayerHoldNoise>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetThroughArrow>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ChangeEnemyNoticeUIState>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetBasicThrownEnemyDCCallback>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::EyeBlink>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetIgnoreDrownDCCallBack>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ForceConfront>(const Behavior::InitArg& arg,
                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayerTriggerNoise>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetIgnoreMultiDamageDCCallback>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SwarmPatternDisc>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayASWithBurnState>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::DisableGiantArmorWeakPoint>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetForceSmallRagdoll>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OffSmallRagdollReaction>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SwarmPatternMovingSphere>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetJustAvoidHit1DamageDCCB>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::BossBgm>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetLocalBoneOffsetRandom>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::InvalidateCondition>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SyncASFrameToAnimalUnit>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::HideLifeGage>(const Behavior::InitArg& arg,
                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetAttension>(const Behavior::InitArg& arg,
                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::FootstepSilencer>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EmitCreateDeleteEffect>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::FadeLeaf>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OctarockHideForm>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NoSensorHoldNoise>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SandwormTeraShapeChanger>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::CameraTalkFlag>(const Behavior::InitArg& arg,
                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AcceptLSwordDamageDCCallback>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OnTrgGuardOffTargetXLinkCreate>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetGuardJustDamageCallback>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ForceSealSilentKill>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::RumbleController>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::CharacterControllerFormChange>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SwarmPatternCross>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::WeaponChemicalReset>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::RemoveNavMeshObj>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EmitInterest>(const Behavior::InitArg& arg,
                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NoSensorWaterInNoise>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::YunBoIconInfo>(const Behavior::InitArg& arg,
                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetDefenselessDCCallback>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PartsMagneFollowRatioChanger>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OnChangeXLinkCreateForLocator>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::CutGrass>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetThroughCloseWeapon>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::PosControl>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetAttensionASEvent>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::TriggerNoise>(const Behavior::InitArg& arg,
                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::DisableForbidJob>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetCollisionImpulseScale>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetMotionType>(const Behavior::InitArg& arg,
                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ViewLastAttackerPos>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetTransBoneForAnimeDriven>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayerMoveNoise>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NoSensorBombLandNoise>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ChangeEnableNearTrigger>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AssassinBossBgmControl>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::HorseSwitchAttRideBehavior>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ActorFlagSetterAttensionNotice>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ReduceUpwardVelocity>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OnChangeXLinkCreateAtTarget>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetAcceptOnlyBombDCCallback>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetPopPoolDamageAttrDCCallback>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SwarmPatternDoubleRing>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::BattleTensionUp>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::SetInfRotSpeedToSpineController>(
    const Behavior::InitArg& arg, sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayerParasailAltitude>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetStaticSystemGroupHandler>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AirWallMaterialSpecify>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetIsAffectWeak>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AwarenessScale>(const Behavior::InitArg& arg,
                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OctarockConstraint>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EmitGanonHalfLifeDamageSe>(const Behavior::InitArg& arg,
                                                                  sead::Heap* heap);

}  // namespace ksys::act::ai
