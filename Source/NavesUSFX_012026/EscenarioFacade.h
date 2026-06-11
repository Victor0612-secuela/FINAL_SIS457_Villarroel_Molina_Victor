// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MuroBase.h"
#include "EscenarioFacade.generated.h"

UCLASS()
class NAVESUSFX_012026_API AEscenarioFacade : public AActor
{
	GENERATED_BODY()
public:	
	AEscenarioFacade();

	void GenerarMapaObstaculos(int32 NumeroDeBloques);

protected:
	UPROPERTY()
	TArray<AMuroBase*> BloquesEscenario;

};
