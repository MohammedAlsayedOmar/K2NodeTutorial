#pragma once

#include "CoreMinimal.h"
#include "Command.h"
#include "TimerManager.h"
#include "RotateActorCommand.generated.h"

/** Rotates an actor by a relative amount over a duration. */
UCLASS(DisplayName = "Rotate Actor")
class COMMANDSYSTEM_API URotateActorCommand : public UCommand
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	TObjectPtr<AActor> Target;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	FRotator DeltaRotation = FRotator(0.f, 90.f, 0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	float Duration = 1.f;

protected:
	virtual void NativeExecute() override;

private:
	void Step();

	FRotator Start = FRotator::ZeroRotator;
	double StartTime = 0.0;
	FTimerHandle TickHandle;
};
