// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemigoAcuatico.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

AEABarco::AEABarco()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Sphere.Sphere'"));
	if (MeshAsset.Succeeded()) {
		MallaEnemigo->SetStaticMesh(MeshAsset.Object);
	}
}

AEALancha::AEALancha()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Sphere.Sphere'"));
	if (MeshAsset.Succeeded()) {
		MallaEnemigo->SetStaticMesh(MeshAsset.Object);
	}
}

AEAMotoAcuatica::AEAMotoAcuatica()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Sphere.Sphere'"));
	if (MeshAsset.Succeeded()) {
		MallaEnemigo->SetStaticMesh(MeshAsset.Object);
	}
}