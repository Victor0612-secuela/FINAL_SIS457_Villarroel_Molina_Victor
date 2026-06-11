#include "ProyectilEnemigo.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AProyectilEnemigo::AProyectilEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	MallaProyectil = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaProyectil"));
	RootComponent = MallaProyectil;

	VelocidadProyectil = 1400.0f;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Cylinder.Cylinder'"));
	if (MeshAsset.Succeeded())
	{
		MallaProyectil->SetStaticMesh(MeshAsset.Object);
		MallaProyectil->SetWorldScale3D(FVector(0.4f, 0.1f, 0.1f));
	}
}

void AProyectilEnemigo::BeginPlay()
{
	Super::BeginPlay();
}

void AProyectilEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector NuevaPosicion = GetActorLocation();
	NuevaPosicion.X -= VelocidadProyectil * DeltaTime;
	SetActorLocation(NuevaPosicion);

	if (NuevaPosicion.X < -4000.0f || NuevaPosicion.X > 4000.0f)
	{
		Destroy();
	}
}