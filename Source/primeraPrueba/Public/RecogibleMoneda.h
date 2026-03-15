#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RecogibleMoneda.generated.h" 

// CLASE: Es mi plantilla base para crear todas las monedas del juego.
UCLASS()
class PRIMERAPRUEBA_API ARecogibleMoneda : public AActor
{
	GENERATED_BODY()

public:
	// CONSTRUCTOR: Aqui inicializo mi objeto y defino sus valores por defecto.
	ARecogibleMoneda();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// PROPIEDADES: Componentes necesarios para que Unreal detecte el objeto.

	UPROPERTY(VisibleAnywhere) // Necesario para que la colision exista en el juego
		USphereComponent* ColisionadorEsfera;

	UPROPERTY(VisibleAnywhere) // Necesario para que la moneda se vea
		UStaticMeshComponent* MallaMoneda;

	int32 ValorMoneda;
	float VelocidadGiro;

	// METODO Y LOGICA: La macro UFUNCTION es vital para que el choque active la funcion.
	UFUNCTION()
	void AlTocarMoneda(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};