#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Templates/SubclassOf.h"
#include "CommandLibrary.generated.h"

class UCommand;

UCLASS()
class COMMANDSYSTEM_API UCommandLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Factory called by the Execute Command node's expansion. Hidden from the action menu.
	 * The parameter names are looked up by name in UK2Node_ExecuteCommand::ExpandNode.
	 */
	UFUNCTION(BlueprintCallable, Category = "Command", meta = (BlueprintInternalUseOnly = "true"))
	static UCommand* CreateCommand(TSubclassOf<UCommand> CommandClass, UObject* Outer);
};
