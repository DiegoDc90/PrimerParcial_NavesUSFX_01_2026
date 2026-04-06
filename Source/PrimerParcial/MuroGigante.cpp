// Fill out your copyright notice in the Description page of Project Settings.

#include "MuroGigante.h"
#include "UObject/ConstructorHelpers.h"

AMuroGigante::AMuroGigante()
{
	// ¡OJO AQUÍ! Lo cambiamos a TRUE porque ahora necesita contar el tiempo
	PrimaryActorTick.bCanEverTick = true;

	// Tu lógica de escala intacta
	SetActorScale3D(FVector(7.5f, 0.5f, 3.0f));

	// Tu lógica de material intacta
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

	// 1. Sumamos el tiempo
	TiempoAcumulado += DeltaTime;

	// 2. Si pasaron los 3 segundos...
	if (TiempoAcumulado >= IntervaloDesaparicion)
	{
		// Reiniciamos el reloj
		TiempoAcumulado = 0.0f;

		// Invertimos el estado (Si era true pasa a false, y viceversa)
		bEsVisible = !bEsVisible;

		// 3. LA MAGIA: Ocultamos la malla
		SetActorHiddenInGame(!bEsVisible);

		// 4. LA MAGIA 2: Desactivamos/Activamos colisiones para que las naves pasen
		SetActorEnableCollision(bEsVisible);
	}
}