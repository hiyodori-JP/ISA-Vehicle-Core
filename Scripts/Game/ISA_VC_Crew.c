//! The stock actions are extended once. Vehicle addons override the relevant rules
//! and delegate unrelated entities to super. A moving platform can carry another vehicle.
class ISA_VC_SeatRules
{
	protected static ref ISA_VC_SeatRules s_Rules;

	static ISA_VC_SeatRules Get()
	{
		if (!s_Rules)
			s_Rules = new ISA_VC_SeatRules();
		return s_Rules;
	}

	bool Direct(IEntity vehicle) { return false; }
	bool CanEnter(IEntity vehicle) { return true; }
	bool ShowSeat(IEntity vehicle, BaseCompartmentSlot slot, IEntity user) { return true; }
	bool IgnoreBlockedDoor(IEntity vehicle) { return false; }
	bool OnPlatform(IEntity vehicle) { return false; }
	void AfterPlatformExit(IEntity user, IEntity vehicle) {}
}

class ISA_VC_Crew
{
	static IEntity Occupant(BaseCompartmentManagerComponent manager, string name)
	{
		if (!manager)
			return null;
		BaseCompartmentSlot slot = manager.FindCompartmentByName(name);
		if (!slot)
			return null;
		return slot.GetOccupant();
	}

	static bool IsLocal(IEntity character)
	{
		return character && !System.IsConsoleApp() && SCR_PlayerController.GetLocalControlledEntity() == character;
	}

	static bool IsAboard(IEntity character, IEntity vehicle)
	{
		if (!character || !vehicle)
			return false;
		CompartmentAccessComponent access = CompartmentAccessComponent.Cast(character.FindComponent(CompartmentAccessComponent));
		if (!access)
			return false;
		BaseCompartmentSlot slot = access.GetCompartment();
		return slot && slot.GetOwner() == vehicle;
	}

	static bool Available(BaseCompartmentSlot slot, ChimeraCharacter character)
	{
		return slot && character && !character.IsInVehicle() && !slot.GetOccupant();
	}

	static bool Enter(IEntity vehicle, BaseCompartmentSlot slot, IEntity user)
	{
		ChimeraCharacter character = ChimeraCharacter.Cast(user);
		if (!vehicle || !Available(slot, character))
			return false;
		CompartmentAccessComponent access = character.GetCompartmentAccessComponent();
		if (!access)
			return false;
		return access.GetInVehicle(vehicle, slot, true, -1, ECloseDoorAfterActions.INVALID, false);
	}

	static bool Leave(IEntity vehicle, IEntity user, int door, bool platform)
	{
		ChimeraCharacter character = ChimeraCharacter.Cast(user);
		if (!character)
			return false;
		CompartmentAccessComponent access = character.GetCompartmentAccessComponent();
		if (!access)
			return false;
		bool left = access.GetOutVehicle(EGetOutType.TELEPORT, door, ECloseDoorAfterActions.INVALID, false);
		if (platform)
			ISA_VC_SeatRules.Get().AfterPlatformExit(user, vehicle);
		return left;
	}
}

modded class SCR_GetInUserAction
{
	override bool CanBePerformedScript(IEntity user)
	{
		ISA_VC_SeatRules rules = ISA_VC_SeatRules.Get();
		IEntity vehicle = GetOwner();
		if (!rules.Direct(vehicle))
		{
			if (super.CanBePerformedScript(user))
				return true;
			if (GetCannotPerformReason() != "#AR-UserAction_SeatObstructed" || !rules.IgnoreBlockedDoor(vehicle))
				return false;
		}
		if (!rules.CanEnter(vehicle))
			return false;
		BaseCompartmentSlot slot = GetCompartmentSlot();
		if (slot && slot.GetOccupant())
			SetCannotPerformReason("#AR-UserAction_SeatOccupied");
		return ISA_VC_Crew.Available(slot, ChimeraCharacter.Cast(user));
	}

	override bool CanBeShownScript(IEntity user)
	{
		if (!super.CanBeShownScript(user))
			return false;
		return ISA_VC_SeatRules.Get().ShowSeat(GetOwner(), GetCompartmentSlot(), user);
	}

	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		ISA_VC_SeatRules rules = ISA_VC_SeatRules.Get();
		if (!rules.Direct(pOwnerEntity) && !rules.OnPlatform(pOwnerEntity))
		{
			super.PerformAction(pOwnerEntity, pUserEntity);
			return;
		}
		if (rules.CanEnter(pOwnerEntity))
			ISA_VC_Crew.Enter(pOwnerEntity, GetCompartmentSlot(), pUserEntity);
	}
}

modded class SCR_GetOutAction
{
	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		ISA_VC_SeatRules rules = ISA_VC_SeatRules.Get();
		if (rules.OnPlatform(pOwnerEntity))
			ISA_VC_Crew.Leave(pOwnerEntity, pUserEntity, GetRelevantDoorIndex(pUserEntity), true);
		else if (rules.Direct(pOwnerEntity))
			ISA_VC_Crew.Leave(pOwnerEntity, pUserEntity, -1, false);
		else
			super.PerformAction(pOwnerEntity, pUserEntity);
	}
}
