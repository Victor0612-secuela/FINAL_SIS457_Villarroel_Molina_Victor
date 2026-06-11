#include "Publisher.h"
#include "Suscriber.h"

APublisher::APublisher()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APublisher::BeginPlay()
{
	Super::BeginPlay();
}

void APublisher::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	NotifySubscribers();
}

void APublisher::Subscribe(AActor* Subscriber)
{
	if (Subscriber)
	{
		Subscribers.Add(Subscriber);
	}
}

void APublisher::UnSubscribe(AActor* SubscriberToRemove)
{
	if (SubscriberToRemove)
	{
		Subscribers.Remove(SubscriberToRemove);
	}
}

void APublisher::NotifySubscribers()
{
	for (AActor* Actor : Subscribers)
	{
		if (Actor)
		{
			ISuscriber* Sub= Cast<ISuscriber>(Actor);
			if (Sub)
			{
				Sub->Update(this);
			}
		}
	}
}