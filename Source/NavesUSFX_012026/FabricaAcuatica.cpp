
#include "FabricaAcuatica.h"
#include "Engine/World.h"
#include "EnemigoAcuatico.h"

AFabricaAcuatica::AFabricaAcuatica()
{
	PrimaryActorTick.bCanEverTick = false;
}

AEnemigo* AFabricaAcuatica::CreateEnemigo(FVector PosicionSpawn)
{
	UWorld* const World = GetWorld();
	if (!World) return nullptr;

	int32 RandomTipo = FMath::RandRange(0, 2);
	AEnemigo* NuevaNave = nullptr;

	if (RandomTipo == 0) NuevaNave = World->SpawnActor<AEABarco>(AEABarco::StaticClass(), PosicionSpawn, FRotator::ZeroRotator);
	else if (RandomTipo == 1) NuevaNave = World->SpawnActor<AEALancha>(AEALancha::StaticClass(), PosicionSpawn, FRotator::ZeroRotator);
	else NuevaNave = World->SpawnActor<AEAMotoAcuatica>(AEAMotoAcuatica::StaticClass(), PosicionSpawn, FRotator::ZeroRotator);

	if (NuevaNave)
	{
		NuevaNave->SetFabricaOrigen(this);
	}
	return NuevaNave;
}

void AFabricaAcuatica::MoverEnemigo(AEnemigo* Nave, float DeltaTime)
{
	if (!Nave) return;

	FVector NuevaPos = Nave->GetActorLocation();

	
	NuevaPos.Y += Nave->GetVelocidad() * DeltaTime;
	NuevaPos.X = Nave->GetPosicionInicial().X + (FMath::Sin(Nave->GetTiempo() * 5.0f) * 80.0f);

	Nave->SetActorLocation(NuevaPos);
}