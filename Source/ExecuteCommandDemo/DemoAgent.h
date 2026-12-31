#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DemoAgent.generated.h"

class UStaticMeshComponent;

/** The demo's character: engine shapes for a body, driven by an AI controller so the Move To command can walk it. */
UCLASS()
class EXECUTECOMMANDDEMO_API ADemoAgent : public ACharacter
{
	GENERATED_BODY()

public:
	ADemoAgent();

private:
	UPROPERTY(VisibleAnywhere, Category = "Agent")
	TObjectPtr<UStaticMeshComponent> Body;

	UPROPERTY(VisibleAnywhere, Category = "Agent")
	TObjectPtr<UStaticMeshComponent> Head;

	/** Shows which way the agent faces. */
	UPROPERTY(VisibleAnywhere, Category = "Agent")
	TObjectPtr<UStaticMeshComponent> Visor;
};
