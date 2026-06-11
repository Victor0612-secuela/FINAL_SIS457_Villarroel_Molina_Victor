#include "EstadoFormacion.h"
#include "Enemigo.h"

void UEstadoFormacion::EjecutarEstado(AEnemigo* Nave, float DeltaTime)
{
	if (!Nave) return;

	FVector PosActual = Nave->GetActorLocation();
	FVector Destino = Nave->GetPosicionDestinoFormacion();

	if (!PosActual.Equals(Destino, 5.0f))
	{
		FVector Direccion = (Destino - PosActual).GetSafeNormal();
		PosActual += Direccion * 500.0f * DeltaTime;
		Nave->SetActorLocation(PosActual);
	}
	else
	{
		Nave->SetbLlegoADestino(true);
		Nave->SetPosicionInicial(Nave->GetActorLocation());
	}
}