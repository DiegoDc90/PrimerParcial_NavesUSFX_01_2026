// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Muro.h" //clase padre necesaria para heredar la malla y el Tick
#include "MuroRotatorio.generated.h"

/**
 * 
 */
UCLASS()
class PRIMERPARCIAL_API AMuroRotatorio : public AMuro
{
	GENERATED_BODY()
public:	
	//constructor
	AMuroRotatorio();
	//polimorfsimo
	virtual void Tick(float DeltaTime) override;

	//velocidad de rotacion
	UPROPERTY(VisibleAnywhere, Category = "Comportamiento")
	float VelocidadRotacion;
};
