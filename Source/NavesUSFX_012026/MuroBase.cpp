// Fill out your copyright notice in the Description page of Project Settings.


#include "MuroBase.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AMuroBase::AMuroBase()
{
	PrimaryActorTick.bCanEverTick = false;

	MallaMuro = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaMuro"));
	RootComponent = MallaMuro;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	if (MeshAsset.Succeeded())
	{
		MallaMuro->SetStaticMesh(MeshAsset.Object);
	}

	MallaMuro->SetRelativeScale3D(FVector(1.0f, 2.0f, 1.3f));
}



