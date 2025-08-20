// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

struct FTimeGameplayTags
{
public:
	static const FTimeGameplayTags& Get() { return GameplayTags; }
	static void InitializeNativeGameplayTags();
	//secondary
	FGameplayTag Attributes_Secondary_MaxHealth;
	FGameplayTag Attributes_Secondary_MaxMana;
	FGameplayTag Attributes_Secondary_Armor;
	FGameplayTag Attributes_Secondary_ArmorPenetration;
	FGameplayTag Attributes_Secondary_BlockChance;
	FGameplayTag Attributes_Secondary_CriticalHitChance;
	FGameplayTag Attributes_Secondary_CriticalHitDamage;
	FGameplayTag Attributes_Secondary_CriticalHitResistance;
	FGameplayTag Attributes_Secondary_HealthRegeneration;
	FGameplayTag Attributes_Secondary_ManaRegeneration;
	//end secondary
	//primary
	FGameplayTag Attributes_Primary_Strength;
	FGameplayTag Attributes_Primary_Intelligence;
	FGameplayTag Attributes_Primary_Endurance;
	FGameplayTag Attributes_Primary_Vigor;
	//end primary

	FGameplayTag Attributes_Resistance_Fire;
	FGameplayTag Attributes_Resistance_Lightning;
	FGameplayTag Attributes_Resistance_Arcane;
	FGameplayTag Attributes_Resistance_Physical;
	
	//input
	FGameplayTag InputTag_LMB;
	FGameplayTag InputTag_RMB;
	FGameplayTag InputTag_LAlt;
	FGameplayTag InputTag_LShift;
	FGameplayTag InputTag_Space;
	FGameplayTag InputTag_1;
	FGameplayTag InputTag_2;
	FGameplayTag InputTag_3;
	FGameplayTag InputTag_4;

	FGameplayTag Input_Buffer;

	FGameplayTag Damage;
	FGameplayTag Damage_Fire;
	FGameplayTag Damage_Lightning;
	FGameplayTag Damage_Arcane;
	FGameplayTag Damage_Physical;

    FGameplayTag Abilities_Action_Attack_Melee;
	FGameplayTag Abilities_Action_Attack_Ranged;
	FGameplayTag Abilities_Action_Cast;
	FGameplayTag Abilities_Action_Evasion;
	FGameplayTag Abilities_Action_Movement;
	FGameplayTag Abilities_Control_Locked_HitReact;

	FGameplayTag Abilities_Event_ComboWindow;
	FGameplayTag Abilities_Event_EndAbility;

	FGameplayTag CombatSocket_Weapon;
	FGameplayTag CombatSocket_LeftHand;
	FGameplayTag CombatSocket_RightHand;
	FGameplayTag CombatSocket_Tail;

	FGameplayTag Montage_Attack_1;
	FGameplayTag Montage_Attack_2;
	FGameplayTag Montage_Attack_3;
	FGameplayTag Montage_Attack_4;
	FGameplayTag Montage_Attack_5;

	FGameplayTag Montage_Event_Trace_Start;
	FGameplayTag Montage_Event_Trace_End;

	TMap<FGameplayTag, FGameplayTag> DamageTypesToResistances;
	
	FGameplayTag Effects_HitReact;

	FGameplayTag Equipment;
	FGameplayTag Equipment_Armor;
	FGameplayTag Equipment_Weapon;
	FGameplayTag Equipment_Weapon_L;
	FGameplayTag Equipment_Weapon_R;

	FGameplayTag AI_Perception_Update;
	FGameplayTag AI_Perception_Update_Target_Received;
	FGameplayTag AI_Perception_Update_Target_Forgotten;
	

private:
	static FTimeGameplayTags GameplayTags;
};
