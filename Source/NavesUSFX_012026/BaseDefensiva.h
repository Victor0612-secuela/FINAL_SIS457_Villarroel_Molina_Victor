// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseDefensiva.generated.h"

class AMuroBase;
class AMuroMovil;

UCLASS()
class NAVESUSFX_012026_API ABaseDefensiva : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseDefensiva();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void RegistrarMuroFijo(AMuroBase* Muro);
	void RegistrarMuroMovil(AMuroMovil* Muro);
	void SetNucleoUnidad(AActor* Nucleo) { NucleoUnidad = Nucleo; }
	void SetZonaPotenciadores(FVector Zona) { ZonaPotenciadores = Zona; }

private:
	UPROPERTY()
	AActor* NucleoUnidad;

	FVector ZonaPotenciadores;

	UPROPERTY()
	TArray<AMuroBase*> MurosFijos;

	UPROPERTY()
	TArray<AMuroMovil*> MurosMoviles;
};
