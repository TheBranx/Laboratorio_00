#include "RecogibleMoneda.h"
#include "DrawDebugHelpers.h"

// Constructor
ARecogibleMoneda::ARecogibleMoneda()
{
	// Configura este actor para llamar a Tick() cada fotograma
	PrimaryActorTick.bCanEverTick = true;

	// Inicialización de Propiedades
	ValorMoneda = 10;
	VelocidadGiro = 100.0f; // Osea gira 100 grados por segundo

	// Crear el componente de colisión (raíz del actor)
	ColisionadorEsfera = CreateDefaultSubobject<USphereComponent>(TEXT("ColisionadorEsfera"));
	RootComponent = ColisionadorEsfera; // Hacemos que sea el componente principal
	ColisionadorEsfera->InitSphereRadius(50.0f); // Radio de la esfera
	ColisionadorEsfera->SetCollisionProfileName(TEXT("Trigger")); // Configurar como disparador

	// Crear el componente de malla (la parte visual)
	MallaMoneda = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaMoneda"));
	MallaMoneda->SetupAttachment(RootComponent); // Lo adjuntamos a la colision raiz
	MallaMoneda->SetCollisionEnabled(ECollisionEnabled::NoCollision); // Desactivar colision en la malla

	// Escuchar cuando algo entra en la colisión
	ColisionadorEsfera->OnComponentBeginOverlap.AddDynamic(this, &ARecogibleMoneda::AlTocarMoneda);
}
// Se llama al inicio
void ARecogibleMoneda::BeginPlay()
{
	Super::BeginPlay();
}

// Logica de juego que se ejecuta cada fotograma
void ARecogibleMoneda::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Logica de giro osea rotar la malla sobre su eje Z
	FRotator NuevaRotacion = GetActorRotation();
	NuevaRotacion.Yaw += VelocidadGiro * DeltaTime; // Actualizar el angulo
	SetActorRotation(NuevaRotacion); // Aplicar la nueva rotación al actor
}

// Logica de interaccion al tocar la moneda
void ARecogibleMoneda::AlTocarMoneda(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this) // Asegurarse de que no sea la propia moneda
	{
		// 1. Mostrar mensaje en pantalla
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("¡Moneda Recogida!"));

		// 2. Destruir el objeto moneda
		Destroy();
	}
}

