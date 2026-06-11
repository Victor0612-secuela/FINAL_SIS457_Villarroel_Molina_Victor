#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BuilderBase.h"
#include "BuilderBaseAlfa.generated.h"

class ABaseDefensiva;

UCLASS()
class NAVESUSFX_012026_API ABuilderBaseAlfa : public AActor, public IBuilderBase
{
	GENERATED_BODY()

public:
	ABuilderBaseAlfa();

protected:
	virtual void BeginPlay() override;

public:

	virtual void BuildNucleo() override;
	virtual void BuildBarricadasFijas() override;
	virtual void BuildDefensasMoviles() override;
	virtual void BuildZonaPotenciadores() override;
	virtual ABaseDefensiva* GetBaseDefensiva() override;

private:
	UPROPERTY()
	ABaseDefensiva* BaseDefensivaEnConstruccion;

	FVector PosicionCentral;
};