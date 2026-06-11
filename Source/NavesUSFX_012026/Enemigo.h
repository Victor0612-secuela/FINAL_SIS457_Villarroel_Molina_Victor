#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Suscriber.h"
#include "Enemigo.generated.h"

class IIEnemigoFactory;
class APublisher;
class ANavesUSFX_012026Pawn;
class UEstadoEnemigo;


UCLASS()
class NAVESUSFX_012026_API AEnemigo : public AActor, public ISuscriber
{
	GENERATED_BODY()

public:
	AEnemigo();

protected:
	virtual void BeginPlay() override;
	virtual void Destroyed() override;

	class UStaticMeshComponent* MallaEnemigo;

	FVector PosicionInicial;
	float Tiempo = 0.0f;
	float Velocidad = 150.0f;

	float RadioDeteccion;
	float CooldownDisparo;
	float UltimoTiempoDisparo;

public:
	virtual void Tick(float DeltaTime) override;
	virtual void Mover(float DeltaTime);
	void Desaparecer();

	void SetPosicionDestinoFormacion(FVector NuevaPosicion);
	bool GetbLlegoADestino() const;

	void SetFabricaOrigen(IIEnemigoFactory* NuevaFabrica);
	void SetPublisher(APublisher* Publisher);

	virtual void Update(class APublisher* Publisher) override;
	void MecanismoDisparo();

	float GetTiempo() const { return Tiempo; }
	float GetVelocidad() const { return Velocidad; }
	FVector GetPosicionInicial() const { return PosicionInicial; }
	void SumarTiempo(float Delta) { Tiempo += Delta; }
	void SetPosicionInicial(FVector Pos) { PosicionInicial = Pos; }
	IIEnemigoFactory* GetFabricaOrigen() const { return FabricaOrigen; }
	FVector GetPosicionDestinoFormacion() const { return PosicionDestinoFormacion; }
	void SetbLlegoADestino(bool bLlego) { bLlegoADestino = bLlego; }

	void SetEstadoActual(UEstadoEnemigo* NuevoEstado) { EstadoActual = NuevoEstado; }


private:
	FVector PosicionDestinoFormacion;
	bool bLlegoADestino = false;

	IIEnemigoFactory* FabricaOrigen;

	UPROPERTY()
	AActor* PublisherObjetivo;

	UPROPERTY()
	ANavesUSFX_012026Pawn* JugadorObjetivo;

	UPROPERTY()
	UEstadoEnemigo* EstadoActual;
};