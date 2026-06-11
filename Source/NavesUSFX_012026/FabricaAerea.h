// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IEnemigoFactory.h"
#include "FabricaAerea.generated.h"

UCLASS()
class NAVESUSFX_012026_API AFabricaAerea : public AActor , public IIEnemigoFactory
{
	GENERATED_BODY()

public:
	AFabricaAerea();
	virtual AEnemigo* CreateEnemigo(FVector PosicionSpawn) override;
	virtual void MoverEnemigo(AEnemigo* Nave, float DeltaTime) override;
};