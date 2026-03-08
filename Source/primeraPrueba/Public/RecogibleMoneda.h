#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RecogibleMoneda.generated.h" 

UCLASS()
class PRIMERAPRUEBA_API ARecogibleMoneda : public AActor
{
	GENERATED_BODY() 

public:
	// Constructor, configura los valores predeterminados para las propiedades de este actor.
	ARecogibleMoneda();

protected:
	// Se llama cuando el juego comienza o cuando se genera el actor
	virtual void BeginPlay() override;

public:
	// llama cada fotograma (frame)
	virtual void Tick(float DeltaTime) override;

	// Componente de Colisión (osea es la esfera invisible que detecta si el jugador toca la moneda)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componentes")
	USphereComponent* ColisionadorEsfera;

	// Componente de malla estatica (en si es el modelo 3D visual de la moneda)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componentes")
	UStaticMeshComponent* MallaMoneda;

	// Valor de puntos que tiene la moneda
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay")
	int32 ValorMoneda;

	// Velocidad a la que gira la moneda
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay")
	float VelocidadGiro;

	// Función que se ejecuta cuando algo toca la esfera
	UFUNCTION()
	void AlTocarMoneda(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

};