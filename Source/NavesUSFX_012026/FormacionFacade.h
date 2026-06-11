// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemigo.h"
#include "IEnemigoFactory.h"
#include "FormacionFacade.generated.h"

UCLASS()
class NAVESUSFX_012026_API AFormacionFacade : public AActor
{
	GENERATED_BODY()
	
public:	
	AFormacionFacade();

	virtual void Tick(float DeltaTime) override;

	void InicializarContenedorNaves();
	void GestionarCicloFases(float DeltaTime);

private:
	FVector CalcularPosicionCelda(int32 Fila, int32 Columna);

	TArray<AEnemigo*> ListaNaves;

	static const int32 NumColumnas = 6;
	static const int32 NumFilas = 5;
	float EspaciadoY;
	float EspaciadoX;
	FVector CentroFormacion;

	int32 FaseActual;
	float TiempoAcumuladoFase;
	bool bFormacionCompletada;
};
