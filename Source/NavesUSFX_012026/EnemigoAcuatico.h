// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoAcuatico.generated.h"

UCLASS()
class NAVESUSFX_012026_API AEnemigoAcuatico : public AEnemigo
{
	GENERATED_BODY()
};

UCLASS()
class NAVESUSFX_012026_API AEABarco : public AEnemigoAcuatico
{
	GENERATED_BODY()

public:
	AEABarco();
};

UCLASS()
class NAVESUSFX_012026_API AEALancha : public AEnemigoAcuatico
{
	GENERATED_BODY()

public:
	AEALancha();
};

UCLASS()
class NAVESUSFX_012026_API AEAMotoAcuatica : public AEnemigoAcuatico
{
	GENERATED_BODY()

public:
	AEAMotoAcuatica();
};