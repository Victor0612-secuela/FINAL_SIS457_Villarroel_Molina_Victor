
#include "FabricaTerrestre.h"
#include "Engine/World.h"
#include "EnemigoTerrestre.h"

AFabricaTerrestre::AFabricaTerrestre()
{
	PrimaryActorTick.bCanEverTick = false;
}

AEnemigo* AFabricaTerrestre::CreateEnemigo(FVector PosicionSpawn)
{
	UWorld* const World = GetWorld();
	if (!World) return nullptr;

	int32 RandomTipo = FMath::RandRange(0, 3);
	AEnemigo* NuevaNave = nullptr;

	if (RandomTipo == 0) NuevaNave = World->SpawnActor<AETSoldado>(AETSoldado::StaticClass(), PosicionSpawn, FRotator::ZeroRotator);
	else if (RandomTipo == 1) NuevaNave = World->SpawnActor<AETTanque>(AETTanque::StaticClass(), PosicionSpawn, FRotator::ZeroRotator);
	else if (RandomTipo == 2) NuevaNave = World->SpawnActor<AETCamion>(AETCamion::StaticClass(), PosicionSpawn, FRotator::ZeroRotator);
	else NuevaNave = World->SpawnActor<AETBlindado>(AETBlindado::StaticClass(), PosicionSpawn, FRotator::ZeroRotator);

	if (NuevaNave)
	{
		NuevaNave->SetFabricaOrigen(this);
	}
	return NuevaNave;
}

void AFabricaTerrestre::MoverEnemigo(AEnemigo* Nave, float DeltaTime)
{
	if (!Nave) return;

	FVector NuevaPos = Nave->GetActorLocation();

	NuevaPos.Y += Nave->GetVelocidad() * DeltaTime;

	Nave->SetActorLocation(NuevaPos);
}