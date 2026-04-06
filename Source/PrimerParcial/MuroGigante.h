// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Muro.h"
#include "MuroGigante.generated.h"

/*

*/
UCLASS()
class PRIMERPARCIAL_API AMuroGigante : public AMuro
{
	GENERATED_BODY()
public:
	AMuroGigante();
	// POLIMORFISMO: Activamos el Tick para este muro
	virtual void Tick(float DeltaTime) override;

protected:
	// Variables para controlar la desaparición
	float TiempoAcumulado;
	float IntervaloDesaparicion;
	bool bEsVisible;
};
