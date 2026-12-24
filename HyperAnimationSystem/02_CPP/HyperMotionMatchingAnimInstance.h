// Copyright (C) Developed by Pask, Published by Dark Tower Interactive SRL 2026. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/HyperAnimInstance.h"
#include "Animation/HyperMotionMatchingComponent.h"
#include "Animation/HyperMotionMatchingTypes.h"
#include "Animation/AnimExecutionContext.h"
#include "Animation/AnimNodeReference.h"
#include "Animation/TrajectoryTypes.h"
#include "BoneControllers/AnimNode_FootPlacement.h"
#include "BoneControllers/AnimNode_OffsetRootBone.h"
#include "BoneControllers/AnimNode_OrientationWarping.h"
#include "PoseSearch/PoseSearchTrajectoryLibrary.h"
#include "HyperMotionMatchingAnimInstance.generated.h"

class UChooserTable;
class UPoseSearchDatabase;

/**
 * Motion Matching animation instance.
 *
 * Existing UHyperAnimInstance is ACF's native AnimInstance (the former UACFAnimInstance).
 * This class inherits it and adds only the ACF_MMTemplate_ABP data/Motion Matching layer.
 * It does not derive from GASP and does not duplicate ACF moveset/overlay/rider layers.
 */
UCLASS(Blueprintable, BlueprintType)
class HYPERCHARACTERCONTROLLER_API UHyperMotionMatchingAnimInstance : public UHyperAnimInstance
{
	GENERATED_BODY()

public:
	UHyperMotionMatchingAnimInstance();

	virtual void NativeInitializeAnimation() override;
	virtual void NativeBeginPlay() override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

	// ---------------------------------------------------------------------
	// Sample function names exposed to the lightweight AnimBP
	// ---------------------------------------------------------------------
	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	bool IsMoving() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	bool IsStarting() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	bool IsPivoting() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	bool ShouldTurnInPlace() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	bool ShouldSpinTransition() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	bool JustTraversed() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	bool JustLanded_Light() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	bool JustLanded_Heavy() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	bool PlayLand() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	bool PlayMovingLand() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	bool EnableSteering() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	bool Enable_AO() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	FVector2D Get_AOValue() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	float Get_AO_Yaw() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	FVector2D FromRotatorToAimOffset(const FRotator& InRot) const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	FVector CalculateRelativeAccelerationAmount() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	FVector2D Get_LeanAmount() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	float Get_TrajectoryTurnAngle() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	float Get_LandVelocity() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	float Get_StrafeYawRotationOffset() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	FQuat Get_DesiredFacing() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	EHyperMMGait GetGait() const { return Gait; }

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	FHyperMovementDirectionThresholds Get_MovementDirectionThresholds() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	float Get_MMBlendTime() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	float Get_MMNotifyRecencyTimeOut() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	EPoseSearchInterruptMode Get_MMInterruptMode() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	EOffsetRootBoneMode Get_OffsetRootRotationMode() const { return OffsetRootRotationMode; }

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	EOffsetRootBoneMode Get_OffsetRootTranslationMode() const { return OffsetRootTranslationMode; }

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	float Get_OffsetRootTranslationHalfLife() const { return OffsetRootTranslationHalfLife; }

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	float Get_OffsetRootTranslationRadius() const { return OffsetRootTranslationRadius; }

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement Analysis", meta = (BlueprintThreadSafe))
	EOrientationWarpingSpace Get_OrientationWarpingWarpingSpace() const { return OrientationWarpingWarpingSpace; }

	UFUNCTION(BlueprintPure, Category = "HyperMM|IK", meta = (BlueprintThreadSafe))
	FFootPlacementPlantSettings Get_FootPlacementPlantSettings() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|IK", meta = (BlueprintThreadSafe))
	FFootPlacementInterpolationSettings Get_FootPlacementInterpolationSettings() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Mount", meta = (BlueprintThreadSafe))
	FRotator GetMountControlRot() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Interaction", meta = (BlueprintThreadSafe))
	FTransform GetInteractionTransform() const { return InteractionTransform; }

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Interaction", meta = (BlueprintThreadSafe))
	void SetInteractionTransform(const FTransform& NewInteractionTransform) { InteractionTransform = NewInteractionTransform; }

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Update", meta = (BlueprintThreadSafe))
	void Update_EssentialValues();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Update", meta = (BlueprintThreadSafe))
	void Update_Trajectory();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Update", meta = (BlueprintThreadSafe))
	void Update_States();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Update", meta = (BlueprintThreadSafe))
	void Update_MovementDirection();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Update", meta = (BlueprintThreadSafe))
	void Update_TargetRotation();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Update", meta = (BlueprintThreadSafe))
	void Update_CVarDrivenVariables();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Update", meta = (BlueprintThreadSafe))
	void Update_Logic();

	/** MotionMatching node On Update callback. */
	UFUNCTION(BlueprintCallable, Category = "HyperMM|Motion Matching", meta = (BlueprintThreadSafe))
	void Update_MotionMatching(const FAnimUpdateContext& Context, const FAnimNodeReference& Node);

	/** MotionMatching node post-selection callback. */
	UFUNCTION(BlueprintCallable, Category = "HyperMM|Motion Matching", meta = (BlueprintThreadSafe))
	void Update_MotionMatching_PostSelection(const FAnimUpdateContext& Context, const FAnimNodeReference& Node);

	// ---------------------------------------------------------------------
	// Configuration
	// ---------------------------------------------------------------------
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Databases")
	TObjectPtr<UChooserTable> DenseDatabaseChooser = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Databases")
	TObjectPtr<UChooserTable> SparseDatabaseChooser = nullptr;

