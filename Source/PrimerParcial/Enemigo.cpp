// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemigo.h"
#include "UObject/ConstructorHelpers.h"

AEnemigo::AEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	// Le ponemos una malla nave
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("StaticMesh'/Game/TwinStick/Meshes/TwinStickUFO.TwinStickUFO'"));
	if (MallaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaAsset.Object);
	}

	
	VelocidadMovimiento = 200.0f;
}

void AEnemigo::BeginPlay()
{
	Super::BeginPlay();
}

void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Llamamos a la función virtual cada frame
	Mover(DeltaTime);
}

void AEnemigo::Mover(float DeltaTime)
{
	// MOVIMIENTO BASE: Avanzar en línea recta en el eje X.
	
	FVector Desplazamiento = FVector(VelocidadMovimiento * DeltaTime, 0.0f, 0.0f);
	// Creamos una variable para guardar los datos del choque
	FHitResult Hit;

	// Le pasamos el &Hit al final de la función
	AddActorLocalOffset(Desplazamiento, true, &Hit);

	//  LA MAGIA DEL REBOTE
	if (Hit.bBlockingHit) // Si chocó contra algo sólido 
	{
		// Invertimos la velocidad 
		VelocidadMovimiento *= -1.0f;
	}
}