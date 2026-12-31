#pragma once

#include "CoreMinimal.h"
#include "Command.h"
#include "TimerManager.h"
#include "HackTerminalCommand.generated.h"

class UParticleSystem;
class UParticleSystemComponent;

/**
 * Hacks a terminal for a duration, playing an effect on it while it works.
 * Finishes with Success = false when the hack fails (see Success Chance).
 */
UCLASS(DisplayName = "Hack Terminal")
class COMMANDSYSTEM_API UHackTerminalCommand : public UCommand
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	TObjectPtr<AActor> Terminal;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	float Duration = 2.f;

	/** 1 always succeeds, 0 always fails. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true, ClampMin = "0", ClampMax = "1"))
	float SuccessChance = 1.f;

	/** Optional effect played on the terminal while the hack runs. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	TObjectPtr<UParticleSystem> Effect;

protected:
	virtual void NativeExecute() override;

private:
	void Finish();

	UPROPERTY()
	TObjectPtr<UParticleSystemComponent> EffectComponent;

	FTimerHandle FinishHandle;
};
