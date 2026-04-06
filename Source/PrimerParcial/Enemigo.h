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
	// Getters y Setters
	float GetVelocidad() const { return VelocidadMovimiento; }
	void SetVelocidad(float NuevaVelocidad) { VelocidadMovimiento = NuevaVelocidad; }
	

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// POLIMORFISMO
	virtual void Mover(float DeltaTime);
};