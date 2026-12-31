#include "Commands/MoveActorCommand.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

void UMoveActorCommand::NativeExecute()
{
	UWorld* World = GetWorld();
	if (!Target || !World)
	{
		FinishCommand(false);
		return;
	}

	Start = Target->GetActorLocation();
	StartTime = World->GetTimeSeconds();
	World->GetTimerManager().SetTimer(TickHandle, this, &UMoveActorCommand::Step, 1.f / 60.f, true);
}

void UMoveActorCommand::Step()
{
	UWorld* World = GetWorld();
	if (!Target)
	{
		World->GetTimerManager().ClearTimer(TickHandle);
		FinishCommand(false);
		return;
	}

	const double Elapsed = World->GetTimeSeconds() - StartTime;
	const double Alpha = FMath::Clamp(Elapsed / FMath::Max(Duration, UE_KINDA_SMALL_NUMBER), 0.0, 1.0);
	Target->SetActorLocation(FMath::Lerp(Start, Destination, Alpha));

	if (Alpha >= 1.0)
	{
		World->GetTimerManager().ClearTimer(TickHandle);
		FinishCommand(true);
	}
}
