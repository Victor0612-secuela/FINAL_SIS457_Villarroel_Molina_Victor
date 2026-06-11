// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseDefensiva.h"
#include "MuroBase.h"
#include "MuroMovil.h"


// Sets default values
ABaseDefensiva::ABaseDefensiva()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ABaseDefensiva::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABaseDefensiva::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABaseDefensiva::RegistrarMuroFijo(AMuroBase* Muro)
{
	if (Muro) MurosFijos.Add(Muro);
}

void ABaseDefensiva::RegistrarMuroMovil(AMuroMovil* Muro)
{
	if (Muro) MurosMoviles.Add(Muro);
}