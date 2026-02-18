// Fill out your copyright notice in the Description page of Project Settings.


#include "WarriorGameplayTags.h"

namespace WarriorGameplayTags
{
	//input tag
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Move, "InputTag.Move")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Look, "InputTag.Look")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Roll, "InputTag.Roll")

	UE_DEFINE_GAMEPLAY_TAG(InputTag_Equip, "InputTag.Equip.Axe")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Unequip, "InputTag.Unequip.Axe")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Attack_Light_Axe,"InputTag.Attack.Light.Axe")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Attack_Heavy_Axe,"InputTag.Attack.Heavy.Axe")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_MustBeHeld,"InputTag.MustBeHeld")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_MustBeHeld_Block,"InputTag.MustBeHeld.Block")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Toggleable,"InputTag.Toggleable")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Toggleable_LockTarget,"InputTag.Toggleable.LockTarget")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_SwitchTarget,"InputTag.SwitchTarget")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Toggleable_Rage,"InputTag.Toggleable.Rage")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Special_Light,"InputTag.Special.Light")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Special_Heavy,"InputTag.Special.Heavy")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_PickUp_Stone,"InputTag.PickUp.Stone")
	
	//Gameplay Event
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_Equip_Axe, "Player.Event.Equip.Axe")
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_Unequip_Axe, "Player.Event.Unequip.Axe")
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_HitPause, "Player.Event.HitPause")
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_SuccessfulBlock, "Player.Event.SuccessfulBlock")
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_SwitchTarget_Left, "Player.Event.SwitchTarget.Left")
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_SwitchTarget_Right, "Player.Event.SwitchTarget.Right")
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_ActivateRage,"Player.Event.ActivateRage")
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_AOE,"Player.Event.AOE")
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_ConsumeStone,"Player.Event.ConsumeStone")
	
	
	//Gameplay Ability
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Equip_Axe, "Player.Ability.Equip.Axe")
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Unequip_Axe, "Player.Ability.Unequip.Axe")
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Roll, "Player.Ability.Roll")
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Attack_Light_Axe, "Player.Ability.Attack.Light.Axe")
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Attack_Heavy_Axe, "Player.Ability.Attack.Heavy.Axe")
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Bolck, "Player.Ability.Block")
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_LockTarget, "Player.Ability.LockTarget")
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Rage, "Player.Ability.Rage")
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_HitPause, "Player.Ability.HitPause")
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Special_Light, "Player.Ability.Special.Light")
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Special_Heavy, "Player.Ability.Special.Heavy")
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_PickUp_Stone, "Player.Ability.PickUp.Stone")

	//Player CoolDown
	UE_DEFINE_GAMEPLAY_TAG(Player_Cooldown_Special_Light, "Player.Cooldown.Special.Light")
	UE_DEFINE_GAMEPLAY_TAG(Player_Cooldown_Special_Heavy, "Player.Cooldown.Special.Heavy")
	

	//Player Status
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_AttackJumpToFinisher,"Player.Status.AttackJumpToFinisher")
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Rolling,"Player.Status.Rolling")
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Blocking,"Player.Status.Blocking")
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_PerfectBlock,"Player.Status.PerfectBlock")
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_LockTarget,"Player.Status.LockTarget")
	
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Rage_Activating,"Player.Status.Rage.Activating")
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Rage_Active,"Player.Status.Rage.Active")
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Rage_Full,"Player.Status.Rage.Full")
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Rage_Null,"Player.Status.Rage.Null")

	//Player Weapon
	UE_DEFINE_GAMEPLAY_TAG(Player_Weapon_Axe, "Player.Weapon.Axe")

	//Player SetByCaller
	UE_DEFINE_GAMEPLAY_TAG(Player_SetByCaller_AttackType_Light,"Player.SetByCaller.AttackType.Light")
	UE_DEFINE_GAMEPLAY_TAG(Player_SetByCaller_AttackType_Heavy,"Player.SetByCaller.AttackType.Heavy")

	//Enemy Ability
	UE_DEFINE_GAMEPLAY_TAG(Enemy_Ability_Melee,"Enemy.Ability.Melee")
	UE_DEFINE_GAMEPLAY_TAG(Enemy_Ability_Ranged,"Enemy.Ability.Ranged")
	UE_DEFINE_GAMEPLAY_TAG(Enemy_Ability_SummonEnemies,"Enemy.Ability.SummonEnemies")
	UE_DEFINE_GAMEPLAY_TAG(Enemy_Ability_Spawn_Stone,"Enemy.Ability.Spawn.Stone")

	//Enemy Event
	UE_DEFINE_GAMEPLAY_TAG(Enemy_Event_SummonEnemies,"Enemy.Event.SummonEnemies")

	//Enemy status
	UE_DEFINE_GAMEPLAY_TAG(Enemy_Status_Strafing,"Enemy.Status.Strafing")
	UE_DEFINE_GAMEPLAY_TAG(Enemy_Status_Unblockable,"Enemy.Status.Unblockable")
	
	//Enemy Weapon
	UE_DEFINE_GAMEPLAY_TAG(Enemy_Weapon,"Enemy.Weapon")

	//Shared Event
	UE_DEFINE_GAMEPLAY_TAG(Shared_Event_MeleeHit,"Shared.Event.MeleeHit")
	UE_DEFINE_GAMEPLAY_TAG(Shared_Event_HitReact,"Shared.Event.HitReact")
	UE_DEFINE_GAMEPLAY_TAG(Shared_Event_Death,"Shared.Event.Death")
	UE_DEFINE_GAMEPLAY_TAG(Shared_Event_SpawnProjectile,"Shared.Event.SpawnProjectile")
	UE_DEFINE_GAMEPLAY_TAG(Shared_Event_Invincible,"Shared.Event.Invincible")

	//Shared SetByCaller
	UE_DEFINE_GAMEPLAY_TAG(Shared_SetByCaller_BaseDamage,"Shared.SetByCaller.BaseDamage")

	//Shared Ability
	UE_DEFINE_GAMEPLAY_TAG(Shared_Ability_HitReact,"Shared.Ability.HitReact")
	UE_DEFINE_GAMEPLAY_TAG(Shared_Ability_Death,"Shared.Ability.Death")

	//Shared Status
	UE_DEFINE_GAMEPLAY_TAG(Shared_Status_Dead,"Shared.Status.Dead")
	
	UE_DEFINE_GAMEPLAY_TAG(Shared_Status_HitReact_Front,"Shared.Status.HitReact.Front")
	UE_DEFINE_GAMEPLAY_TAG(Shared_Status_HitReact_Back,"Shared.Status.HitReact.Back")
	UE_DEFINE_GAMEPLAY_TAG(Shared_Status_HitReact_Left,"Shared.Status.HitReact.Left")
	UE_DEFINE_GAMEPLAY_TAG(Shared_Status_HitReact_Right,"Shared.Status.HitReact.Right")
	UE_DEFINE_GAMEPLAY_TAG(Shared_Status_Invincible,"Shared.Status.Invincible")

	//Game Data Tag
	UE_DEFINE_GAMEPLAY_TAG(GameData_Level_SurvivalGameModeMap,"GameData.Level.SurvivalGameModeMap")
	UE_DEFINE_GAMEPLAY_TAG(GameData_Level_MainMenuMap,"GameData.Level.MainMenuMap")
	UE_DEFINE_GAMEPLAY_TAG(GameData_SaveGame_Slot_1,"GameData.SaveGame.Slot.1")
	
	
}
