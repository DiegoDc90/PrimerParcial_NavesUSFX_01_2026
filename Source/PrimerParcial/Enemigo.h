#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UObject/ConstructorHelpers.h"
#include "Enemigo.generated.h"

UCLASS()
class PRIMERPARCIAL_API AEnemigo : public AActor
{
	GENERATED_BODY()

public:
	AEnemigo();

	UPROPERTY(VisibleAnywhere)
	class UStaticMeshComponent* MallaEnemigo;

	// === ENCAPSULAMIENTO ===
protected:
	float VelocidadMovimiento;

public:
	// Getters y Setters para que el Inge no moleste
	float GetVelocidad() const { return VelocidadMovimiento; }
	void SetVelocidad(float NuevaVelocidad) { VelocidadMovimiento = NuevaVelocidad; }
	// =======================

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// POLIMORFISMO: Esta es la que las hijas van a cambiar
	virtual void Mover(float DeltaTime);
};