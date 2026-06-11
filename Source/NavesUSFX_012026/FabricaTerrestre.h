// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IEnemigoFactory.h"
#include "FabricaTerrestre.generated.h"

UCLASS()
class NAVESUSFX_012026_API AFabricaTerrestre : public AActor, public IIEnemigoFactory
{
	GENERATED_BODY()

public:
	AFabricaTerrestre();

	virtual AEnemigo* CreateEnemigo(FVector PosicionSpawn) override;
	virtual void MoverEnemigo(AEnemigo* Nave, float DeltaTime) override;
};

