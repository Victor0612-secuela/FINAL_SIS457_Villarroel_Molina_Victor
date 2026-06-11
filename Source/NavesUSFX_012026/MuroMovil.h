// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MuroBase.h"
#include "MuroMovil.generated.h"

UCLASS()
class NAVESUSFX_012026_API AMuroMovil : public AMuroBase
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMuroMovil();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	float TiempoAcumulado = 0.0f;
	FVector PosicionInicial;
};
