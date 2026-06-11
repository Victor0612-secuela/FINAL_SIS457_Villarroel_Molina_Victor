// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesUSFX_012026Pawn.h"
#include "NavesUSFX_012026Projectile.h"
#include "DecoradorDobleDisparo.h" 
#include "DecoradorDisparoIzquierdo.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Engine/World.h"

const FName ANavesUSFX_012026Pawn::MoveForwardBinding("MoveForward");
const FName ANavesUSFX_012026Pawn::MoveRightBinding("MoveRight");
const FName ANavesUSFX_012026Pawn::FireForwardBinding("FireForward");
const FName ANavesUSFX_012026Pawn::FireRightBinding("FireRight");

ANavesUSFX_012026Pawn::ANavesUSFX_012026Pawn()
{	
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ShipMesh(TEXT("/Game/TwinStick/Meshes/TwinStickUFO.TwinStickUFO"));
	// Create the mesh component
	ShipMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShipMesh"));
	RootComponent = ShipMeshComponent;
	ShipMeshComponent->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);
	ShipMeshComponent->SetStaticMesh(ShipMesh.Object);
	
	// Cache our sound effect
	static ConstructorHelpers::FObjectFinder<USoundBase> FireAudio(TEXT("/Game/TwinStick/Audio/TwinStickFire.TwinStickFire"));
	FireSound = FireAudio.Object;

	// Create a camera boom...
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true); // Don't want arm to rotate when ship does
	CameraBoom->TargetArmLength = 1200.f;
	CameraBoom->SetRelativeRotation(FRotator(-80.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false; // Don't want to pull camera in when it collides with level

	// Create a camera...
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	CameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	CameraComponent->bUsePawnControlRotation = false;	// Camera does not rotate relative to arm

	// Movement
	MoveSpeed = 1000.0f;
	// Weapon
	GunOffset = FVector(90.f, 0.f, 0.f);
	FireRate = 0.1f;
	bCanFire = true;




	PublicadorInterno = nullptr;


}

void ANavesUSFX_012026Pawn::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	check(PlayerInputComponent);

	// set up gameplay key bindings
	PlayerInputComponent->BindAxis(MoveForwardBinding);
	PlayerInputComponent->BindAxis(MoveRightBinding);
	PlayerInputComponent->BindAxis(FireForwardBinding);
	PlayerInputComponent->BindAxis(FireRightBinding);
}

void ANavesUSFX_012026Pawn::Tick(float DeltaSeconds)
{

	// Find movement direction
	const float ForwardValue = GetInputAxisValue(MoveForwardBinding);
	const float RightValue = GetInputAxisValue(MoveRightBinding);

	// Clamp max size so that (X=1, Y=1) doesn't cause faster movement in diagonal directions
	const FVector MoveDirection = FVector(ForwardValue, RightValue, 0.f).GetClampedToMaxSize(1.0f);

	// Calculate  movement
	const FVector Movement = MoveDirection * MoveSpeed * DeltaSeconds;

	// If non-zero size, move this actor
	if (Movement.SizeSquared() > 0.0f)
	{
		const FRotator NewRotation = Movement.Rotation();
		FHitResult Hit(1.f);
		RootComponent->MoveComponent(Movement, NewRotation, true, &Hit);
		
		if (Hit.IsValidBlockingHit())
		{
			const FVector Normal2D = Hit.Normal.GetSafeNormal2D();
			const FVector Deflection = FVector::VectorPlaneProject(Movement, Normal2D) * (1.f - Hit.Time);
			RootComponent->MoveComponent(Deflection, NewRotation, true);
		}
	}
	
	// Create fire direction vector
	const float FireForwardValue = GetInputAxisValue(FireForwardBinding);
	const float FireRightValue = GetInputAxisValue(FireRightBinding);
	const FVector FireDirection = FVector(FireForwardValue, FireRightValue, 0.f);

	// Try and fire a shot
	FireShot(FireDirection);




	ChequearZonaPotenciadores();



}

void ANavesUSFX_012026Pawn::FireShot(FVector FireDirection)
{
	// If it's ok to fire again
	if (bCanFire == true)
	{
		// If we are pressing fire stick in a direction
		if (FireDirection.SizeSquared() > 0.0f)
		{
			const FRotator FireRotation = FireDirection.Rotation();
			// Spawn projectile at an offset from this pawn
			const FVector SpawnLocation = GetActorLocation() + FireRotation.RotateVector(GunOffset);




			if (SistemaDisparoActivo != nullptr)
			{
				SistemaDisparoActivo->DecorarDisparo(SpawnLocation, FireRotation);
			}




			bCanFire = false;
			//World->GetTimerManager().SetTimer(TimerHandle_ShotTimerExpired, this, &ANavesUSFX_012026Pawn::ShotTimerExpired, FireRate);
			GetWorldTimerManager().SetTimer(TimerHandle_ShotTimerExpired, this, &ANavesUSFX_012026Pawn::ShotTimerExpired, FireRate);
			// try and play the sound if specified
			if (FireSound != nullptr)
			{
				UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());
			}

			//bCanFire = false;
		}
	}
}

