// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingPlatform.h"

// Sets default values
AMovingPlatform::AMovingPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

int MyTestFunction(float MyFloatParam, FString MyStringParam)
{
	UE_LOG(LogTemp, Display, TEXT("MyFloatParam is %f"), MyFloatParam);
	UE_LOG(LogTemp, Display, TEXT("MyStringParam is %s"), *MyStringParam);

	return 40;
}

// Called when the game starts or when spawned
void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();

	// int NumOfApples = 10;
	// UE_LOG(LogTemp, Display, TEXT("Number of apples: %d"), NumOfApples);


	// float MyFloat = 54.5f;
	// UE_LOG(LogTemp, Display, TEXT("Floating point number: %f"), MyFloat);


	// FString MyName = "Bryce Ghaphery";
	// UE_LOG(LogTemp, Display, TEXT("My name is: %s"), *MyName);


	// int MyValue;
	// MyValue = 10 / 5;
	// UE_LOG(LogTemp, Display, TEXT("10 / 5: %d"), MyValue);


	// int MyNegativeValue;
	// MyNegativeValue = -10 * 5;
	// UE_LOG(LogTemp, Display, TEXT("-	10 * 5: %d"), MyNegativeValue);
	// Multiplication and division have the same order of precedence. Therefore,
	// when both exist in an expression, the expression will be evaluated from left
	// to right. Hence, the following expression will be evaluated as follows:
	// 12.0f / 5.0f * 10.0f - 3.5f
	// = 2.4f * 10.0f - 3.5f
	// = 24f - 3.5f
	// = 20.5f
	// float MyResult = 12.0f / 5.0f * 10.0f - 3.5f;
	// UE_LOG(LogTemp, Display, TEXT("12.0 / 5.0 * 10.0 - 3.5 = %f"), MyResult);


	// Parentheses will be evaluated first. Thus, the expression 2.5f - 3.0f will be evaluated
	// first. Then, the multiplication followed by the addition
	// float MyCalculation = 8.0f + (2.5f - 3.0f) * 10.0f;
	// UE_LOG(LogTemp, Display, TEXT("8.0 + (2.5 - 3.0) * 10.0 = %f"), MyCalculation);


	// MemberFloat = 10.0f;
	// UE_LOG(LogTemp, Display, TEXT("MemberFloat = %f"), MemberFloat);


	// UE_LOG(LogTemp, Display, TEXT("MemberInt = %d"), MemberInt);


	// FVector TestVector = FVector(-1420.0f, -1560.0f, 240.0f); // FVector() is called a constructor
	// TestVector.Z = 2.5f;
	

	// UE_LOG(LogTemp, Display, TEXT("MyVector.X = %f"), MyVector.X);


	// MyVector.X = -1420.0f;
	// MyVector.Y = -1560.0f;
	// MyVector.Z = 240.0f;


	 /*SetActorLocation(MyVector);*/


	// Educational vector operations
	//FVector MyVector1 = FVector(1.0f, 2.0f, 3.0f);
	//FVector MyVector2 = FVector(4.0f, 5.0f, 6.0f);

	//FVector Result1 = MyVector1 + MyVector2;
	//UE_LOG(LogTemp, Display, TEXT("Result1.X = %f"), Result1.X);
	//UE_LOG(LogTemp, Display, TEXT("Result1.Y = %f"), Result1.Y);
	//UE_LOG(LogTemp, Display, TEXT("Result1.Z = %f"), Result1.Z);

	//float SomeFloat = 10.0f;
	//FVector Result2 = MyVector1 * SomeFloat;
	//UE_LOG(LogTemp, Display, TEXT("Result2.X = %f"), Result2.X);
	//UE_LOG(LogTemp, Display, TEXT("Result2.Y = %f"), Result2.Y);
	//UE_LOG(LogTemp, Display, TEXT("Result2.Z = %f"), Result2.Z);


	//int ReturnValue = MyTestFunction(3.5f, "Hello world");
	//UE_LOG(LogTemp, Display, TEXT("Return value is %d"), ReturnValue);
	
	
	// Getting platform starting location
	StartingLocation = GetActorLocation();

}
	

// Called every frame
void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Moving platform from teleported position
	//MyVector.Y = MyVector.Y + 1;
	//SetActorLocation(MyVector);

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