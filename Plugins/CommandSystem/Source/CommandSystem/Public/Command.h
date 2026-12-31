#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Command.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCommandCompletedSignature, bool, bSuccess);

/**
 * Base class for commands run by the Execute Command node.
 * Subclasses override NativeExecute (C++) or implement the Execute event (Blueprint),
 * and must call FinishCommand exactly once, including on failure paths.
 */
UCLASS(Abstract, Blueprintable, BlueprintType)
class COMMANDSYSTEM_API UCommand : public UObject
{
	GENERATED_BODY()

public:
	/** Starts the command. Called by the Execute Command node after properties are set. */
	UFUNCTION(BlueprintCallable, Category = "Command")
	void Execute();

	/** Every command must call this exactly once when it is done. */
	UFUNCTION(BlueprintCallable, Category = "Command")
	void FinishCommand(bool bSuccess = true);

	UFUNCTION(BlueprintPure, Category = "Command")
	bool IsRunning() const { return bIsRunning; }

	UPROPERTY(BlueprintAssignable, Category = "Command")
	FCommandCompletedSignature OnCompleted;

	// Lets Blueprint subclasses use world functions (Delay, timers, Get Player Pawn...)
	virtual UWorld* GetWorld() const override;

protected:
	/** C++ commands override this. The default calls the Blueprint Execute event. */
	virtual void NativeExecute();

	/** Blueprint commands implement this event. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Command", meta = (DisplayName = "Execute"))
	void ReceiveExecute();

private:
	bool bIsRunning = false;
};
