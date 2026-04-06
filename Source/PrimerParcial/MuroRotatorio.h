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
	// para el constructor, no necesitamos hacer nada especial, así que lo dejamos vacío y se usará el de la clase padre (AMuro) que ya tiene todo listo.
	AMuroRotatorio();

	virtual void Tick(float DeltaTime) override;

	// Variable estratégica para el examen
	UPROPERTY(VisibleAnywhere, Category = "Comportamiento")
	float VelocidadRotacion;
};
