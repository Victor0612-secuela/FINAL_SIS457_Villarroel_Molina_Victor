// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoTerrestre.generated.h"

UCLASS()
class NAVESUSFX_012026_API AEnemigoTerrestre : public AEnemigo
{
	GENERATED_BODY()

public:
	AEnemigoTerrestre();
};

UCLASS()
class NAVESUSFX_012026_API AETSoldado : public AEnemigoTerrestre
{
	GENERATED_BODY()

public:
	AETSoldado();
};

UCLASS()
class NAVESUSFX_012026_API AETTanque : public AEnemigoTerrestre
{
	GENERATED_BODY()

public:
	AETTanque();
};

UCLASS()
class NAVESUSFX_012026_API AETCamion : public AEnemigoTerrestre
{
	GENERATED_BODY()

public:
	AETCamion();
};

UCLASS()
class NAVESUSFX_012026_API AETBlindado : public AEnemigoTerrestre
{
	GENERATED_BODY()

public:
	AETBlindado();
};