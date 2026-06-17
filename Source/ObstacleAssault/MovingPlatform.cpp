// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingPlatform.h"

// Sets default values
AMovingPlatform::AMovingPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();
	
	// Getting platform starting location
	StartingLocation = GetActorLocation();

}
	

// Called every frame
void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	MovePlatform(DeltaTime);
	RotatePlatform(DeltaTime);
}

// For moving the platform by PlatformVelocity
void AMovingPlatform::MovePlatform(float DeltaTime)
{

	// Checking if DistanceMoved exceeds MoveDistance. If so,
	// we'll invert the movement trajectory. If not, we'll keep
	// moving the platform along its current trajectory
	DistanceMoved = GetDistanceMoved();
	if (DistanceMoved >= MoveDistance) {

		// Correcting the overshoot problem by precisely calculating
		// the new StartingLocation
		FVector MoveDirection = PlatformVelocity.GetSafeNormal();
		FVector NewStartingLocation = StartingLocation + (MoveDirection * MoveDistance);
		SetActorLocation(NewStartingLocation);
		StartingLocation = NewStartingLocation;

		PlatformVelocity = -PlatformVelocity;
	}

	else {
		FVector CurrentLocation = GetActorLocation();
		CurrentLocation = CurrentLocation + (PlatformVelocity * DeltaTime);
		SetActorLocation(CurrentLocation);
		//UE_LOG(LogTemp, Display, TEXT("CurrentLocation.X = %f"), CurrentLocation.X); // Logging the output location for dev purposes
	}
	
}

void AMovingPlatform::RotatePlatform(float DeltaTime)
{

	FRotator RotationToAdd = RotationVelocity * DeltaTime;
	AddActorLocalRotation(RotationToAdd);
}

float AMovingPlatform::GetDistanceMoved()
{
	return FVector::Dist(StartingLocation, GetActorLocation());
}