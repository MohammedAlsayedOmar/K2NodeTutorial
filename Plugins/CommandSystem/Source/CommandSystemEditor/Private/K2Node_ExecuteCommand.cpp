#include "K2Node_ExecuteCommand.h"

#include "Command.h"
#include "CommandLibrary.h"
#include "EdGraphSchema_K2.h"
#include "K2Node_AddDelegate.h"
#include "K2Node_CallFunction.h"
#include "K2Node_CreateDelegate.h"
#include "K2Node_CustomEvent.h"
#include "K2Node_Self.h"
#include "Kismet2/CompilerResultsLog.h"
#include "KismetCompiler.h"
#include "KismetCompilerMisc.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(K2Node_ExecuteCommand)

#define LOCTEXT_NAMESPACE "K2Node_ExecuteCommand"

const FName UK2Node_ExecuteCommand::OnCompletedPinName(TEXT("OnCompleted"));
// Must match the parameter name of FCommandCompletedSignature: the generated
// custom event's output pin is found by this name.
const FName UK2Node_ExecuteCommand::SuccessPinName(TEXT("bSuccess"));

namespace ExecuteCommandPins
{
	// Parameter names of UCommandLibrary::CreateCommand.
	static const FName CreateClass(TEXT("CommandClass"));
	static const FName CreateOuter(TEXT("Outer"));
}

void UK2Node_ExecuteCommand::AllocateDefaultPins()
{
	Super::AllocateDefaultPins(); // exec, then, class, result, outer

	CreatePin(EGPD_Output, UEdGraphSchema_K2::PC_Exec, OnCompletedPinName);
	CreatePin(EGPD_Output, UEdGraphSchema_K2::PC_Boolean, SuccessPinName);
}

bool UK2Node_ExecuteCommand::IsSpawnVarPin(UEdGraphPin* Pin) const
{
	// Without this, the base class treats our extra pins as property pins and
	// removes or duplicates them when the user changes class.
	if (Pin->PinName == OnCompletedPinName || Pin->PinName == SuccessPinName)
	{
		return false;
	}
	return Super::IsSpawnVarPin(Pin);
}

UClass* UK2Node_ExecuteCommand::GetClassPinBaseClass() const
{
	return UCommand::StaticClass();
}

FText UK2Node_ExecuteCommand::GetBaseNodeTitle() const
{
	return LOCTEXT("BaseTitle", "Execute Command");
}

FText UK2Node_ExecuteCommand::GetDefaultNodeTitle() const
{
	return LOCTEXT("DefaultTitle", "Execute Command");
}

FText UK2Node_ExecuteCommand::GetNodeTitleFormat() const
{
	return LOCTEXT("TitleFormat", "Execute {ClassName}");
}

FText UK2Node_ExecuteCommand::GetTooltipText() const
{
	return LOCTEXT("Tooltip", "Creates a command, sets its exposed properties, executes it, and fires On Completed when it finishes.");
}

FText UK2Node_ExecuteCommand::GetMenuCategory() const
{
	return LOCTEXT("Category", "Commands");
}

FName UK2Node_ExecuteCommand::GetCornerIcon() const
{
	return TEXT("Graph.Latent.LatentIcon");
}

bool UK2Node_ExecuteCommand::IsCompatibleWithGraph(const UEdGraph* TargetGraph) const
{
	// The expansion creates a custom event, which only exists in event graphs (and macros used from them).
	const EGraphType GraphType = TargetGraph->GetSchema()->GetGraphType(TargetGraph);
	const bool bSupportsEvents = (GraphType == GT_Ubergraph || GraphType == GT_Macro);
	return bSupportsEvents && Super::IsCompatibleWithGraph(TargetGraph);
}

void UK2Node_ExecuteCommand::EarlyValidation(FCompilerResultsLog& MessageLog) const
{
	Super::EarlyValidation(MessageLog);

	const UEdGraphPin* ClassPin = GetClassPin();
	if (!ClassPin || ClassPin->LinkedTo.Num() > 0)
	{
		return; // A wired class is only known at runtime; CreateCommand guards it.
	}

	// A missing class is reported by ExpandNode.
	if (const UClass* CommandClass = GetClassToSpawn())
	{
		if (CommandClass->HasAnyClassFlags(CLASS_Abstract))
		{
			MessageLog.Error(*FText::Format(LOCTEXT("AbstractClass", "@@ uses abstract command class {0}. Pick a concrete subclass."),
				CommandClass->GetDisplayNameText()).ToString(), this);
		}
		else if (CommandClass->HasAnyClassFlags(CLASS_Deprecated))
		{
			MessageLog.Warning(*FText::Format(LOCTEXT("DeprecatedClass", "@@ uses deprecated command class {0}."),
				CommandClass->GetDisplayNameText()).ToString(), this);
		}
	}
}

