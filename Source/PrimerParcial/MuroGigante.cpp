// Fill out your copyright notice in the Description page of Project Settings.

#include "MuroGigante.h"
#include "UObject/ConstructorHelpers.h"

AMuroGigante::AMuroGigante()
{

	PrimaryActorTick.bCanEverTick = true;

	
	SetActorScale3D(FVector(7.5f, 0.5f, 3.0f));

	
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialGigante(TEXT("MaterialInstanceConstant'/Game/TwinStick/Meshes/RedMaterial.RedMaterial'"));

	if (MaterialGigante.Succeeded())
	{
		MallaMuro->SetMaterial(0, MaterialGigante.Object);
	}

	// Inicializamos el temporizador fantasma
	TiempoAcumulado = 0.0f;
	IntervaloDesaparicion = 3.0f; // Cambiará de estado cada 3 segundos
	bEsVisible = true; // Empieza siendo sólido y visible
}

void AMuroGigante::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//  Sumamos el tiempo
	TiempoAcumulado += DeltaTime;

	//  Si pasaron los 3 segundos
	if (TiempoAcumulado >= IntervaloDesaparicion)
	{
		// Reiniciamos el reloj
		TiempoAcumulado = 0.0f;

		// Invertimos el estado (Si era true pasa a false, y viceversa)
		bEsVisible = !bEsVisible;

		// Ocultamos la malla
		SetActorHiddenInGame(!bEsVisible);

		//Desactivamos/Activamos colisiones para que las naves pasen
		SetActorEnableCollision(bEsVisible);
	}
}