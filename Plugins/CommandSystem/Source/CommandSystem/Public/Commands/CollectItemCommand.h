#pragma once

#include "CoreMinimal.h"
#include "Command.h"
#include "TimerManager.h"
#include "CollectItemCommand.generated.h"

/**
 * Pulls an item into the collector while shrinking it, then hides it.
 * Without a collector the item shrinks where it is.
 */
UCLASS(DisplayName = "Collect Item")
class COMMANDSYSTEM_API UCollectItemCommand : public UCommand
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	TObjectPtr<AActor> Item;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	TObjectPtr<AActor> Collector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	float Duration = 0.5f;

protected:
	virtual void NativeExecute() override;

private:
	void Step();

	FVector StartLocation = FVector::ZeroVector;
	FVector StartScale = FVector::OneVector;
	double StartTime = 0.0;
	FTimerHandle TickHandle;
};
