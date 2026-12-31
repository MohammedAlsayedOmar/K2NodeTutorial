#include "DemoAgent.h"

#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UObject/ConstructorHelpers.h"

ADemoAgent::ADemoAgent()
{
	GetCapsuleComponent()->InitCapsuleSize(34.f, 90.f);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));

	// The engine shapes are 100 cm with the pivot in the middle; the capsule's bottom is at Z -90.
	const auto AddShape = [this](FName Name, UStaticMesh* BodyMesh, const FVector& Location, const FVector& Scale)
	{
		UStaticMeshComponent* Shape = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Shape->SetupAttachment(GetCapsuleComponent());
		Shape->SetStaticMesh(BodyMesh);
		Shape->SetRelativeLocation(Location);
		Shape->SetRelativeScale3D(Scale);
		Shape->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Shape->SetCanEverAffectNavigation(false);
		return Shape;
	};
	Body = AddShape(TEXT("Body"), Cylinder.Object, FVector(0.f, 0.f, -30.f), FVector(0.55f, 0.55f, 1.2f));
	Head = AddShape(TEXT("Head"), Sphere.Object, FVector(0.f, 0.f, 55.f), FVector(0.45f));
	Visor = AddShape(TEXT("Visor"), Cube.Object, FVector(18.f, 0.f, 58.f), FVector(0.14f, 0.3f, 0.09f));

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->MaxWalkSpeed = 350.f;
	Movement->bOrientRotationToMovement = true;
	Movement->RotationRate = FRotator(0.f, 540.f, 0.f);
	Movement->GetNavMovementProperties()->bUseAccelerationForPaths = true; // eases in and out instead of snapping to speed

	bUseControllerRotationYaw = false;
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = AAIController::StaticClass();
}
