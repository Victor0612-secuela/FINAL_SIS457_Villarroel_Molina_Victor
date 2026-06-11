#include "DecoradorDobleDisparo.h"
#include "NavesUSFX_012026Projectile.h"
#include "Engine/World.h"

void ADecoratorDobleDisparo::DecorarDisparo(FVector Ubicacion, FRotator Rotacion)
{
	Super::DecorarDisparo(Ubicacion, Rotacion);


	UWorld* const World = GetWorld();
	if (World)
	{
		FVector OffsetDerecha = FRotationMatrix(Rotacion).GetUnitAxis(EAxis::Y) * 65.0f;
		World->SpawnActor<ANavesUSFX_012026Projectile>(Ubicacion + OffsetDerecha, Rotacion);
	}
}