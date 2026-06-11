#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BuilderBase.h"
#include "DirectorBase.generated.h"

UCLASS()
class NAVESUSFX_012026_API ADirectorBase : public AActor
{
	GENERATED_BODY()

public:
	ADirectorBase();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	void SetConstructor(AActor* Constructor);
	void OrdenarConstruccion();
	class ABaseDefensiva* GetBaseEntregada();

private:
	IBuilderBase* BuilderAsignado;
};