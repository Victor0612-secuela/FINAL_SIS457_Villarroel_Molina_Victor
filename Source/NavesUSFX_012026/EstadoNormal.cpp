
#include "EstadoNormal.h"
#include "Enemigo.h"
#include "IEnemigoFactory.h"



void UEstadoNormal::EjecutarEstado(AEnemigo* Nave, float DeltaTime)
{
	if (!Nave) return;

	Nave->SumarTiempo(DeltaTime);

	if (Nave->GetFabricaOrigen())
	{
		Nave->GetFabricaOrigen()->MoverEnemigo(Nave, DeltaTime);
	}
	else
	{
		Nave->Mover(DeltaTime);
	}
}

