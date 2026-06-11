#include "BuilderBaseAlfa.h"
#include "BaseDefensiva.h"
#include "MuroBase.h"
#include "MuroMovil.h"
#include "Engine/World.h"
#include "NavesUSFX_012026Pawn.h"
#include "DecoradorDobleDisparo.h"

ABuilderBaseAlfa::ABuilderBaseAlfa()
{
	PrimaryActorTick.bCanEverTick = false;
	PosicionCentral = FVector(-1300.0f, 0.0f, 215.0f);
	BaseDefensivaEnConstruccion = nullptr;
}

void ABuilderBaseAlfa::BeginPlay()
{
	Super::BeginPlay();
	BaseDefensivaEnConstruccion = GetWorld()->SpawnActor<ABaseDefensiva>(ABaseDefensiva::StaticClass());
}

void ABuilderBaseAlfa::BuildNucleo()
{
	if (!BaseDefensivaEnConstruccion) return;

	AMuroBase* Nucleo = GetWorld()->SpawnActor<AMuroBase>(AMuroBase::StaticClass(), PosicionCentral, FRotator::ZeroRotator);
	if (Nucleo)
	{
		Nucleo->SetActorScale3D(FVector(1.5f, 1.5f, 1.5f));
		BaseDefensivaEnConstruccion->SetNucleoUnidad(Nucleo);
	}
}

void ABuilderBaseAlfa::BuildBarricadasFijas()
{
	if (!BaseDefensivaEnConstruccion) return;

	int32 murosfrontales = 5;
	for (int32 i = 0; i < murosfrontales; i++)
	{
		float Angulo = FMath::DegreesToRadians(-50.0f + (i * 120.0f/murosfrontales-1));
		FVector Pos = FVector(PosicionCentral.X + 600.0f * FMath::Cos(Angulo), 600.0f * FMath::Sin(Angulo), 215.0f);

		AMuroBase* Muro = GetWorld()->SpawnActor<AMuroBase>(AMuroBase::StaticClass(), Pos, FRotator::ZeroRotator);
		if (Muro) BaseDefensivaEnConstruccion->RegistrarMuroFijo(Muro);
	}
}

void ABuilderBaseAlfa::BuildDefensasMoviles()
{
	if (!BaseDefensivaEnConstruccion) return;

	FVector FlancoI = FVector(-800.0f, -1100.0f, 215.0f);
	FVector FlancoD = FVector(-800.0f, 1100.0f, 215.0f);
	FVector FlancoA = FVector(-300.0f, 0.0f, 215.0f);

	AMuroMovil* MovilI = GetWorld()->SpawnActor<AMuroMovil>(AMuroMovil::StaticClass(), FlancoI, FRotator::ZeroRotator);
	AMuroMovil* MovilD = GetWorld()->SpawnActor<AMuroMovil>(AMuroMovil::StaticClass(), FlancoD, FRotator::ZeroRotator);
	AMuroMovil* MovilA = GetWorld()->SpawnActor<AMuroMovil>(AMuroMovil::StaticClass(), FlancoA, FRotator::ZeroRotator);

	if (MovilI) MovilI->SetActorScale3D(FVector(0.2f, 3.0f, 2.5f));
	if (MovilD) MovilD->SetActorScale3D(FVector(0.2f, 3.0f, 2.5f));
	if (MovilD) MovilA->SetActorScale3D(FVector(0.2f, 3.0f, 2.5f));


	if (MovilI) BaseDefensivaEnConstruccion->RegistrarMuroMovil(MovilI);
	if (MovilD) BaseDefensivaEnConstruccion->RegistrarMuroMovil(MovilD);
	if (MovilA) BaseDefensivaEnConstruccion->RegistrarMuroMovil(MovilA);
}

void ABuilderBaseAlfa::BuildZonaPotenciadores()
{
	if (!BaseDefensivaEnConstruccion) return;

	FVector ZonaSegura1 = FVector(-1500.0f, 1000.0f, 155.0f);
	AMuroBase* AltarDerecho = GetWorld()->SpawnActor<AMuroBase>(AMuroBase::StaticClass(), ZonaSegura1, FRotator::ZeroRotator);
	if (AltarDerecho)
	{
		AltarDerecho->SetActorScale3D(FVector(2.0f, 2.0f, 0.2f));
	}

	FVector ZonaSegura2 = FVector(-1500.0f, -1000.0f, 155.0f);
	AMuroBase* AltarIzquierdo = GetWorld()->SpawnActor<AMuroBase>(AMuroBase::StaticClass(), ZonaSegura2, FRotator::ZeroRotator);
	if (AltarIzquierdo)
	{
		AltarIzquierdo->SetActorScale3D(FVector(2.0f, 2.0f, 0.2f));
	}

	BaseDefensivaEnConstruccion->SetZonaPotenciadores(ZonaSegura1);
}

ABaseDefensiva* ABuilderBaseAlfa::GetBaseDefensiva() { return BaseDefensivaEnConstruccion; }