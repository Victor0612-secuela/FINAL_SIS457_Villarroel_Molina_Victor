#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Publisher.generated.h"

UCLASS()
class NAVESUSFX_012026_API APublisher : public AActor
{
	GENERATED_BODY()

public:
	APublisher();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TArray<AActor*> Subscribers;

public:
	virtual void Tick(float DeltaTime) override;

	virtual void Subscribe(AActor* Subscriber);
	virtual void UnSubscribe(AActor* SubscriberToRemove);
	virtual void NotifySubscribers();
};