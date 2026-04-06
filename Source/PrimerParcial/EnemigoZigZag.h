// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoZigZag.generated.h"

UCLASS()
class PRIMERPARCIAL_API AEnemigoZigZag : public AEnemigo
{
	GENERATED_BODY()
	
public:
	AEnemigoZigZag();

	// POLIMORFISMO: Sobrescribimos el método Mover
	virtual void Mover(float DeltaTime) override;
};