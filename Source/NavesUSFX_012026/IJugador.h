#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "IJugador.generated.h"

UINTERFACE(MinimalAPI)
class UIJugador : public UInterface
{
	GENERATED_BODY()
};

class NAVESUSFX_012026_API IIJugador
{
	GENERATED_BODY()

public:
	
	virtual void DecorarDisparo(FVector Ubicacion, FRotator Rotacion) = 0;
};