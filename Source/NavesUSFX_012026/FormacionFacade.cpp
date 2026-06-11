// Fill out your copyright notice in the Description page of Project Settings.


#include "FormacionFacade.h"
#include "Engine/World.h"
#include "FabricaAerea.h"
#include "FabricaTerrestre.h"
#include "FabricaAcuatica.h"
#include "EstadoNormal.h"
#include "EstadoFormacion.h"
#include "EstadoAtaque.h"



AFormacionFacade::AFormacionFacade()
{
 	PrimaryActorTick.bCanEverTick = true;

	EspaciadoY = 400.0f;
	EspaciadoX = 200.0f;
	CentroFormacion = FVector(650.0f, 0.0f, 270.0f);

	FaseActual = 0;
	TiempoAcumuladoFase = 0.0f;
	bFormacionCompletada = false;

}


void AFormacionFacade::Tick(float DeltaTime)
{
	Super::Tick (DeltaTime);
	GestionarCicloFases(DeltaTime);
}

void AFormacionFacade::InicializarContenedorNaves()
{
	UWorld* const World = GetWorld();
	if (World)
	{
		AFabricaAerea* FabricaAerea = World->SpawnActor<AFabricaAerea>(AFabricaAerea::StaticClass());
		AFabricaTerrestre* FabricaTerrestre = World->SpawnActor<AFabricaTerrestre>(AFabricaTerrestre::StaticClass());
		AFabricaAcuatica* FabricaAcuatica = World->SpawnActor<AFabricaAcuatica>(AFabricaAcuatica::StaticClass());

		if (!FabricaAerea || !FabricaTerrestre || !FabricaAcuatica) return;

		int32 Contador = 0;
		for (int32 Fila = 0; Fila < NumFilas; Fila++)
		{
			for (int32 Col = 0; Col < NumColumnas; Col++)
			{
				float RandomX = FMath::RandRange(0.0f, 1900.0f);
				float RandomY = FMath::RandRange(-1900.0f, 500.0f);
				FVector SpawnLoc = FVector(RandomX, RandomY, 270.0f);

				AEnemigo* NuevaNave = nullptr;

				if (Contador % 3 == 0)
				{
					NuevaNave = FabricaAerea->CreateEnemigo(SpawnLoc);
				}
				else if (Contador % 3 == 1)
				{
					NuevaNave = FabricaTerrestre->CreateEnemigo(SpawnLoc);
				}
				else if (Contador % 3 == 2)
				{
					NuevaNave = FabricaAcuatica->CreateEnemigo(SpawnLoc);
				}
				else
				{
					NuevaNave = nullptr;
				}
				if (NuevaNave)
				{
					NuevaNave->SetPosicionDestinoFormacion(CalcularPosicionCelda(Fila, Col));
					NuevaNave->SetEstadoActual(NewObject<UEstadoNormal>(NuevaNave));
					ListaNaves.Add(NuevaNave);
				}
				Contador++;
			}
		}
		//FabricaAerea->Destroy();
		//FabricaTerrestre->Destroy();
		//FabricaAcuatica->Destroy();
	}
}

FVector AFormacionFacade::CalcularPosicionCelda(int32 Fila, int32 Columna)
{
	float OffsetY = (Columna - (NumColumnas - 1) / 2.0f) * EspaciadoY;
	float OffsetX = Fila * EspaciadoX;
	return FVector(CentroFormacion.X + OffsetX, CentroFormacion.Y + OffsetY, CentroFormacion.Z);
}

void AFormacionFacade::GestionarCicloFases(float DeltaTime)
{
	TiempoAcumuladoFase += DeltaTime;

	if (FaseActual == 0)
	{
		if (TiempoAcumuladoFase >= 5.0f)
		{
			FaseActual = 1;
			TiempoAcumuladoFase = 0.0f;
			for (AEnemigo* Nave : ListaNaves)
			{
				if (Nave) Nave->SetEstadoActual(NewObject<UEstadoFormacion>(Nave));
			}
		}
	}
	else if (FaseActual == 1)
	{
		bool TodasLlegaron = true;
		for (AEnemigo* Nave : ListaNaves)
		{
			if (Nave && !Nave->GetbLlegoADestino())
			{
				TodasLlegaron = false;
				break;
			}
		}

		if (TodasLlegaron && !bFormacionCompletada)
		{
			bFormacionCompletada = true;
			TiempoAcumuladoFase = 0.0f;
		}

		if (bFormacionCompletada && TiempoAcumuladoFase >= 5.0f)
		{
			FaseActual = 2;
			TiempoAcumuladoFase = 0.0f;
			for (AEnemigo* Nave : ListaNaves)
			{
				if (Nave) Nave->SetEstadoActual (NewObject<UEstadoAtaque>(Nave));
			}
		}
	}
}