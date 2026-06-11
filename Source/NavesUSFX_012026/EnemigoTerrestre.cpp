// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemigoTerrestre.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

AEnemigoTerrestre::AEnemigoTerrestre()
{
	Velocidad = 130.0f;
}

AETSoldado::AETSoldado()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	if (MeshAsset.Succeeded()) {
		MallaEnemigo->SetStaticMesh(MeshAsset.Object);
	}
}

AETTanque::AETTanque()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	if (MeshAsset.Succeeded()) {
		MallaEnemigo->SetStaticMesh(MeshAsset.Object);
	}
}

AETCamion::AETCamion()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	if (MeshAsset.Succeeded()) {
		MallaEnemigo->SetStaticMesh(MeshAsset.Object);
	}
}

AETBlindado::AETBlindado()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	if (MeshAsset.Succeeded()) {
		MallaEnemigo->SetStaticMesh(MeshAsset.Object);
	}
}

