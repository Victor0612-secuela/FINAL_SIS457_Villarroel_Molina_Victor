#include "DecoradorBase.h"

ADecoratorBase::ADecoratorBase()
{
	PrimaryActorTick.bCanEverTick = false;
	JugadorEnvoltorio = nullptr;
}

void ADecoratorBase::SetJugador(IIJugador* NuevoJugador)
{
	JugadorEnvoltorio = NuevoJugador;
}

void ADecoratorBase::DecorarDisparo(FVector Ubicacion, FRotator Rotacion)
{
	
	if (JugadorEnvoltorio)
	{
		JugadorEnvoltorio->DecorarDisparo(Ubicacion, Rotacion);
	}
}