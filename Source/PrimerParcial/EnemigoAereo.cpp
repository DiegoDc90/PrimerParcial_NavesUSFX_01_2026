// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemigoAereo.h"
// Necesario para las funciones matemáticas
#include "Math/UnrealMathUtility.h" 


AEnemigoAereo::AEnemigoAereo()
{
	// Le damos una velocidad 
	VelocidadMovimiento = 180.0f;
	
}

void AEnemigoAereo::Mover(float DeltaTime)
{
	float Tiempo = GetWorld()->GetTimeSeconds();
	// LA FÓRMULA Onda Senoidal en Unreal
	float MovimientoY = FMath::Sin(Tiempo * 5.0f) * 10.0f; 
	FVector Desplazamiento = FVector(VelocidadMovimiento * DeltaTime, MovimientoY, 0.0f);

	// Creamos una variable para guardar los datos del choque
	FHitResult Hit;
	
	// Le pasamos el &Hit al final de la función
	AddActorLocalOffset(Desplazamiento, true, &Hit);

	
	if (Hit.bBlockingHit) // Si chocó contra algo sólido (muro u otra nave)
	{
		// Invertimos la velocidad 
		VelocidadMovimiento *= -1.0f; 
	}
}