#include "Commands/HackTerminalCommand.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"
#include "Particles/ParticleSystemComponent.h"

void UHackTerminalCommand::NativeExecute()
{
	UWorld* World = GetWorld();
	if (!Terminal || !World)
	{
		FinishCommand(false);
		return;
	}

	if (Effect)
	{
		EffectComponent = UGameplayStatics::SpawnEmitterAtLocation(World, Effect, Terminal->GetActorTransform());
	}

	World->GetTimerManager().SetTimer(FinishHandle, this, &UHackTerminalCommand::Finish, FMath::Max(Duration, 0.01f), false);
}

void UHackTerminalCommand::Finish()
{
	if (EffectComponent)
	{
		EffectComponent->DestroyComponent();
		EffectComponent = nullptr;
	}

	// FRand is in [0, 1): a chance of 1 always succeeds, 0 always fails.
	const bool bSuccess = Terminal != nullptr && FMath::FRand() < SuccessChance;
	FinishCommand(bSuccess);
}