	/** Used when a Chooser table is not assigned. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Databases")
	TArray<TObjectPtr<UPoseSearchDatabase>> FallbackDatabases;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Databases")
	bool bUseDenseDB = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	int32 MMDatabaseLOD = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	float HeavyLandSpeedThreshold = 700.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	float TurnInPlaceMaxAngle = 45.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	float SpinTransitionAngle = 130.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	float OffsetRootTranslationRadius = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	EOffsetRootBoneMode OffsetRootRotationMode = EOffsetRootBoneMode::Interpolate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	EOffsetRootBoneMode OffsetRootTranslationMode = EOffsetRootBoneMode::Interpolate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	float OffsetRootTranslationHalfLife = 0.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	EOrientationWarpingSpace OrientationWarpingWarpingSpace = EOrientationWarpingSpace::RootBoneTransform;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	bool bOffsetRootBoneEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	bool bUseExperimentalStateMachine = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	bool bDebugExperimentalStateMachine = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|IK")
	bool bEnableIK = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|IK")
	float HandL_IK_Alpha = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|IK")
	float MaxRotationError = 20.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Movement")
	EHyperMMMovementDirectionBias MovementDirectionBias = EHyperMMMovementDirectionBias::LeftFootForward;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Movement")
	FHyperMovementDirectionThresholds MovementDirectionThresholds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Animation Config")
	FPoseSearchTrajectoryData TrajectoryGenerationData_Idle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Animation Config")
	FPoseSearchTrajectoryData TrajectoryGenerationData_Moving;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Animation Config")
	FFootPlacementPlantSettings PlantSettings_Default;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Animation Config")
	FFootPlacementPlantSettings PlantSettings_Stops;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Animation Config")
	FFootPlacementInterpolationSettings InterpolationSettings_Default;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Animation Config")
	FFootPlacementInterpolationSettings InterpolationSettings_Stops;

	// ---------------------------------------------------------------------
	// Runtime / sampled data (mirrors the sample variables)
	// ---------------------------------------------------------------------
	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|States", Transient)
	EHyperMMMovementMode MovementMode = EHyperMMMovementMode::OnGround;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|States", Transient)
	EHyperMMMovementMode MovementMode_LastFrame = EHyperMMMovementMode::OnGround;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|States", Transient)
	EHyperMMRotationMode RotationMode = EHyperMMRotationMode::OrientToMovement;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|States", Transient)
	EHyperMMRotationMode RotationMode_LastFrame = EHyperMMRotationMode::OrientToMovement;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|States", Transient)
	EHyperMMMovementState MovementState = EHyperMMMovementState::Idle;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|States", Transient)
	EHyperMMMovementState MovementState_LastFrame = EHyperMMMovementState::Moving;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|States", Transient)
	EHyperMMGait Gait = EHyperMMGait::Walk;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|States", Transient)
	EHyperMMGait Gait_LastFrame = EHyperMMGait::Walk;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|States", Transient)
	EHyperMMStance Stance = EHyperMMStance::Stand;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|States", Transient)
	EHyperMMStance Stance_LastFrame = EHyperMMStance::Stand;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	FTransform CharacterTransform;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	FTransform CharacterTransform_LastFrame;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	FTransform RootTransform;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	bool HasAcceleration = false;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	FVector AccelerationVector = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	FVector Acceleration_LastFrame = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	float AccelerationAmount = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	bool HasVelocity = false;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	FVector Velocity = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	FVector Velocity_LastFrame = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	FVector VelocityAcceleration = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	FVector LastNonZeroVelocity = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Essential Values", Transient)
	float Speed2D = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Trajectory", Transient)
	FTransformTrajectory Trajectory;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Trajectory", Transient)
	FPoseSearchTrajectory_WorldCollisionResults TrajectoryCollision;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Trajectory", Transient)
	float PreviousDesiredControllerYaw = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Trajectory", Transient)
	FVector Trj_PastVelocity = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Trajectory", Transient)
	FVector Trj_CurrentVelocity = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Trajectory", Transient)
	FVector Trj_FutureVelocity = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Database", Transient)
	TObjectPtr<UPoseSearchDatabase> CurrentSelectedDatabase = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Database", Transient)
	TArray<FName> CurrentDatabaseTags;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Trajectory", Transient)
	FTransform InteractionTransform;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Movement", Transient)
	EHyperDirection MovementDirection = EHyperDirection::Front;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Movement", Transient)
	EHyperDirection MovementDirectionLastFrame = EHyperDirection::Front;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Movement", Transient)
	FRotator TargetRotation = FRotator::ZeroRotator;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Movement", Transient)
	FRotator TargetRotationOnTransitionStart = FRotator::ZeroRotator;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Movement", Transient)
	float TargetRotationDelta = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Movement", Transient)
	float SearchCost = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Movement", Transient)
	bool bIsSandboxCharacterValid = false;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Movement", Transient)
	FVector LandVelocity = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Movement", Transient)
	float LastDeltaSeconds = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Movement", Transient)
	bool bJustLanded = false;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Movement", Transient)
	bool bWasInAirLastUpdate = false;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Movement", Transient)
	bool bJustTraversedCache = false;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|References", Transient)
	TObjectPtr<UHyperMotionMatchingComponent> MotionComp = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	FName PoseHistoryName = FName(TEXT("PoseHistory"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Motion Matching")
	FName TraversalCurveName = FName(TEXT("MovingTraversal"));

private:
	void UpdateCachedReferences();
	void RefreshMMEssentialValues(float DeltaSeconds);
	void RefreshMMStates();
	void RefreshMMTrajectory(float DeltaSeconds);
	float GetYawDifferenceFromRoot() const;
};
