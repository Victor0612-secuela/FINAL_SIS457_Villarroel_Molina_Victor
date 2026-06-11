#include "MuroMovil.h"

AMuroMovil::AMuroMovil() { PrimaryActorTick.bCanEverTick = true; }

void AMuroMovil::BeginPlay() {
    Super::BeginPlay();
    PosicionInicial = GetActorLocation();
}

void AMuroMovil::Tick(float DeltaTime) {
    Super::Tick(DeltaTime);
    TiempoAcumulado += DeltaTime;
    float DesplazamientoY = FMath::Sin(TiempoAcumulado * 1.0f) * 600.0f;
    SetActorLocation(PosicionInicial + FVector(0.0f, DesplazamientoY, 0.0f));
}

