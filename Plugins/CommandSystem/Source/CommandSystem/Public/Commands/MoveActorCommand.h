#pragma once

#include "CoreMinimal.h"
#include "Command.h"
#include "TimerManager.h"
#include "MoveActorCommand.generated.h"

/** Moves an actor to a destination over a duration. */
UCLASS(DisplayName = "Move Actor")
class COMMANDSYSTEM_API UMoveActorCommand : public UCommand
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	TObjectPtr<AActor> Target;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	FVector Destination = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	float Duration = 1.f;

protected:
	virtual void NativeExecute() override;

private:
	void Step();

	FVector Start = FVector::ZeroVector;
	double StartTime = 0.0;
	FTimerHandle TickHandle;
};
