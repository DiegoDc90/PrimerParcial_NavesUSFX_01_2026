// Fill out your copyright notice in the Description page of Project Settings.


#include "MuroRotatorio.h"

AMuroRotatorio::AMuroRotatorio()
{
	//  el Tick  activo para que pueda girar cada frame
	PrimaryActorTick.bCanEverTick = true;

	//  velocidad inicial por defecto (grados por segundo)
	VelocidadRotacion = 90.0f;
	// FVector(X, Y, Z). 
		SetActorScale3D(FVector(0.5f, 4.0f, 1.0f));
	//agregamos un material para el color del muro
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialGigante(TEXT("MaterialInstanceConstant'/Game/TwinStick/Meshes/GreenMaterial.GreenMaterial'"));

	//  Si lo encuentra, se lo aplicamos a la malla heredada del padre
	if (MaterialGigante.Succeeded())
	{
		// El "0" es el índice del material (un cubo simple solo tiene 1 espacio de material, el 0)
		MallaMuro->SetMaterial(0, MaterialGigante.Object);
	}
}

void AMuroRotatorio::Tick(float DeltaTime)
{
	// Siempre llamar al Super en el Tick
	Super::Tick(DeltaTime);

	
	// FRotator(Pitch (Y), Yaw (Z), Roll (X))
	// Lo hacemos girar en el eje Z (Yaw)
	FRotator RotacionAAnadir = FRotator(0.0f, VelocidadRotacion * DeltaTime, 0.0f);

	// Aplicamos la rotación localmente
	AddActorLocalRotation(RotacionAAnadir);
}