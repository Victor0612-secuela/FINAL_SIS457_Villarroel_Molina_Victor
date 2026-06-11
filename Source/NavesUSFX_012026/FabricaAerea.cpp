#include "FabricaAerea.h"
#include "Engine/World.h"
#include "EnemigoAereo.h"

AFabricaAerea::AFabricaAerea()
{
	PrimaryActorTick.bCanEverTick = false;
}

AEnemigo* AFabricaAerea::CreateEnemigo(FVector PosicionSpawn)
{
	UWorld* const World = GetWorld();
	if (!World) return nullptr;

	int32 RandomTipo = FMath::RandRange(0, 2);
	AEnemigo* NuevaNave = nullptr;

	if (RandomTipo == 0) NuevaNave = World->SpawnActor<AEAHelicoptero>(AEAHelicoptero::StaticClass(), PosicionSpawn, FRotator::ZeroRotator);
	else if (RandomTipo == 1) NuevaNave = World->SpawnActor<AEAAvion>(AEAAvion::StaticClass(), PosicionSpawn, FRotator::ZeroRotator);
	else NuevaNave = World->SpawnActor<AEADron>(AEADron::StaticClass(), PosicionSpawn, FRotator::ZeroRotator);

	if (NuevaNave)
	{
		NuevaNave->SetFabricaOrigen(this);
	}
	return NuevaNave;
}

void AFabricaAerea::MoverEnemigo(AEnemigo* Nave, float DeltaTime)
{
	if (!Nave) return;

	FVector NuevaPos = Nave->GetActorLocation();

	NuevaPos.Y += Nave->GetVelocidad() * DeltaTime;
	NuevaPos.Z = Nave->GetPosicionInicial().Z + (FMath::Sin(Nave->GetTiempo() * 3.0f) * 60.0f);

	Nave->SetActorLocation(NuevaPos);
}