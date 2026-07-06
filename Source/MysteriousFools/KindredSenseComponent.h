// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "KindredSenseComponent.generated.h"

class UInputAction;
class UInputMappingContext;
class UInputComponent;
class UMaterialInterface;

/**
 *  Classifies the Unknown orb in the level by majority vote of its k nearest labeled orbs.
 *  Triggered by the E key (bound in code through Enhanced Input).
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UKindredSenseComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UKindredSenseComponent();

	/** Number of nearest labeled orbs polled for the vote */
	UPROPERTY(EditAnywhere, Category="Kindred Sense")
	int32 K = 3;

	/** Material applied to the Unknown orb when classified as Safe */
	UPROPERTY(EditAnywhere, Category="Kindred Sense")
	UMaterialInterface* SafeMaterial;

	/** Material applied to the Unknown orb when classified as Cursed */
	UPROPERTY(EditAnywhere, Category="Kindred Sense")
	UMaterialInterface* CursedMaterial;

	/** Binds the E key action; call from the owning pawn's SetupPlayerInputComponent */
	void SetupInput(UInputComponent* PlayerInputComponent);

protected:

	/** Runs the k-nearest-neighbors vote and applies the result to the Unknown orb */
	void OnKindredSense();

	/** Action created at runtime and mapped to the E key */
	UPROPERTY(Transient)
	UInputAction* KindredSenseAction;

	/** Mapping context created at runtime to hold the E key mapping */
	UPROPERTY(Transient)
	UInputMappingContext* KindredSenseMappingContext;
};
