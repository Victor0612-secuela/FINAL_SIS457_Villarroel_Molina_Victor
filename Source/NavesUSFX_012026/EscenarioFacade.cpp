// Fill out your copyright notice in the Description page of Project Settings.

#include "EscenarioFacade.h"
#include "Engine/World.h"
#include "DirectorBase.h"
#include "BuilderBaseAlfa.h"
#include "BaseDefensiva.h"
#include "MuroBase.h"

AEscenarioFacade::AEscenarioFacade()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AEscenarioFacade::GenerarMapaObstaculos(int32 NumeroDeBloques)
{
	UWorld* const World = GetWorld();
	if (World)
	{
		ADirectorBase* Director = World->SpawnActor<ADirectorBase>(ADirectorBase::StaticClass());
		ABuilderBaseAlfa* ConstructorAlfa = World->SpawnActor<ABuilderBaseAlfa>(ABuilderBaseAlfa::StaticClass());

		if (Director && ConstructorAlfa)
		{
			Director->SetConstructor(ConstructorAlfa);
			Director->OrdenarConstruccion();

			ABaseDefensiva* Fortaleza = Director->GetBaseEntregada();
		}
	}
}
