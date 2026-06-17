// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

UCLASS()
class OBSTACLEASSAULT_API AMovingPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMovingPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// UPROPERTY(EditAnywhere)
	// float MemberFloat = 10.0f;

	// UPROPERTY(VisibleAnywhere)
	// int MemberInt = 5;

	// Creating vector to teleport platform
	// to different location.
	//UPROPERTY(EditAnywhere)
	//FVector MyVector = FVector(-1420.0f, -1560.0f, 240.0f);

	void MovePlatform(float DeltaTime);

	void RotatePlatform(float DeltaTime);

	// For calculating the Euclidean distance between the starting
	// location and the current location
	float GetDistanceMoved();

	// PlatformVelocity FVector for translating platform
	UPROPERTY(EditAnywhere)
	FVector PlatformVelocity = FVector(0.0f, 0.0f, 0.0f);

	// Distance the platform has moved
	UPROPERTY(VisibleAnywhere)
	float DistanceMoved = 0.0f;

	// Maximum distance the platform is permitted to travel
	UPROPERTY(EditAnywhere)
	float MoveDistance = 100.0f;

	FVector StartingLocation;

	// Rotation FRotator for rotating the platform
	UPROPERTY(EditAnywhere)
	FRotator RotationVelocity;



};
