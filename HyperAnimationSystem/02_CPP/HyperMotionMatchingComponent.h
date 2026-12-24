// Copyright (C) Developed by Pask, Published by Dark Tower Interactive SRL 2026. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Animation/HyperMotionMatchingTypes.h"
#include "HyperMotionMatchingComponent.generated.h"

class ACharacter;
class UAnimMontage;
class UAnimInstance;
class UChooserTable;
class UCurveFloat;
class UHyperCharacterMovementComponent;
class UHyperVaultComponent;
class UMotionWarpingComponent;
class USkeletalMeshComponent;
class UCapsuleComponent;
class USoundBase;

/**
 * C++ replacement for ACFMotionMatchingComponentBP.
 *
 * The component owns the Motion Matching locomotion intent, traversal detection and
 * traversal replication. It reads and (optionally) feeds the ACF native CharacterMovementComponent;
 * it does not derive from GASP or Mover.
 */
UCLASS(Blueprintable, ClassGroup = (Hyper), meta = (BlueprintSpawnableComponent))
class HYPERCHARACTERCONTROLLER_API UHyperMotionMatchingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHyperMotionMatchingComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ---------------------------------------------------------------------
	// Input API (replaces the sample's custom events)
	// ---------------------------------------------------------------------
	UFUNCTION(BlueprintCallable, Category = "HyperMM|Input")
	void SetWantsWalk(bool bWantsToWalk);

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Input")
	void Sprint(bool bWantsToSprint);

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Input")
	void Aim(bool bWantsToAim);

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Input")
	void SetInput(const FVector2D& InInputVector);

	UFUNCTION(Server, Reliable)
	void UpdateInputState_Server(FHyperCharacterInputState NewInputState);

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Traversal")
	void TriggerTraversal();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Traversal")
	void StartTraversal();

	// ---------------------------------------------------------------------
	// Sample function replacements
	// ---------------------------------------------------------------------
	UFUNCTION(BlueprintCallable, Category = "HyperMM|Setup")
	void UpdateReferences();

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement")
	bool CanSprint() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement")
	bool HasMovementInputVector() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement")
	EHyperMMGait GetDesiredGait() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement")
	FVector2D GetMovementInputScaleValue(const FVector2D& Input) const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement")
	float CalculateMaxSpeed() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement")
	float CalculateMaxCrouchSpeed() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement")
	float CalculateGroundFriction() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement")
	float CalculateBrakingFriction() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement")
	float CalculateBrakingDeceleration() const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Movement")
	float CalculateMaxAcceleration() const;

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Movement")
	void SyncACFData();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Movement")
	void UpdateMovement_PreCMC();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Movement")
	void UpdateRotation_PreCMC();

	UFUNCTION(BlueprintPure, Category = "HyperMM|Traversal")
	float CalculateObstacleHeight(const FVector& OwnerLocation, float CapsuleHalfHeight, const FVector& FrontEdgeLocation) const;

	UFUNCTION(BlueprintPure, Category = "HyperMM|Traversal")
	FHyperTraversalCheckInputs GetTraversalCheckInputs() const;

	/** Returns true when the traversal was started/has a montage. The two out flags mirror the two sample return pins. */
	bool TryTraversalAction(const FHyperTraversalCheckInputs& Inputs, bool& bTraversalCheckFailed, bool& bMontageSelectionFailed);

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Traversal")
	void PerformTraversalAction();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Traversal")
	void OnTraversalStart();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Traversal")
	void OnTraversalEnd();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Traversal")
	void UpdateWarpTargets();

	UFUNCTION(BlueprintPure, Category = "HyperMM|Traversal")
	EHyperMMTraversalActionType SelectActionType(const FHyperTraversalCheckResult& Traversal) const;

	bool SelectActionTypeAndMontages(FHyperTraversalCheckResult& InOutTraversal, TArray<TObjectPtr<UAnimMontage>>& OutMontages) const;

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Traversal")
	bool GenericTryTraversal(FHyperTraversalCheckInputs& InOutInputs, FHyperTraversalCheckResult& OutResult) const;

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Events")
	void UpdatedMovementSimulated(const FVector& OldVelocity);

	UFUNCTION()
	void HandleCharacterMovementUpdated(float DeltaSeconds, FVector OldLocation, FVector OldVelocity);

	UFUNCTION()
	void HandleLanded(const FHitResult& Hit);

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Events")
	void HandleJumped();

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Events")
	void HandleWalkingOffLedge(const FVector& PreviousFloorImpactNormal, const FVector& PreviousFloorContactNormal, const FVector& PreviousLocation, float TimeDelta);

	UFUNCTION(BlueprintCallable, Category = "HyperMM|Audio")
	void PlayAudioEvent(const FGameplayTag& EventTag, float VolumeMultiplier = 1.f);

	UFUNCTION(Server, Reliable)
	void Traversal_Server(FHyperTraversalCheckResult TraversalRep);

	UFUNCTION()
	void OnRep_TraversalResult();

	// ---------------------------------------------------------------------
	// Accessors
	// ---------------------------------------------------------------------
	UFUNCTION(BlueprintPure, Category = "HyperMM|State")
	bool IsDoingTraversalAction() const { return bDoingTraversalAction; }

	UFUNCTION(BlueprintPure, Category = "HyperMM|State")
	FHyperTraversalCheckResult GetTraversalResult() const { return TraversalResult; }

	UFUNCTION(BlueprintPure, Category = "HyperMM|State")
	FHyperCharacterInputState GetCharacterInputState() const { return CharacterInputState; }

	UFUNCTION(BlueprintPure, Category = "HyperMM|State")
	UHyperCharacterMovementComponent* GetCharacterMovement() const { return CharacterMovement; }

	UFUNCTION(BlueprintPure, Category = "HyperMM|State")
	ACharacter* GetCharOwner() const { return CharOwner; }

	UFUNCTION(BlueprintPure, Category = "HyperMM|State")
	EHyperMMGait GetGait() const { return Gait; }

	UFUNCTION(BlueprintPure, Category = "HyperMM|State")
	bool HasJustLanded() const { return bJustLanded; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Input")
	bool bUseOriginalSampleInputSync = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Movement")
	bool bApplyCalculatedMovementToCMC = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Movement")
	bool bApplyRotationSettingsToCMC = false;

	// ---------------------------------------------------------------------
	// Config: copied defaults from the sample CDO
	// ---------------------------------------------------------------------
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Speed")
	TObjectPtr<UCurveFloat> StrafeSpeedMapCurve = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Speed")
	FVector WalkSpeeds = FVector(200.f, 180.f, 150.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Speed")
	FVector RunSpeeds = FVector(500.f, 350.f, 300.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Speed")
	FVector SprintSpeeds = FVector(700.f, 700.f, 700.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Speed")
	FVector CrouchSpeeds = FVector(225.f, 200.f, 180.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Input")
	EHyperMMAnalogStickBehavior MovementStickMode = EHyperMMAnalogStickBehavior::FixedWalkRun;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Input")
	float AnalogWalkRunThreshold = 0.7f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|State")
	float IgnoreCorrectionsDelay = 0.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	float TraversalHeightTreshaold = 30.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	float MaxMantleHeight = 275.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	bool bTryVaultEverything = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	bool bSkipBack = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	bool bUsingAttributeBasedRootMotion = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	bool bShowDebug = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	int32 DrawDebugLevel = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	float DebugDuration = 5.f;

	/** Optional Chooser table equivalent to the sample's CHT_TraversalAnims. Its row input struct should use FHyperTraversalChooserInputs. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	TObjectPtr<UChooserTable> TraversalAnimationsChooserTable = nullptr;

	/** Fallback montage selection when no Chooser table is assigned (or its result is empty). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	TMap<EHyperMMTraversalActionType, FHyperTraversalMontageSet> FallbackTraversalMontages;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Audio")
	TObjectPtr<USoundBase> JumpSound = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Audio")
	TObjectPtr<USoundBase> LandSound = nullptr;

	// ---------------------------------------------------------------------
	// Runtime state (mirrors the sample variables)
	// ---------------------------------------------------------------------
	UPROPERTY(ReplicatedUsing = OnRep_TraversalResult, BlueprintReadOnly, Category = "HyperMM|Traversal")
	FHyperTraversalCheckResult TraversalResult;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "HyperMM|Input")
	FHyperCharacterInputState CharacterInputState;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	bool bDoingTraversalAction = false;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	bool bJustLanded = false;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|State")
	FVector LandVelocity = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Input")
	EHyperMMGait Gait = EHyperMMGait::Run;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Input")
	FVector2D InputVector = FVector2D::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Input")
	bool bWasMovingOnGroundLastFrame_Simulated = true;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|State")
	FVector LastUpdateVelocity = FVector::ZeroVector;

protected:
	UPROPERTY(Transient)
	TObjectPtr<ACharacter> CharOwner = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UHyperCharacterMovementComponent> CharacterMovement = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UMotionWarpingComponent> MotionWarping = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<USkeletalMeshComponent> Mesh = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UCapsuleComponent> CapsuleComponent = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UHyperVaultComponent> VaultComponent = nullptr;

private:
	UFUNCTION()
	void HandleMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	void FinishTraversal();
	bool SweepTrace(UWorld* World, FHitResult& OutHit, const FVector& Start, const FVector& End, float Radius, float HalfHeight, ECollisionChannel Channel) const;
	FCollisionQueryParams GetQueryParams() const;
	bool ComputeLedgeData(FHitResult& Hit, FHyperTraversalCheckResult& OutResult) const;
	bool TraceAlongHitPlane(const FHitResult& Hit, const FVector& Direction, float TraceLength, FHitResult& OutHit) const;
	FVector InterpolateSpeedForDirection(const FVector& SpeedRange, float StrafeSpeedMap) const;
	float GetStrafeSpeedMap(bool bForCrouch) const;
	bool HasFullMovementInput() const;
	void ApplyMovementToCMC();
	void SetTimerForTraversalEnd();
	void ResetTransientTraversal();

	FTimerHandle TraversalEndTimerHandle;
	TWeakObjectPtr<UAnimInstance> TraversalAnimInstance;
	bool bHasPendingTraversalEnd = false;
};
