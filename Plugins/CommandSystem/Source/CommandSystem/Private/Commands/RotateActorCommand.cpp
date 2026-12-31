#include "Commands/RotateActorCommand.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

void URotateActorCommand::NativeExecute()
{
	UWorld* World = GetWorld();
	if (!Target || !World)
	{
		FinishCommand(false);
		return;
	}

	Start = Target->GetActorRotation();
	StartTime = World->GetTimeSeconds();
	World->GetTimerManager().SetTimer(TickHandle, this, &URotateActorCommand::Step, 1.f / 60.f, true);
}

void URotateActorCommand::Step()
{
	UWorld* World = GetWorld();
	if (!Target)
	{
		World->GetTimerManager().ClearTimer(TickHandle);
		FinishCommand(false);
		return;
	}

	const double Elapsed = World->GetTimeSeconds() - StartTime;
	const float Alpha = static_cast<float>(FMath::Clamp(Elapsed / FMath::Max(Duration, UE_KINDA_SMALL_NUMBER), 0.0, 1.0));
	// Lerp the delta rather than the absolute rotation so turns over 180 degrees keep their direction.
	Target->SetActorRotation(Start + DeltaRotation * Alpha);

	if (Alpha >= 1.f)
	{
		World->GetTimerManager().ClearTimer(TickHandle);
		FinishCommand(true);
	}
}
