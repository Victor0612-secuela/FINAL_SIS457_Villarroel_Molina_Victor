// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesUSFX_012026GameMode.h"
#include "NavesUSFX_012026Pawn.h"
#include "EnemigoAereo.h"
#include "EnemigoTerrestre.h"
#include "EnemigoAcuatico.h"
#include "Engine/World.h"   
#include "TimerManager.h"

ANavesUSFX_012026GameMode::ANavesUSFX_012026GameMode()
{
	DefaultPawnClass = ANavesUSFX_012026Pawn::StaticClass();
	FachadaFormacion = nullptr;
	FachadaEscenario = nullptr;
}

void ANavesUSFX_012026GameMode::BeginPlay() {

	Super::BeginPlay();
	UWorld* const World = GetWorld();
	if (World)
	{
		FachadaFormacion = World->SpawnActor<AFormacionFacade>(AFormacionFacade::StaticClass());
		if (FachadaFormacion)
		{
			FachadaFormacion->InicializarContenedorNaves();
		}

		FachadaEscenario = World->SpawnActor<AEscenarioFacade>(AEscenarioFacade::StaticClass());
		if (FachadaEscenario)
		{
			FachadaEscenario->GenerarMapaObstaculos(35);
		}
	}
}