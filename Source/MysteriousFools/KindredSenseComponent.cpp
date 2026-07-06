// Copyright Epic Games, Inc. All Rights Reserved.

#include "KindredSenseComponent.h"
#include "OrbActor.h"
#include "Components/StaticMeshComponent.h"
#include "EngineUtils.h"
#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Materials/MaterialInterface.h"

UKindredSenseComponent::UKindredSenseComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UKindredSenseComponent::SetupInput(UInputComponent* PlayerInputComponent)
{
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInputComponent)
	{
		return;
	}

	// build the action and its E key mapping in code so no input assets are needed
	KindredSenseAction = NewObject<UInputAction>(this, TEXT("IA_KindredSense"));
	KindredSenseAction->ValueType = EInputActionValueType::Boolean;

	KindredSenseMappingContext = NewObject<UInputMappingContext>(this, TEXT("IMC_KindredSense"));
	KindredSenseMappingContext->MapKey(KindredSenseAction, EKeys::E);

	EnhancedInputComponent->BindAction(KindredSenseAction, ETriggerEvent::Started, this, &UKindredSenseComponent::OnKindredSense);

	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	APlayerController* PlayerController = OwnerPawn ? Cast<APlayerController>(OwnerPawn->GetController()) : nullptr;
	if (PlayerController)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(KindredSenseMappingContext, 1);
		}
	}
}

void UKindredSenseComponent::OnKindredSense()
{
	AOrbActor* Target = nullptr;
	TArray<AOrbActor*> LabeledOrbs;

	for (TActorIterator<AOrbActor> It(GetWorld()); It; ++It)
	{
		if (It->OrbLabel == EOrbLabel::Unknown)
		{
			if (!Target)
			{
				Target = *It;
			}
		}
		else
		{
			LabeledOrbs.Add(*It);
		}
	}

	if (!Target)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("Kindred Sense: no Unknown orb in the level"));
		return;
	}

	if (LabeledOrbs.Num() == 0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("Kindred Sense: no labeled orbs to vote"));
		return;
	}

	const FVector TargetLocation = Target->GetActorLocation();
	LabeledOrbs.Sort([&TargetLocation](const AOrbActor& A, const AOrbActor& B)
	{
		return FVector::DistSquared(A.GetActorLocation(), TargetLocation) < FVector::DistSquared(B.GetActorLocation(), TargetLocation);
	});

	const int32 VoteCount = FMath::Min(K, LabeledOrbs.Num());
	int32 SafeVotes = 0;
	int32 CursedVotes = 0;
	for (int32 i = 0; i < VoteCount; ++i)
	{
		if (LabeledOrbs[i]->OrbLabel == EOrbLabel::Safe)
		{
			++SafeVotes;
		}
		else
		{
			++CursedVotes;
		}
	}

	if (SafeVotes == CursedVotes)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow,
			FString::Printf(TEXT("Kindred Sense: %d Cursed, %d Safe -> Classification: Tie"), CursedVotes, SafeVotes));
		return;
	}

	const bool bCursed = CursedVotes > SafeVotes;
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, bCursed ? FColor::Red : FColor::Green,
		FString::Printf(TEXT("Kindred Sense: %d Cursed, %d Safe -> Classification: %s"),
			CursedVotes, SafeVotes, bCursed ? TEXT("Cursed") : TEXT("Safe")));

	UMaterialInterface* WinningMaterial = bCursed ? CursedMaterial : SafeMaterial;
	if (WinningMaterial)
	{
		if (UStaticMeshComponent* TargetMesh = Target->FindComponentByClass<UStaticMeshComponent>())
		{
			TargetMesh->SetMaterial(0, WinningMaterial);
		}
	}
}
