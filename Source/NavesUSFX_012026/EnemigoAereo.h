// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoAereo.generated.h"

UCLASS()
class NAVESUSFX_012026_API AEnemigoAereo : public AEnemigo
{
	GENERATED_BODY()
};

UCLASS()
class NAVESUSFX_012026_API AEAHelicoptero : public AEnemigoAereo
{
	GENERATED_BODY()

public:
	AEAHelicoptero();
};

UCLASS()
class NAVESUSFX_012026_API AEAAvion : public AEnemigoAereo
{
	GENERATED_BODY()

public:
	AEAAvion();
};

UCLASS()
class NAVESUSFX_012026_API AEADron : public AEnemigoAereo
{
	GENERATED_BODY()

public:
	AEADron();
};