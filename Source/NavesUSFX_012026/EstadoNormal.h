// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "EstadoEnemigo.h"
#include "EstadoNormal.generated.h"

/**
 * 
 */
UCLASS()
class NAVESUSFX_012026_API UEstadoNormal : public UEstadoEnemigo
{

	GENERATED_BODY()

public:
	virtual void EjecutarEstado(AEnemigo* Nave, float DeltaTime) override;
	
};
