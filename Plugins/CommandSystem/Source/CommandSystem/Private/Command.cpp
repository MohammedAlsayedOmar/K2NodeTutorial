#include "Command.h"
#include "CommandSubsystem.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY_STATIC(LogCommand, Log, All);

void UCommand::Execute()
{
	if (bIsRunning)
	{
		return;
	}
	bIsRunning = true;

	// Keep the command alive while it runs: the outer does not hold a strong reference.
	if (UCommandSubsystem* Subsystem = UWorld::GetSubsystem<UCommandSubsystem>(GetWorld()))
	{
		Subsystem->Register(this);
	}
	else
	{
		UE_LOG(LogCommand, Warning, TEXT("%s has no world; nothing keeps it alive while it runs."), *GetName());
	}

	NativeExecute();
}

void UCommand::NativeExecute()
{
	ReceiveExecute();
}

void UCommand::FinishCommand(bool bSuccess)
{
	if (!bIsRunning)
	{
		return;
	}
	bIsRunning = false;

	// Broadcast before unregistering so listeners can still read the command's properties.
	OnCompleted.Broadcast(bSuccess);

	if (UCommandSubsystem* Subsystem = UWorld::GetSubsystem<UCommandSubsystem>(GetWorld()))
	{
		Subsystem->Unregister(this);
	}
}

UWorld* UCommand::GetWorld() const
{
	// The CDO has no world. Overriding GetWorld at all is what tells the editor
	// this class supports world-context functions.
	if (HasAnyFlags(RF_ClassDefaultObject) || !GetOuter())
	{
		return nullptr;
	}
	return GetOuter()->GetWorld();
}
