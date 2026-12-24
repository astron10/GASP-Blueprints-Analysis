// Copyright (C) Developed by Pask, Published by Dark Tower Interactive SRL 2026. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "HyperMotionMatchingTypes.generated.h"

class UAnimMontage;
class UPrimitiveComponent;

/** Motion-matching gait. Mirrors the three-gait sample data while ACF keeps ELocomotionState as its own source of truth. */
UENUM(BlueprintType)
enum class EHyperMMGait : uint8
{
	Walk,
	Run,
	Sprint
};

UENUM(BlueprintType)
enum class EHyperMMStance : uint8
{
	Stand,
	Crouch
};

UENUM(BlueprintType)
enum class EHyperMMMovementState : uint8
{
	Idle,
	Moving
};

UENUM(BlueprintType)
enum class EHyperMMMovementMode : uint8
{
	OnGround,
	InAir,
	None
};

UENUM(BlueprintType)
enum class EHyperMMRotationMode : uint8
{
	OrientToMovement,
	Strafe
};

UENUM(BlueprintType)
enum class EHyperMMAnalogStickBehavior : uint8
{
	FixedSingleGait,
	FixedWalkRun,
	VariableSingleGait,
	VariableWalkRun
};

UENUM(BlueprintType)
enum class EHyperMMTraversalActionType : uint8
{
	None,
	Hurdle,
	Vault,
	Mantle
};

UENUM(BlueprintType)
enum class EHyperMMMovementDirectionBias : uint8
{
	LeftFootForward,
	RightFootForward
};

USTRUCT(BlueprintType)
struct FHyperCharacterInputState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Input")
	bool bWantsToSprint = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Input")
	bool bWantsToWalk = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Input")
	bool bWantsToStrafe = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Input")
	bool bWantsToAim = false;
};

/** Input for the forward traversal sweep. Mirrors S_TraversalCheckInputs from the ACF sample. */
USTRUCT(BlueprintType)
struct FHyperTraversalCheckInputs
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	FVector TraceForwardDirection = FVector::ForwardVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	float TraceForwardDistance = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	FVector TraceOriginOffset = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	FVector TraceEndOffset = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	float TraceRadius = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	float TraceHalfHeight = 0.f;
};

/** Replicated traversal result. Field names follow S_TraversalCheckResult in the ACF sample export. */
USTRUCT(BlueprintType)
struct FHyperTraversalCheckResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	EHyperMMTraversalActionType ActionType = EHyperMMTraversalActionType::None;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	bool bHasFrontLedge = false;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	FVector FrontLedgeLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	FVector FrontLedgeNormal = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	bool bHasBackLedge = false;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	FVector BackLedgeLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	FVector BackLedgeNormal = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	bool bHasBackFloor = false;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	FVector BackFloorLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	float ObstacleHeight = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	float ObstacleDepth = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	float BackLedgeHeight = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	TObjectPtr<UPrimitiveComponent> HitComponent = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	TObjectPtr<UAnimMontage> ChosenMontage = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	float StartTime = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "HyperMM|Traversal")
	float PlayRate = 1.f;
};

USTRUCT(BlueprintType)
struct FHyperTraversalMontageSet
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	TArray<TObjectPtr<UAnimMontage>> Montages;
};

/** Input passed to an optional Chooser table for traversal montage selection. */
USTRUCT(BlueprintType)
struct FHyperTraversalChooserInputs
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	EHyperMMTraversalActionType ActionType = EHyperMMTraversalActionType::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	EHyperMMGait Gait = EHyperMMGait::Run;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	float Speed = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	TEnumAsByte<EMovementMode> MovementMode = MOVE_Walking;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	bool bHasFrontLedge = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	bool bHasBackLedge = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	bool bHasBackFloor = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	float ObstacleHeight = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	float ObstacleDepth = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	float BackLedgeHeight = 0.f;
};

USTRUCT(BlueprintType)
struct FHyperTraversalChooserOutputs
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	EHyperMMTraversalActionType ActionType = EHyperMMTraversalActionType::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Traversal")
	TArray<TObjectPtr<UAnimMontage>> Montages;
};

USTRUCT(BlueprintType)
struct FHyperMovementDirectionThresholds
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Movement")
	float FL = 45.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Movement")
	float FR = 135.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Movement")
	float BL = 225.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HyperMM|Movement")
	float BR = 315.f;
};
