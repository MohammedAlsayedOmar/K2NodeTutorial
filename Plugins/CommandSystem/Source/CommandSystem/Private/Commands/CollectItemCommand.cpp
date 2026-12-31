#include "Commands/CollectItemCommand.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

void UCollectItemCommand::NativeExecute()
{
	UWorld* World = GetWorld();
	if (!Item || !World)
	{
		FinishCommand(false);
		return;
	}

	StartLocation = Item->GetActorLocation();
	StartScale = Item->GetActorScale3D();
	StartTime = World->GetTimeSeconds();
	World->GetTimerManager().SetTimer(TickHandle, this, &UCollectItemCommand::Step, 1.f / 60.f, true);
}

void UCollectItemCommand::Step()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		FinishCommand(false);
		return;
	}
	if (!Item)
	{
		World->GetTimerManager().ClearTimer(TickHandle);
		FinishCommand(false);
		return;
	}

	const double Elapsed = World->GetTimeSeconds() - StartTime;
	const double Alpha = FMath::Clamp(Elapsed / FMath::Max(Duration, UE_KINDA_SMALL_NUMBER), 0.0, 1.0);
	const double Eased = Alpha * Alpha; // accelerate into the collector

	const FVector EndLocation = Collector ? Collector->GetActorLocation() : StartLocation;
	Item->SetActorLocation(FMath::Lerp(StartLocation, EndLocation, Eased));
	Item->SetActorScale3D(StartScale * FMath::Max(1.0 - Eased, 0.01));

	if (Alpha >= 1.0)
	{
		World->GetTimerManager().ClearTimer(TickHandle);
		Item->SetActorHiddenInGame(true);
		Item->SetActorEnableCollision(false);
		FinishCommand(true);
	}
}
