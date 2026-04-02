class ActionTeleportCompass : ActionSingleUseBase
{
	void ActionTeleportCompass()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_PICKUP_HANDS;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ALL;
		m_Text = "Utiliser la boussole";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINone;
		m_ConditionTarget = new CCTNone;
	}

	override bool HasTarget()
	{
		return false;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!player || !item)
			return false;

		if (item.GetType() != "MH_ART_Compas_Redux")
			return false;

		return player.GetItemInHands() == item;
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player)
			return;

		if (ArtefactEffectsManager.g_ArtefactEffectsManager == null)
			ArtefactEffectsManager.g_ArtefactEffectsManager = new ArtefactEffectsManager();

		string msg;
		if (!ArtefactEffectsManager.g_ArtefactEffectsManager.TryTeleportWithCompass(action_data.m_Player, msg))
		{
			if (msg != string.Empty)
				action_data.m_Player.MessageStatus(msg);
			return;
		}

		if (msg != string.Empty)
			action_data.m_Player.MessageStatus(msg);
	}
}

modded class MH_ART_Compas_Redux
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTeleportCompass);
	}
}