void ANavesUSFX_012026Pawn::ShotTimerExpired()
{
	bCanFire = true;
}




void ANavesUSFX_012026Pawn::BeginPlay()
{
	Super::BeginPlay();
	SistemaDisparoActivo = this;


	UWorld* const World = GetWorld();
	if (World)
	{
		PublicadorInterno = World->SpawnActor<APublisher>(APublisher::StaticClass());
	}

	bBuffDisponible = true; //el altar esta disponible
	bBuffIzquierdoDisponible = true;
}




void ANavesUSFX_012026Pawn::DecorarDisparo(FVector Ubicacion, FRotator Rotacion)
{
	UWorld* const World = GetWorld();
	if (World)
	{
		World->SpawnActor<ANavesUSFX_012026Projectile>(Ubicacion, Rotacion);
	}
}


void ANavesUSFX_012026Pawn::ActivarDobleDisparo(ADecoratorDobleDisparo* DecoradorEntregado)
{
	if (!DecoradorEntregado) return;

	DecoradorEntregado->SetJugador(SistemaDisparoActivo);

	SistemaDisparoActivo = DecoradorEntregado;

	GetWorldTimerManager().SetTimer(TimerHandle_BuffExpirado, this, &ANavesUSFX_012026Pawn::TerminarDobleDisparo, 10.0f, false);
}

void ANavesUSFX_012026Pawn::TerminarDobleDisparo()
{
	if (!SistemaDisparoActivo) return;
	AActor* DecoradorAActor = Cast<AActor>(SistemaDisparoActivo);

	ADecoratorBase* ComoDecoradorBase = Cast<ADecoratorBase>(DecoradorAActor);
	if (ComoDecoradorBase)
	{
		SistemaDisparoActivo = ComoDecoradorBase->GetJugadorEnvoltorio();   //el puntero toma lo que el buff antes envolvia
	}
	else
	{
		SistemaDisparoActivo = this;
	}

	if (DecoradorAActor && DecoradorAActor != this)
	{
		DecoradorAActor->Destroy();
	}

	bBuffDisponible = true;
}

void ANavesUSFX_012026Pawn::ActivarDisparoIzquierdo(ADecoratorDisparoIzquierdo* DecoradorEntregado)
{
	if (!DecoradorEntregado) return;
	DecoradorEntregado->SetJugador(SistemaDisparoActivo);    //se enlaza a la capa anteriormente activa pawn o decorator
	SistemaDisparoActivo = DecoradorEntregado;

	GetWorldTimerManager().SetTimer(TimerHandle_BuffIzquierdoExpirado, this, &ANavesUSFX_012026Pawn::TerminarDisparoIzquierdo, 10.0f, false);
}

void ANavesUSFX_012026Pawn::TerminarDisparoIzquierdo()
{
	if (!SistemaDisparoActivo) return;
	AActor* DecoradorAActor = Cast<AActor>(SistemaDisparoActivo);

	ADecoratorBase* ComoDecoradorBase = Cast<ADecoratorBase>(DecoradorAActor);
	if (ComoDecoradorBase)
	{
		SistemaDisparoActivo = ComoDecoradorBase->GetJugadorEnvoltorio();     //toma lo que antes envolvia
	}
	else
	{
		SistemaDisparoActivo = this;
	}

	if (DecoradorAActor && DecoradorAActor != this)
	{
		DecoradorAActor->Destroy();
	}

	bBuffIzquierdoDisponible = true;
}


void ANavesUSFX_012026Pawn::ChequearZonaPotenciadores()
{
	UWorld* const World = GetWorld();
	if (!World) return;

	if (bBuffDisponible)
	{
		FVector PosicionAltarDer = FVector(-1500.0f, 1000.0f, GetActorLocation().Z);
		if (FVector::Dist(GetActorLocation(), PosicionAltarDer) <= 150.0f)
		{
			bBuffDisponible = false;
			ADecoratorDobleDisparo* NuevoBuffDer = World->SpawnActor<ADecoratorDobleDisparo>(ADecoratorDobleDisparo::StaticClass());
			if (NuevoBuffDer)
			{
				ActivarDobleDisparo(NuevoBuffDer);
				GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("¡Altar Derecho: Buff; disparo extra Equipado!"));
			}
		}
	}

	if (bBuffIzquierdoDisponible)
	{
		FVector PosicionAltarIzq = FVector(-1500.0f, -1000.0f, GetActorLocation().Z);
		if (FVector::Dist(GetActorLocation(), PosicionAltarIzq) <= 150.0f)
		{
			bBuffIzquierdoDisponible = false;
			ADecoratorDisparoIzquierdo* NuevoBuffIzq = World->SpawnActor<ADecoratorDisparoIzquierdo>(ADecoratorDisparoIzquierdo::StaticClass());
			if (NuevoBuffIzq)
			{
				ActivarDisparoIzquierdo(NuevoBuffIzq);
				GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("¡Altar Izquierdo: Buff; disparo extra Equipado!"));
			}
		}
	}
}