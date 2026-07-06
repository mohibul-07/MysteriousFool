// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OrbActor.generated.h"

class UStaticMeshComponent;

/** Label describing the nature of an orb */
UENUM(BlueprintType)
enum class EOrbLabel : uint8
{
	Safe,
	Cursed,
	Unknown
};

/**
 *  A simple orb actor with a static mesh and a gameplay label
 */
UCLASS(Blueprintable, BlueprintType)
class AOrbActor : public AActor
{
	GENERATED_BODY()

protected:

	/** Visual representation of the orb; also the root component */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orb")
	UStaticMeshComponent* MeshComponent;

public:

	/** What kind of orb this is */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orb")
	EOrbLabel OrbLabel = EOrbLabel::Unknown;

	/** Constructor */
	AOrbActor();
};
