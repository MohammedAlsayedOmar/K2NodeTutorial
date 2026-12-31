#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CommandSubsystem.generated.h"

class UCommand;

/** Holds strong references to running commands so they are not garbage collected mid-execution. */
UCLASS()
class COMMANDSYSTEM_API UCommandSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	void Register(UCommand* Command) { ActiveCommands.AddUnique(Command); }
	void Unregister(UCommand* Command) { ActiveCommands.Remove(Command); }

private:
	UPROPERTY()
	TArray<TObjectPtr<UCommand>> ActiveCommands;
};