void UK2Node_ExecuteCommand::ExpandNode(FKismetCompilerContext& CompilerContext, UEdGraph* SourceGraph)
{
	Super::ExpandNode(CompilerContext, SourceGraph);

	const UEdGraphSchema_K2* Schema = CompilerContext.GetSchema();

	// Read the class before any links move: GetClassToSpawn inspects the class pin's links.
	UEdGraphPin* ClassPin = GetClassPin();
	UClass* ClassToSpawn = GetClassToSpawn();
	if (!ClassPin || (ClassPin->LinkedTo.Num() == 0 && !ClassToSpawn))
	{
		CompilerContext.MessageLog.Error(*LOCTEXT("NoClass", "@@ needs a command class.").ToString(), this);
		BreakAllNodeLinks();
		return;
	}

	bool bSucceeded = true;

	// --- 1. Create the command: UCommandLibrary::CreateCommand(CommandClass, Outer) ---
	UK2Node_CallFunction* CallCreate = CompilerContext.SpawnIntermediateNode<UK2Node_CallFunction>(this, SourceGraph);
	CallCreate->FunctionReference.SetExternalMember(GET_FUNCTION_NAME_CHECKED(UCommandLibrary, CreateCommand), UCommandLibrary::StaticClass());
	CallCreate->AllocateDefaultPins();

	UEdGraphPin* CallClassPin = CallCreate->FindPin(ExecuteCommandPins::CreateClass);
	UEdGraphPin* CallOuterPin = CallCreate->FindPin(ExecuteCommandPins::CreateOuter);
	UEdGraphPin* CallResultPin = CallCreate->GetReturnValuePin();
	if (!CallClassPin || !CallOuterPin || !CallResultPin)
	{
		CompilerContext.MessageLog.Error(*LOCTEXT("MissingCreatePins", "ICE: CreateCommand signature does not match @@").ToString(), this);
		BreakAllNodeLinks();
		return;
	}

	bSucceeded &= CompilerContext.MovePinLinksToIntermediate(*GetExecPin(), *CallCreate->GetExecPin()).CanSafeConnect();
	bSucceeded &= CompilerContext.MovePinLinksToIntermediate(*ClassPin, *CallClassPin).CanSafeConnect();

	// Outer: use what the user connected, otherwise 'self'.
	UEdGraphPin* OuterPin = GetOuterPin();
	if (OuterPin && OuterPin->LinkedTo.Num() > 0)
	{
		bSucceeded &= CompilerContext.MovePinLinksToIntermediate(*OuterPin, *CallOuterPin).CanSafeConnect();
	}
	else
	{
		UK2Node_Self* SelfNode = CompilerContext.SpawnIntermediateNode<UK2Node_Self>(this, SourceGraph);
		SelfNode->AllocateDefaultPins();
		bSucceeded &= Schema->TryCreateConnection(SelfNode->FindPinChecked(UEdGraphSchema_K2::PN_Self), CallOuterPin);
	}

	// CreateCommand returns UCommand*; retype it to the picked class so downstream
	// wires (which expect e.g. UMoveActorCommand*) stay valid.
	UEdGraphPin* ResultPin = GetResultPin();
	CallResultPin->PinType = ResultPin->PinType;
	bSucceeded &= CompilerContext.MovePinLinksToIntermediate(*ResultPin, *CallResultPin).CanSafeConnect();

	// --- 2. Assign every ExposeOnSpawn pin the user filled in ---
	UEdGraphPin* LastThen = FKismetCompilerUtilities::GenerateAssignmentNodes(
		CompilerContext, SourceGraph, CallCreate, this, CallResultPin,
		ClassToSpawn ? ClassToSpawn : GetClassPinBaseClass(), CallClassPin);
	if (!LastThen)
	{
		bSucceeded = false;
		LastThen = CallCreate->GetThenPin();
	}

	// --- 3. Bind OnCompleted to an intermediate custom event, before Execute so instant commands are heard ---
	FMulticastDelegateProperty* DelegateProperty = FindFProperty<FMulticastDelegateProperty>(
		UCommand::StaticClass(), GET_MEMBER_NAME_CHECKED(UCommand, OnCompleted));
	check(DelegateProperty);

	UK2Node_AddDelegate* AddDelegateNode = CompilerContext.SpawnIntermediateNode<UK2Node_AddDelegate>(this, SourceGraph);
	AddDelegateNode->SetFromProperty(DelegateProperty, /*bSelfContext*/ false, DelegateProperty->GetOwnerClass());
	AddDelegateNode->AllocateDefaultPins();
	bSucceeded &= Schema->TryCreateConnection(CallResultPin, AddDelegateNode->FindPinChecked(UEdGraphSchema_K2::PN_Self));
	bSucceeded &= Schema->TryCreateConnection(LastThen, AddDelegateNode->GetExecPin());
	LastThen = AddDelegateNode->GetThenPin();

	// The event's name must be unique per node instance, or two nodes in one graph collide.
	UK2Node_CustomEvent* CompletedEvent = CompilerContext.SpawnIntermediateNode<UK2Node_CustomEvent>(this, SourceGraph);
	CompletedEvent->CustomFunctionName = *FString::Printf(TEXT("OnCommandCompleted_%s"), *CompilerContext.GetGuid(this));
	CompletedEvent->AllocateDefaultPins();

	// Give the event the delegate's parameters as output pins (here: bSuccess).
	if (UFunction* Signature = AddDelegateNode->GetDelegateSignature())
	{
		for (TFieldIterator<FProperty> It(Signature); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
		{
			if (!It->HasAnyPropertyFlags(CPF_OutParm) || It->HasAnyPropertyFlags(CPF_ReferenceParm))
			{
				FEdGraphPinType PinType;
				bSucceeded &= Schema->ConvertPropertyToPinType(*It, PinType);
				bSucceeded &= (CompletedEvent->CreateUserDefinedPin(It->GetFName(), PinType, EGPD_Output) != nullptr);
			}
		}
	}
	else
	{
		bSucceeded = false;
	}

	// Feed the bind node through a Create Event node targeting self. Linking the event's
	// delegate output pin directly fails during expansion because the event's function
	// doesn't exist yet; UK2Node_BaseAsyncTask uses the same workaround.
	{
		UK2Node_Self* SelfNode = CompilerContext.SpawnIntermediateNode<UK2Node_Self>(this, SourceGraph);
		SelfNode->AllocateDefaultPins();

		UK2Node_CreateDelegate* CreateDelegateNode = CompilerContext.SpawnIntermediateNode<UK2Node_CreateDelegate>(this, SourceGraph);
		CreateDelegateNode->AllocateDefaultPins();
		bSucceeded &= Schema->TryCreateConnection(AddDelegateNode->GetDelegatePin(), CreateDelegateNode->GetDelegateOutPin());
		bSucceeded &= Schema->TryCreateConnection(SelfNode->FindPinChecked(UEdGraphSchema_K2::PN_Self), CreateDelegateNode->GetObjectInPin());
		CreateDelegateNode->SetFunction(CompletedEvent->CustomFunctionName);
	}

	// Route the event to the node's async outputs.
	bSucceeded &= CompilerContext.MovePinLinksToIntermediate(*GetOnCompletedPin(), *CompletedEvent->FindPinChecked(UEdGraphSchema_K2::PN_Then)).CanSafeConnect();
	if (UEdGraphPin* EventSuccessPin = CompletedEvent->FindPin(SuccessPinName))
	{
		bSucceeded &= CompilerContext.MovePinLinksToIntermediate(*GetSuccessPin(), *EventSuccessPin).CanSafeConnect();
	}
	else
	{
		bSucceeded = false;
	}

	// --- 4. Execute; the node's Then pin continues right after it ---
	UK2Node_CallFunction* CallExecute = CompilerContext.SpawnIntermediateNode<UK2Node_CallFunction>(this, SourceGraph);
	CallExecute->FunctionReference.SetExternalMember(GET_FUNCTION_NAME_CHECKED(UCommand, Execute), UCommand::StaticClass());
	CallExecute->AllocateDefaultPins();

	bSucceeded &= Schema->TryCreateConnection(CallResultPin, CallExecute->FindPinChecked(UEdGraphSchema_K2::PN_Self));
	bSucceeded &= Schema->TryCreateConnection(LastThen, CallExecute->GetExecPin());
	bSucceeded &= CompilerContext.MovePinLinksToIntermediate(*GetThenPin(), *CallExecute->GetThenPin()).CanSafeConnect();

	BreakAllNodeLinks();

	if (!bSucceeded)
	{
		CompilerContext.MessageLog.Error(*LOCTEXT("ExpandFailed", "ICE: Execute Command failed to expand @@").ToString(), this);
	}
}

#undef LOCTEXT_NAMESPACE
