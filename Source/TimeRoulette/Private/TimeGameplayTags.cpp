// Fill out your copyright notice in the Description page of Project Settings.


#include "TimeGameplayTags.h"

#include "GameplayTagsManager.h"

FTimeGameplayTags FTimeGameplayTags::GameplayTags;

void FTimeGameplayTags::InitializeNativeGameplayTags()
{
		//secondary	
	GameplayTags.Attributes_Secondary_MaxHealth = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.MaxHealth"), FString("Maximum Amount of Health"));
	GameplayTags.Attributes_Secondary_MaxMana = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.MaxMana"), FString("Maximum Amount of Mana"));
	GameplayTags.Attributes_Secondary_Armor = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.Armor"), FString("Reduces damage taken, improves Block Chance"));
	GameplayTags.Attributes_Secondary_ArmorPenetration = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.ArmorPenetration"), FString("Ignores percentage of enemy Armor, increases Crit Hit Chance"));
	GameplayTags.Attributes_Secondary_BlockChance = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.BlockChance"), FString("Chance to cut incoming damage in half"));
	GameplayTags.Attributes_Secondary_CriticalHitChance = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.CriticalHitChance"), FString("Chance to double damage plus critical hit bonus"));
	GameplayTags.Attributes_Secondary_CriticalHitDamage = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.CriticalHitDamage"), FString("Bonus damage added when a critical hit is scored"));
	GameplayTags.Attributes_Secondary_CriticalHitResistance = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.CriticalHitResistance"), FString("Reduces critical hit chance of attacking enemies"));
	GameplayTags.Attributes_Secondary_HealthRegeneration = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.HealthRegeneration"), FString("Amount of Health regenerated every 1 second"));
	GameplayTags.Attributes_Secondary_ManaRegeneration = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Secondary.ManaRegeneration"), FString("Amount of Mana regenerated every 1 second"));
	//end secondary
	
	//primary
	GameplayTags.Attributes_Primary_Strength = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Primary.Strength"), FString("Increases physical damage"));
	GameplayTags.Attributes_Primary_Intelligence = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Primary.Intelligence"), FString("Increases magical damage, mana and mana regeneration"));
	GameplayTags.Attributes_Primary_Endurance = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Primary.Endurance"), FString("Increases armor and armor penetration"));
	GameplayTags.Attributes_Primary_Vigor = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Primary.Vigor"), FString("Increases health and health regeneration"));
	//end primary

	//input
	GameplayTags.InputTag_LMB = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("InputTag.LMB"), FString("InputTag for Left Mouse Button"));
	GameplayTags.InputTag_RMB = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("InputTag.RMB"), FString("InputTag for Right Mouse Button"));
	GameplayTags.InputTag_LAlt = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("InputTag.LAlt"), FString("InputTag for Left Alt"));
	GameplayTags.InputTag_LShift = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("InputTag.LShift"), FString("InputTag for Left Shift"));
	GameplayTags.InputTag_Space = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("InputTag.Space"), FString("InputTag for SpaceBar"));
	GameplayTags.InputTag_1 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("InputTag.1"), FString("InputTag for 1 Key"));
	GameplayTags.InputTag_2 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("InputTag.2"), FString("InputTag for 2 Key"));
	GameplayTags.InputTag_3 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("InputTag.3"), FString("InputTag for 3 Key"));
	GameplayTags.InputTag_4 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("InputTag.4"), FString("InputTag for 4 Key"));
	GameplayTags.Input_Buffer = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Input.Buffer"), FString("InputBuffer"));


	//Damage Types
	GameplayTags.Damage = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage"), FString("Damage"));
	GameplayTags.Damage_Fire = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage.Fire"), FString("Fire Damage Type"));
	GameplayTags.Damage_Lightning = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage.Lightning"), FString("Lightning Damage Type"));
	GameplayTags.Damage_Arcane = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage.Arcane"), FString("Arcane Damage Type"));
	GameplayTags.Damage_Physical = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Damage.Physical"), FString("Physical Damage Type"));

	//Resistances
	GameplayTags.Attributes_Resistance_Fire = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Resistance.Fire"), FString("Reduces Fire Damage"));
	GameplayTags.Attributes_Resistance_Arcane = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Resistance.Arcane"), FString("Reduces Arcane Damage"));
	GameplayTags.Attributes_Resistance_Lightning = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Resistance.Lightning"), FString("Reduces Lightning Damage"));
	GameplayTags.Attributes_Resistance_Physical = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Attributes.Resistance.Physical"), FString("Reduces Physical Damage"));

	// mAP OF dAMAGE tYPES tO rESISTANCES
	GameplayTags.DamageTypesToResistances.Add(GameplayTags.Damage_Fire, GameplayTags.Attributes_Resistance_Fire);
	GameplayTags.DamageTypesToResistances.Add(GameplayTags.Damage_Arcane, GameplayTags.Attributes_Resistance_Arcane);
	GameplayTags.DamageTypesToResistances.Add(GameplayTags.Damage_Lightning, GameplayTags.Attributes_Resistance_Lightning);
	GameplayTags.DamageTypesToResistances.Add(GameplayTags.Damage_Physical, GameplayTags.Attributes_Resistance_Physical);
	
	// effects
	GameplayTags.Effects_HitReact = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Effects.HitReact"), FString("Hit Reaction"));
	
	//abilities
	GameplayTags.Abilities_Action_Attack_Melee = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Abilities.Action.Attack.Melee"), FString("Melee Attack ability Tag"));
	GameplayTags.Abilities_Action_Attack_Ranged = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Abilities.Action.Attack.Ranged"), FString("Ranged Attack ability Tag"));
	GameplayTags.Abilities_Action_Cast = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Abilities.Action.Cast"), FString("Cast ability Tag"));
	GameplayTags.Abilities_Action_Evasion = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Abilities.Action.Evasion"), FString("Evasive ability Tag"));
	GameplayTags.Abilities_Action_Movement = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Abilities.Action.Movement"), FString("Movement ability Tag"));
	GameplayTags.Abilities_Control_Locked_HitReact = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Abilities.Control.Locked.HitReact"), FString("HitReact ability Tag"));
	GameplayTags.Abilities_Event_ComboWindow = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Abilities.Event.ComboWindow"), FString("Interruptable Window"));
	GameplayTags.Abilities_Event_EndAbility = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Abilities.Event.EndAbility"), FString("End Ability"));

	//Montage
	GameplayTags.Montage_Attack_1 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Montage.Attack.1"), FString("Attack 1"));
	GameplayTags.Montage_Attack_2 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Montage.Attack.2"), FString("Attack 2"));
	GameplayTags.Montage_Attack_3 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Montage.Attack.3"), FString("Attack 3"));
	GameplayTags.Montage_Attack_4 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Montage.Attack.4"), FString("Attack 4"));
	GameplayTags.Montage_Attack_5 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Montage.Attack.5"), FString("Attack 5"));

	GameplayTags.Montage_Event_Trace_Start = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Montage.Event.TraceStart"), FString("Start Trace"));
	GameplayTags.Montage_Event_Trace_End = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Montage.Event.End"), FString("Start End"));

	//Sockets
	GameplayTags.CombatSocket_Weapon = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("CombatSocket.Weapon"), FString("Weapon"));
	GameplayTags.CombatSocket_RightHand = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("CombatSocket.RightHand"), FString("RightHand"));
	GameplayTags.CombatSocket_LeftHand = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("CombatSocket.LeftHand"), FString("LeftHand"));
	GameplayTags.CombatSocket_Tail = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("CombatSocket.Tail"), FString("Tail"));

	//Equipment
	GameplayTags.Equipment = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Equipment"), FString("Equipment"));
	GameplayTags.Equipment_Armor = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Equipment.Armor"), FString("Armor"));
	GameplayTags.Equipment_Weapon = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Equipment.Weapon"), FString("Weapon"));
	GameplayTags.Equipment_Weapon_L = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Equipment.Weapon.L"), FString("Weapon L"));
	GameplayTags.Equipment_Weapon_R = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("Equipment.Weapon.R"), FString("Weapon R"));

	//AI
	GameplayTags.AI_Perception_Update = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("AI.Perception.Update"), FString("Perception update Tag"));
	GameplayTags.AI_Perception_Update_Target_Received = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("AI.Perception.Update.Target.Received"), FString("Perception update Tag"));
	GameplayTags.AI_Perception_Update_Target_Forgotten = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("AI.Perception.Update.Target.Forgotten"), FString("Perception update Tag"));
	
}
