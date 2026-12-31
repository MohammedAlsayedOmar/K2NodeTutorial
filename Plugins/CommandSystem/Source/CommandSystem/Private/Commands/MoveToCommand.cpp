#include "Commands/MoveToCommand.h"
#include "AIController.h"
#include "GameFramework/Pawn.h"

void UMoveToCommand::NativeExecute()
{
	AAIController* AI = Target ? Cast<AAIController>(Target->GetController()) : nullptr;
	if (!AI)
	{
		FinishCommand(false);
		return;
	}

	// Walk right onto the spot (5 cm), and if the spot is inside furniture, go to the nearest walkable point.
	const EPathFollowingRequestResult::Type Request = AI->MoveToLocation(Destination, /*AcceptanceRadius*/ 5.f,
		/*bStopOnOverlap*/ false, /*bUsePathfinding*/ true, /*bProjectDestinationToNavigation*/ true);
	if (Request == EPathFollowingRequestResult::AlreadyAtGoal)
	{
		FinishCommand(true);
		return;
	}
	if (Request == EPathFollowingRequestResult::Failed)
	{
		FinishCommand(false);
		return;
	}

	// The move runs on the controller; we only wait for it to report back.
	Controller = AI;
	MoveId = AI->GetCurrentMoveRequestID();
	AI->ReceiveMoveCompleted.AddDynamic(this, &UMoveToCommand::OnMoveCompleted);
}

void UMoveToCommand::OnMoveCompleted(FAIRequestID RequestID, EPathFollowingResult::Type Result)
{
	if (!RequestID.IsEquivalent(MoveId))
	{
		return;
	}

	if (AAIController* AI = Controller.Get())
	{
		AI->ReceiveMoveCompleted.RemoveDynamic(this, &UMoveToCommand::OnMoveCompleted);
	}
	Controller.Reset();

	FinishCommand(Result == EPathFollowingResult::Success);
}
