#include "Enemigo.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "IEnemigoFactory.h" 
#include "Publisher.h"
#include "ProyectilEnemigo.h"
#include "NavesUSFX_012026Pawn.h"
#include "EstadoEnemigo.h"
#include "EngineUtils.h"
#include "Engine/World.h"

AEnemigo::AEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	FabricaOrigen = nullptr;
	PublisherObjetivo = nullptr;
	JugadorObjetivo = nullptr;
	EstadoActual = nullptr;

	RadioDeteccion = 1800.0f;
	CooldownDisparo = 1.2f;
	UltimoTiempoDisparo = 0.0f;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	if (MeshAsset.Succeeded()) {
		MallaEnemigo->SetStaticMesh(MeshAsset.Object);
	}
}

void AEnemigo::BeginPlay()
{
	Super::BeginPlay();
	PosicionInicial = GetActorLocation();

}

void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!PublisherObjetivo || !JugadorObjetivo)
	{
		UWorld* Mundo = GetWorld();
		if (Mundo)
		{
			for (TActorIterator<ANavesUSFX_012026Pawn> It(Mundo); It; ++It)
			{
				JugadorObjetivo = *It;

				if (JugadorObjetivo && JugadorObjetivo->GetControladorPublicador())
				{
					SetPublisher(JugadorObjetivo->GetControladorPublicador());
					break;
				}
			}
		}
	}

	if (EstadoActual)
	{
		EstadoActual->EjecutarEstado(this, DeltaTime);
	}

}

void AEnemigo::Mover(float DeltaTime)
{
	FVector NuevaPos = GetActorLocation();
	NuevaPos.Y += Velocidad * DeltaTime;
	SetActorLocation(NuevaPos);
}

void AEnemigo::SetFabricaOrigen(IIEnemigoFactory* NuevaFabrica)
{
	FabricaOrigen = NuevaFabrica;
}

void AEnemigo::Desaparecer()
{
	Destroy();
}

void AEnemigo::SetPosicionDestinoFormacion(FVector NuevaPosicion)
{
	PosicionDestinoFormacion = NuevaPosicion;
}

bool AEnemigo::GetbLlegoADestino() const
{
	return bLlegoADestino;
}

void AEnemigo::SetPublisher(APublisher* Publisher)
{
	if (Publisher)
	{
		PublisherObjetivo = Cast<AActor>(Publisher);
		Publisher->Subscribe(this);
	}
}

void AEnemigo::Destroyed()
{
	Super::Destroyed();
	if (PublisherObjetivo)
	{
		APublisher* Pub = Cast<APublisher>(PublisherObjetivo);
		if (Pub)
		{
			Pub->UnSubscribe(this);
		}
	}
}

void AEnemigo::Update(APublisher* Publisher)
{
	if (!Publisher || !JugadorObjetivo) return;

	float Distancia = FVector::Dist(GetActorLocation(), JugadorObjetivo->GetActorLocation());

	if (Distancia <= RadioDeteccion)
	{
		MecanismoDisparo();
	}
}

void AEnemigo::MecanismoDisparo()
{
	UWorld* const World = GetWorld();
	if (World)
	{
		float TiempoActual = World->GetTimeSeconds();
		if (TiempoActual - UltimoTiempoDisparo >= CooldownDisparo)
		{
			FVector SpawnLocation = GetActorLocation();
			World->SpawnActor<AProyectilEnemigo>(AProyectilEnemigo::StaticClass(), SpawnLocation, FRotator::ZeroRotator);
			UltimoTiempoDisparo = TiempoActual;
		}
	}
}