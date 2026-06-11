// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemigoAereo.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

AEAHelicoptero::AEAHelicoptero()
{

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Cylinder.Cylinder'"));
	if (MeshAsset.Succeeded()) {
		MallaEnemigo->SetStaticMesh(MeshAsset.Object);
	}
}

AEADron::AEADron()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Cylinder.Cylinder'"));
	if (MeshAsset.Succeeded()) {
		MallaEnemigo->SetStaticMesh(MeshAsset.Object);
	}
}

AEAAvion::AEAAvion()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Cylinder.Cylinder'"));
	if (MeshAsset.Succeeded()) {
		MallaEnemigo->SetStaticMesh(MeshAsset.Object);
	}
}