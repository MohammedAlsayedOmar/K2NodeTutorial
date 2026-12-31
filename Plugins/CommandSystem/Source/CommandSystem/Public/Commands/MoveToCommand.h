#pragma once

#include "CoreMinimal.h"
#include "Command.h"
#include "AITypes.h"
#include "Navigation/PathFollowingComponent.h"
#include "MoveToCommand.generated.h"

class AAIController;

/** Walks a pawn to a destination on the navmesh with its AI controller. Finishes when it arrives. */
UCLASS(DisplayName = "Move To")
class COMMANDSYSTEM_API UMoveToCommand : public UCommand
{
	GENERATED_BODY()

public:
	/** Needs an AI controller (Auto Possess AI) and a navmesh under it. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	TObjectPtr<APawn> Target;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command", meta = (ExposeOnSpawn = true))
	FVector Destination = FVector::ZeroVector;

protected:
	virtual void NativeExecute() override;

private:
	UFUNCTION()
	void OnMoveCompleted(FAIRequestID RequestID, EPathFollowingResult::Type Result);

	TWeakObjectPtr<AAIController> Controller;
	FAIRequestID MoveId;
};
