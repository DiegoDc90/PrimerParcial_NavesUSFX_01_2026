// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h" // Hereda del padre
#include "EnemigoAereo.generated.h"

UCLASS()
class PRIMERPARCIAL_API AEnemigoAereo : public AEnemigo
{
	GENERATED_BODY()
	
public:
	AEnemigoAereo();

	// POLIMORFISMO: Sobrescribimos el método Mover
	virtual void Mover(float DeltaTime) override;
};