#include "DirectorBase.h"
#include "BaseDefensiva.h"

ADirectorBase::ADirectorBase()
{
	PrimaryActorTick.bCanEverTick = false;
	BuilderAsignado = nullptr;
}

void ADirectorBase::BeginPlay()
{
	Super::BeginPlay();
}

void ADirectorBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ADirectorBase::SetConstructor(AActor* Constructor)
{
	BuilderAsignado = Cast<IBuilderBase>(Constructor);
}

void ADirectorBase::OrdenarConstruccion()
{
	if (!BuilderAsignado) return;

	BuilderAsignado->BuildNucleo();
	BuilderAsignado->BuildBarricadasFijas();
	BuilderAsignado->BuildDefensasMoviles();
	BuilderAsignado->BuildZonaPotenciadores();
}

ABaseDefensiva* ADirectorBase::GetBaseEntregada()
{
	if (BuilderAsignado)
	{
		return BuilderAsignado->GetBaseDefensiva();
	}
	return nullptr;
}