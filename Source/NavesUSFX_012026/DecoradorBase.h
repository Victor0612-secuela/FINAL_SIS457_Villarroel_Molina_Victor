#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IJugador.h"
#include "DecoradorBase.generated.h"

UCLASS(Abstract)
class NAVESUSFX_012026_API ADecoratorBase : public AActor, public IIJugador
{
	GENERATED_BODY()

public:
	ADecoratorBase();

protected:
	IIJugador* JugadorEnvoltorio;

public:

	void SetJugador(IIJugador* NuevoJugador);
	IIJugador* GetJugadorEnvoltorio() const { return JugadorEnvoltorio; }
	virtual void DecorarDisparo(FVector Ubicacion, FRotator Rotacion) override;
};