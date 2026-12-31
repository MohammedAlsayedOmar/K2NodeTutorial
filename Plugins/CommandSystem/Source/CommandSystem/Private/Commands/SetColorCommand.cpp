#include "Commands/SetColorCommand.h"
#include "Components/MeshComponent.h"
#include "GameFramework/Actor.h"

void USetColorCommand::NativeExecute()
{
	if (!Target)
	{
		FinishCommand(false);
		return;
	}

	TArray<UMeshComponent*> Meshes;
	Target->GetComponents(Meshes);
	for (UMeshComponent* Mesh : Meshes)
	{
		// Creates dynamic material instances on demand.
		Mesh->SetVectorParameterValueOnMaterials(ParameterName, FVector(Color));
	}

	FinishCommand(Meshes.Num() > 0);
}
