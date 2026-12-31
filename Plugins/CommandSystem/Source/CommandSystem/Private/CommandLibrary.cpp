#include "CommandLibrary.h"
#include "Command.h"

UCommand* UCommandLibrary::CreateCommand(TSubclassOf<UCommand> CommandClass, UObject* Outer)
{
	if (!CommandClass)
	{
		FFrame::KismetExecutionMessage(TEXT("Execute Command: no command class."), ELogVerbosity::Warning);
		return nullptr;
	}
	if (CommandClass->HasAnyClassFlags(CLASS_Abstract))
	{
		FFrame::KismetExecutionMessage(*FString::Printf(TEXT("Execute Command: %s is abstract."), *CommandClass->GetName()), ELogVerbosity::Warning);
		return nullptr;
	}
	if (!Outer)
	{
		FFrame::KismetExecutionMessage(TEXT("Execute Command: no outer."), ELogVerbosity::Warning);
		return nullptr;
	}
	return NewObject<UCommand>(Outer, CommandClass);
}
