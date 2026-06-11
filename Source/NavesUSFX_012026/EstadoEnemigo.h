// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "EstadoEnemigo.generated.h"

class AEnemigo;

/**
 * 
 */
UCLASS(Abstract)
class NAVESUSFX_012026_API UEstadoEnemigo : public UObject
{
	GENERATED_BODY()
	
public:
	virtual void EjecutarEstado(AEnemigo* Nave, float DeltaTime) {}
};
