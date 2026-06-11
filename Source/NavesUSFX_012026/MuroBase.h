// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MuroBase.generated.h"

UCLASS()
class NAVESUSFX_012026_API AMuroBase : public AActor
{
	GENERATED_BODY()
	
public:	
	AMuroBase();

protected:
	class UStaticMeshComponent* MallaMuro;

};
