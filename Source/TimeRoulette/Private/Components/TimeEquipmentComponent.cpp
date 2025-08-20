// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/TimeEquipmentComponent.h"

#include "TimeGameplayTags.h"
#include "Actor/Equipment/TimeEquipmentBase.h"
#include "Actor/Weapon/TimeWeaponBase.h"
#include "Characters/TimeCharacterBase.h"
#include "Components/CapsuleComponent.h"

// Sets default values for this component's properties
UTimeEquipmentComponent::UTimeEquipmentComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


ATimeWeaponBase* UTimeEquipmentComponent::GetWeapon()
{
	if (ATimeWeaponBase* Weapon = Cast<ATimeWeaponBase>(*CurrentEquipment.Find(FTimeGameplayTags::Get().Equipment_Weapon_R)))
	{
		return Weapon;
	}
	return nullptr;
}

bool UTimeEquipmentComponent::HasWeapon()
{
	return CurrentEquipment.Contains(FTimeGameplayTags::Get().Equipment_Weapon_R);
}

// Called when the game starts
void UTimeEquipmentComponent::BeginPlay()
{
	Super::BeginPlay();

	for (TTuple<FGameplayTag, TSubclassOf<ATimeEquipmentBase>> EquipmentToSpawn : StartEquipment)
	{
		const FName* SocketName = EquipmentSocketMap.Find(EquipmentToSpawn.Key);
		CurrentEquipment.Add(EquipmentToSpawn.Key, Equip(EquipmentToSpawn.Value, *SocketName));
	}
	
}

ATimeEquipmentBase* UTimeEquipmentComponent::Equip(const TSubclassOf<ATimeEquipmentBase>& Equipment, const FName SocketName)
{
	if (!Equipment) return nullptr;
	UWorld* World = GetWorld();
	if (!World) return nullptr;

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = GetOwner();              // Set to owning character
	SpawnParams.Instigator = GetOwner()->GetInstigator();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	FVector SpawnLocation = GetOwner()->GetActorLocation();
	FRotator SpawnRotation = GetOwner()->GetActorRotation();

	ATimeCharacterBase* TimeCharacter = Cast<ATimeCharacterBase>(GetOwner());
	if (!TimeCharacter) return nullptr;
	
	ATimeEquipmentBase* SpawnedEquipment = World->SpawnActor<ATimeEquipmentBase>(Equipment, SpawnLocation, SpawnRotation, SpawnParams);

	SpawnedEquipment->AttachToComponent(TimeCharacter->GetMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, false), SocketName);

	EquippedDelegate.Broadcast(SpawnedEquipment->EquipmentProperties);

	return SpawnedEquipment;

}

void UTimeEquipmentComponent::OnWeaponHit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ATimeWeaponBase* Weapon = Cast<ATimeWeaponBase>(OverlappedComponent->GetOwner()))
	{
		if (OtherActor == Weapon->Owner || Weapon->IgnoreActors.Contains(OtherActor)) return;
		Weapon->IgnoreActors.AddUnique(OtherActor);
		WeaponHitDelegate.Broadcast(OtherActor);
	}
}

