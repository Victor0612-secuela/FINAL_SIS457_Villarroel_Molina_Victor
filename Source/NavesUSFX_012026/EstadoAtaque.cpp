// Fill out your copyright notice in the Description page of Project Settings.


#include "EstadoAtaque.h"
#include "Enemigo.h"

void UEstadoAtaque::EjecutarEstado(AEnemigo* Nave, float DeltaTime)
{
	if (!Nave) return;

	Nave->SumarTiempo(DeltaTime);
	float TiempoActual = Nave->GetTiempo();

	FVector CentroBase = Nave->GetPosicionDestinoFormacion();
	FVector PosActual = Nave->GetActorLocation();

	float Amplitud = 500.0f;
	float Frecuencia = 1.5f;

	float NuevoY = CentroBase.Y + Amplitud * FMath::Cos(TiempoActual * Frecuencia);

	PosActual.Y = NuevoY;
	Nave->SetActorLocation(PosActual);
}