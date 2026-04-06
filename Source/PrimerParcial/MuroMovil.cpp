// Fill out your copyright notice in the Description page of Project Settings.


#include "MuroMovil.h"
// Importante para usar la función Seno 
#include "Math/UnrealMathUtility.h" 

AMuroMovil::AMuroMovil()
{
	PrimaryActorTick.bCanEverTick = true;
	VelocidadMovimiento = 3.0f; // Multiplicador de tiempo
	AmplitudMovimiento = 200.0f; // Se moverá 2 metros hacia arriba y 2 hacia abajo
	
	
	SetActorScale3D(FVector(0.5f, 6.0f, 2.0f));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialGigante(TEXT("MaterialInstanceConstant'/Game/TwinStick/Meshes/MoradoMaterial.MoradoMaterial'"));

	if (MaterialGigante.Succeeded())
	{
		// El "0" es el índice del material (un cubo simple solo tiene 1 espacio de material, el 0)
		MallaMuro->SetMaterial(0, MaterialGigante.Object);
	}
	

}

void AMuroMovil::BeginPlay()
{
	Super::BeginPlay();

	// Apenas nace el muro, guardamos su coordenada exacta.
	// Si no hacemos esto, todos los muros móviles se irían al Z=0 del mundo.
	PosicionInicialY = GetActorLocation().Y;

}

void AMuroMovil::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// OBTENER POSICIÓN ACTUAL
	FVector PosicionActual = GetActorLocation();

	// MATEMÁTICA SENO
	// GetWorld()->GetTimeSeconds() nos da el tiempo que lleva el juego corriendo.
	// Seno siempre devuelve un valor entre -1 y 1.
	float FactorSeno = FMath::Sin(GetWorld()->GetTimeSeconds() * VelocidadMovimiento);

	// CALCULAR NUEVA ALTURA (Z)
	// Multiplicamos el FactorSeno (ej: 0.5) por la Amplitud (200) y se lo sumamos a la altura original.
	float NuevoY = PosicionInicialY + (FactorSeno * AmplitudMovimiento);

	//  APLICAR LA NUEVA POSICIÓN
	PosicionActual.Y = NuevoY;
	SetActorLocation(PosicionActual);
}
