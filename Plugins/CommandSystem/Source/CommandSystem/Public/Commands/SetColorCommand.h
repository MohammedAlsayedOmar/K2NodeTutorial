#pragma once

#include "CoreMinimal.h"
#include "Command.h"
#include "SetColorCommand.generated.h"

/**
 * Sets a vector parameter on every mesh of an actor. Finishes instantly, so its
 * On Completed fires before the node's Then pin continues.
 */
UCLASS(DisplayName = "Set Color")
class COMMANDSYSTEM_API USetColorCommand : public UCommand
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	TObjectPtr<AActor> Target;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	FLinearColor Color = FLinearColor::Red;

	/** Name of the vector parameter on the target's materials. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	FName ParameterName = TEXT("Color");

protected:
	virtual void NativeExecute() override;
};
