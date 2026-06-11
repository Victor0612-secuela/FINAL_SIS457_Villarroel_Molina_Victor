#include "DecoradorDisparoIzquierdo.h"
#include "NavesUSFX_012026Projectile.h"
#include "Engine/World.h"

void ADecoratorDisparoIzquierdo::DecorarDisparo(FVector Ubicacion, FRotator Rotacion)
{
	Super::DecorarDisparo(Ubicacion, Rotacion); //ejecuta lo que ya venia en cadena

	UWorld* const World = GetWorld();
	if (World)
	{
		FVector OffsetIzquierda = FRotationMatrix(Rotacion).GetUnitAxis(EAxis::Y) * -65.0f;

		World->SpawnActor<ANavesUSFX_012026Projectile>(Ubicacion + OffsetIzquierda, Rotacion);
	}
}