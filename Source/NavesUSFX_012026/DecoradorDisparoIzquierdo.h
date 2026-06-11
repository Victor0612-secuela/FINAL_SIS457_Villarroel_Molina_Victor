#pragma once

#include "CoreMinimal.h"
#include "DecoradorBase.h"
#include "DecoradorDisparoIzquierdo.generated.h"

UCLASS()
class NAVESUSFX_012026_API ADecoratorDisparoIzquierdo : public ADecoratorBase
{
	GENERATED_BODY()

public:
	virtual void DecorarDisparo(FVector Ubicacion, FRotator Rotacion) override;
};