#pragma once

#include "CoreMinimal.h"
#include "K2Node_ConstructObjectFromClass.h"
#include "K2Node_ExecuteCommand.generated.h"

/**
 * Creates a UCommand of the picked class, assigns its ExposeOnSpawn properties,
 * executes it, and fires On Completed when the command calls FinishCommand.
 *
 * Expands at compile time into:
 *   CreateCommand -> property setters -> bind OnCompleted to a custom event -> Execute
 */
UCLASS()
class COMMANDSYSTEMEDITOR_API UK2Node_ExecuteCommand : public UK2Node_ConstructObjectFromClass
{
	GENERATED_BODY()

public:
	//~ Begin UEdGraphNode Interface
	virtual void AllocateDefaultPins() override;
	virtual FText GetTooltipText() const override;
	virtual bool IsCompatibleWithGraph(const UEdGraph* TargetGraph) const override;
	//~ End UEdGraphNode Interface

	//~ Begin UK2Node Interface
	virtual FText GetMenuCategory() const override;
	virtual FName GetCornerIcon() const override;
	virtual void ExpandNode(FKismetCompilerContext& CompilerContext, UEdGraph* SourceGraph) override;
	virtual void EarlyValidation(FCompilerResultsLog& MessageLog) const override;
	//~ End UK2Node Interface

	//~ Begin UK2Node_ConstructObjectFromClass Interface
	virtual bool IsSpawnVarPin(UEdGraphPin* Pin) const override;
	virtual bool UseWorldContext() const override { return false; }
	virtual bool UseOuter() const override { return true; }
	//~ End UK2Node_ConstructObjectFromClass Interface

protected:
	//~ Begin UK2Node_ConstructObjectFromClass Interface
	virtual FText GetBaseNodeTitle() const override;
	virtual FText GetDefaultNodeTitle() const override;
	virtual FText GetNodeTitleFormat() const override;
	virtual UClass* GetClassPinBaseClass() const override;
	//~ End UK2Node_ConstructObjectFromClass Interface

private:
	static const FName OnCompletedPinName;
	static const FName SuccessPinName;

	UEdGraphPin* GetOnCompletedPin() const { return FindPinChecked(OnCompletedPinName); }
	UEdGraphPin* GetSuccessPin() const { return FindPinChecked(SuccessPinName); }
};
