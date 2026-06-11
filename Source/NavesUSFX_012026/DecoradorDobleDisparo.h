#pragma once

#include "CoreMinimal.h"
#include "DecoradorBase.h"
#include "DecoradorDobleDisparo.generated.h"

UCLASS()
class NAVESUSFX_012026_API ADecoratorDobleDisparo : public ADecoratorBase
{
	GENERATED_BODY()

public:
	virtual void DecorarDisparo(FVector Ubicacion, FRotator Rotacion) override;
};