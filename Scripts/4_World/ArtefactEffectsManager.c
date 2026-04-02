class ArtefactEffectsManager
{
	static const string CONFIG_DIR = "$profile:CustomArtefactReduxFREE";
	static const string CONFIG_PATH = "$profile:CustomArtefactReduxFREE/ArtefactEffects.json";

	protected ref ArtefactEffectsConfigData m_Config;
	protected float m_LastTickTime;
	protected int m_TickIntervalMs;
	protected ref map<string, int> m_LastCompassTeleportByPlayer;

	static ref ArtefactEffectsManager g_ArtefactEffectsManager;

	void ArtefactEffectsManager()
	{
		m_Config = null;
		m_LastTickTime = 0;
		m_TickIntervalMs = 1000;
		m_LastCompassTeleportByPlayer = new map<string, int>();
		LoadConfig();
	}

	string GetDefaultConfigJson()
	{
		string s = "{\"tickIntervalSeconds\":1,\"artefacts\":[";
		string blk = "\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3,\"radiation\":0,\"radiationReduction\":0,\"stamina\":0,\"sepsisAmount\":0,\"pain\":0,\"influenza\":0,\"overdose\":0,\"poison\":0,\"biohazard\":0,\"zVirus\":0,\"contusion\":0,\"hematomas\":0,\"mind\":0,\"sleeping\":0,\"rabies\":0,\"stubWounds\":0,\"viscera\":-1,\"painLevel\":-1";
		s = s + "{\"className\":\"MH_ART_BloodStone_Redux\"," + blk + "},";
		s = s + "{\"className\":\"MH_ART_GoldFish_Redux\"," + blk + "},";
		s = s + "{\"className\":\"MH_ART_Kristal_Redux\"," + blk + "},";
		s = s + "{\"className\":\"MH_ART_Battery_Redux\"," + blk + "},";
		s = s + "{\"className\":\"MH_ART_Busi_Redux\"," + blk + "},";
		s = s + "{\"className\":\"MH_ART_FireBall_Redux\"," + blk + "},";
		s = s + "{\"className\":\"MH_ART_Gravi_Redux\"," + blk + "},";
		s = s + "{\"className\":\"MH_ART_Soul_Redux\"," + blk + "},";
		s = s + "{\"className\":\"MH_ART_Meduza_Redux\"," + blk + "},";
		s = s + "{\"className\":\"MH_ART_Monolith_Redux\"," + blk + "},";
		s = s + "{\"className\":\"MH_ART_Compas_Redux\"," + blk + "}],";
		s = s + "\"compassTeleport\":{\"enabled\":0,\"randomLocation\":1,\"cooldownSeconds\":60,\"locations\":[{\"name\":\"Center\",\"x\":7500,\"y\":0,\"z\":7500}]}}";
		return s;
	}

	void EnsureConfigFileExists()
	{
		if (FileExist(CONFIG_PATH))
			return;
		if (!MakeDirectory(CONFIG_DIR))
		{
			Print("[ArtefactEffects] Could not create directory: " + CONFIG_DIR);
			return;
		}
		FileHandle f = OpenFile(CONFIG_PATH, FileMode.WRITE);
		if (f != 0)
		{
			FPrintln(f, GetDefaultConfigJson());
			CloseFile(f);
			Print("[ArtefactEffects] Created default config: " + CONFIG_PATH);
		}
		else
			Print("[ArtefactEffects] Could not write config file: " + CONFIG_PATH);
	}

	void LoadConfig()
	{
		string errorMsg;
		ref ArtefactEffectsConfigData data = new ArtefactEffectsConfigData();

		EnsureConfigFileExists();

		if (JsonFileLoader<ArtefactEffectsConfigData>.LoadFile(CONFIG_PATH, data, errorMsg))
		{
			m_Config = data;
			if (m_Config.tickIntervalSeconds > 0)
				m_TickIntervalMs = (int)(m_Config.tickIntervalSeconds * 1000);
			int artefactCount = 0;
			if (m_Config.artefacts)
				artefactCount = m_Config.artefacts.Count();
			Print("[ArtefactEffects] Config loaded: " + CONFIG_PATH + ", artefacts: " + artefactCount);
		}
		else
		{
			Print("[ArtefactEffects] Failed to load config: " + CONFIG_PATH + " - " + errorMsg);
			m_Config = null;
		}
	}

	ArtefactEffectEntry GetEffectsForClass(string className)
	{
		if (!m_Config || !m_Config.artefacts) return null;
		for (int i = 0; i < m_Config.artefacts.Count(); i++)
		{
			ArtefactEffectEntry e = m_Config.artefacts.Get(i);
			if (e && e.className == className)
				return e;
		}
		return null;
	}

	EntityAI GetBeltAttachment(PlayerBase player)
	{
		if (!player) return null;
		GameInventory inv = player.GetHumanInventory();
		if (!inv) return null;
		int slotId = InventorySlots.GetSlotIdFromString("Hips");
		return inv.FindAttachment(slotId);
	}

	EntityAI GetAttachmentBySlotName(EntityAI parent, string slotName)
	{
		if (!parent || !parent.GetInventory()) return null;
		int slotId = InventorySlots.GetSlotIdFromString(slotName);
		return parent.GetInventory().FindAttachment(slotId);
	}

	EntityAI GetFirstArtefactFromBeltContainer(EntityAI container)
	{
		if (!container || !container.GetInventory()) return null;
		int id1 = InventorySlots.GetSlotIdFromString("Artifacts1");
		int id2 = InventorySlots.GetSlotIdFromString("Artifacts2");
		int id3 = InventorySlots.GetSlotIdFromString("Artifacts3");
		int slotCount = container.GetInventory().GetAttachmentSlotsCount();
		for (int i = 0; i < slotCount; i++)
		{
			int slotId = container.GetInventory().GetAttachmentSlotId(i);
			if (slotId == id1 || slotId == id2 || slotId == id3)
			{
				EntityAI att = container.GetInventory().GetAttachmentFromIndex(i);
				if (att && att.IsKindOf("MH_ART_Redux_Base"))
					return att;
			}
		}
		return null;
	}

	void CollectActiveArtefacts(PlayerBase player, array<EntityAI> outArtefacts)
	{
		if (!player || !m_Config) return;

		EntityAI inHands = player.GetItemInHands();
		if (inHands && GetEffectsForClass(inHands.GetType()) != null)
		{
			outArtefacts.Insert(inHands);
			return;
		}

		EntityAI belt = GetBeltAttachment(player);
		if (!belt || belt.GetType() != "BeltSGEContainer_Sunrise_Belt")
			return;

		EntityAI container = GetAttachmentBySlotName(belt, "Belt_Cont");
		if (!container) return;

		string c = container.GetType();
		if (c != "SGE_Stalker_Belt_Cont1" && c != "SGE_Stalker_Belt_Cont2" && c != "SGE_Stalker_Belt_Cont3")
			return;

		int id1 = InventorySlots.GetSlotIdFromString("Artifacts1");
		int id2 = InventorySlots.GetSlotIdFromString("Artifacts2");
		int id3 = InventorySlots.GetSlotIdFromString("Artifacts3");
		int slotCount = container.GetInventory().GetAttachmentSlotsCount();
		for (int i = 0; i < slotCount; i++)
		{
			int slotId = container.GetInventory().GetAttachmentSlotId(i);
			if (slotId == id1 || slotId == id2 || slotId == id3)
			{
				EntityAI att = container.GetInventory().GetAttachmentFromIndex(i);
				if (att && att.IsKindOf("MH_ART_Redux_Base"))
				{
					ArtefactEffectEntry ef = GetEffectsForClass(att.GetType());
					if (ef)
						outArtefacts.Insert(att);
				}
			}
		}
	}

	void ApplyEffectsToPlayer(PlayerBase player, ArtefactEffectEntry effects)
	{
		if (!player || !effects) return;

		float qty = effects.drainQty;
		if (qty <= 0) qty = 1.0;

		if (effects.enablehealth != 0 && effects.health != 0)
			player.AddHealth("GlobalHealth", "Health", effects.health * qty);

		if (effects.enableblood != 0 && effects.blood != 0)
			player.AddHealth("GlobalHealth", "Blood", effects.blood * qty);

		if (effects.enableshock != 0 && effects.shock != 0)
			player.AddHealth("GlobalHealth", "Shock", effects.shock * qty);

		float secondsThisTick = GetTickIntervalMs() / 1000.0;

		if (effects.stamina != 0 && player.GetStatStamina() != null)
		{
			float s = player.GetStatStamina().Get();
			float maxSta = player.GetStatStamina().GetMax();
			float newSta = Math.Clamp(s + effects.stamina * secondsThisTick * qty, 0, maxSta);
			player.GetStatStamina().Set(newSta);
		}

		if (effects.enablefood != 0 && effects.food != 0 && player.GetStatEnergy() != null)
		{
			float e = player.GetStatEnergy().Get();
			float maxE = player.GetStatEnergy().GetMax();
			player.GetStatEnergy().Set(Math.Clamp(e + effects.food * qty, 0, maxE));
		}

		if (player.GetTerjeStats() != null)
		{
			if (effects.radiation != 0)
				player.AddTerjeRadiation(effects.radiation * qty);
			if (effects.radiationReduction != 0)
			{
				float acc = player.GetTerjeStats().GetRadiationAccumulated();
				player.GetTerjeStats().SetRadiationAccumulated(Math.Max(0, acc - effects.radiationReduction * qty));
			}
			float add = 0;
			if (effects.sepsisAmount != 0)
			{
				add = effects.sepsisAmount * secondsThisTick;
				player.GetTerjeStats().SetSepsisValue(Math.Clamp(player.GetTerjeStats().GetSepsisValue() + add, 0, 1000));
			}
			if (effects.pain != 0)
			{
				add = effects.pain * secondsThisTick;
				player.GetTerjeStats().SetPainValue(Math.Clamp(player.GetTerjeStats().GetPainValue() + add, 0, 1000));
			}
			if (effects.influenza != 0)
			{
				add = effects.influenza * secondsThisTick;
				player.GetTerjeStats().SetInfluenzaValue(Math.Clamp(player.GetTerjeStats().GetInfluenzaValue() + add, 0, 1000));
			}
			if (effects.overdose != 0)
			{
				add = effects.overdose * secondsThisTick;
				player.GetTerjeStats().SetOverdoseValue(Math.Clamp(player.GetTerjeStats().GetOverdoseValue() + add, 0, 1000));
			}
			if (effects.poison != 0)
			{
				add = effects.poison * secondsThisTick;
				player.GetTerjeStats().SetPoisonValue(Math.Clamp(player.GetTerjeStats().GetPoisonValue() + add, 0, 1000));
			}
			if (effects.biohazard != 0)
			{
				add = effects.biohazard * secondsThisTick;
				player.GetTerjeStats().SetBiohazardValue(Math.Clamp(player.GetTerjeStats().GetBiohazardValue() + add, 0, 1000));
			}
			if (effects.zVirus != 0)
			{
				add = effects.zVirus * secondsThisTick;
				player.GetTerjeStats().SetZVirusValue(Math.Clamp(player.GetTerjeStats().GetZVirusValue() + add, 0, 1000));
			}
			if (effects.contusion != 0)
			{
				add = effects.contusion * secondsThisTick;
				player.GetTerjeStats().SetContusionValue(Math.Clamp(player.GetTerjeStats().GetContusionValue() + add, 0, 1000));
			}
			if (effects.hematomas != 0)
			{
				add = effects.hematomas * secondsThisTick;
				player.GetTerjeStats().SetHematomas(Math.Clamp(player.GetTerjeStats().GetHematomas() + add, 0, 100));
			}
			if (effects.mind != 0)
			{
				add = effects.mind * secondsThisTick;
				player.GetTerjeStats().SetMindValue(Math.Clamp(player.GetTerjeStats().GetMindValue() + add, 0, 1000));
			}
			if (effects.sleeping != 0)
			{
				add = effects.sleeping * secondsThisTick;
				player.GetTerjeStats().SetSleepingValue(Math.Clamp(player.GetTerjeStats().GetSleepingValue() + add, 0, 1000));
			}
			if (effects.rabies != 0)
			{
				add = effects.rabies * secondsThisTick;
				player.GetTerjeStats().SetRabiesValue(Math.Clamp(player.GetTerjeStats().GetRabiesValue() + add, 0, 1000));
			}
			if (effects.stubWounds != 0)
			{
				int stubs = player.GetTerjeStats().GetStubWounds() + effects.stubWounds;
				player.GetTerjeStats().SetStubWounds(Math.Max(0, stubs));
			}
			if (effects.viscera == 0 || effects.viscera == 1)
				player.GetTerjeStats().SetViscera(effects.viscera == 1);
			if (effects.painLevel >= 0 && effects.painLevel <= 3)
				player.GetTerjeStats().SetPainLevel(effects.painLevel);
		}

		if (effects.enablewater != 0 && effects.water != 0 && player.GetStatWater() != null)
		{
			float w = player.GetStatWater().Get();
			float maxWat = player.GetStatWater().GetMax();
			player.GetStatWater().Set(Math.Clamp(w + effects.water * qty, 0, maxWat));
		}
	}

	void ServerTick()
	{
		if (!GetGame().IsMultiplayer() || !GetGame().IsServer()) return;
		if (!m_Config || !m_Config.artefacts) return;

		int now = GetGame().GetTime();
		if (now - m_LastTickTime < m_TickIntervalMs) return;
		m_LastTickTime = now;

		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);
		for (int i = 0; i < players.Count(); i++)
		{
			PlayerBase player = PlayerBase.Cast(players.Get(i));
			if (!player || !player.IsAlive()) continue;

			array<EntityAI> activeArtefacts = new array<EntityAI>();
			CollectActiveArtefacts(player, activeArtefacts);
			for (int j = 0; j < activeArtefacts.Count(); j++)
			{
				EntityAI artefact = activeArtefacts.Get(j);
				ArtefactEffectEntry effects = GetEffectsForClass(artefact.GetType());
				if (effects)
					ApplyEffectsToPlayer(player, effects);
			}
		}
	}

	int GetTickIntervalMs()
	{
		return m_TickIntervalMs;
	}

	string GetPlayerTeleportKey(PlayerBase player)
	{
		if (!player)
			return string.Empty;

		PlayerIdentity id = player.GetIdentity();
		if (id)
		{
			string pid = id.GetPlainId();
			if (pid != string.Empty)
				return pid;
		}

		return player.ToString();
	}

	bool GetCompassTeleportLocation(out vector targetPos, out string targetName)
	{
		targetPos = "0 0 0";
		targetName = string.Empty;

		if (!m_Config || !m_Config.compassTeleport)
			return false;

		CompassTeleportConfig tpCfg = m_Config.compassTeleport;
		if (tpCfg.enabled == 0 || !tpCfg.locations || tpCfg.locations.Count() == 0)
			return false;

		int idx = 0;
		if (tpCfg.randomLocation != 0 && tpCfg.locations.Count() > 1)
			idx = Math.RandomIntInclusive(0, tpCfg.locations.Count() - 1);

		CompassTeleportLocation loc = tpCfg.locations.Get(idx);
		if (!loc)
			return false;

		targetPos = Vector(loc.x, loc.y, loc.z);
		targetName = loc.name;
		return true;
	}

	bool TryTeleportWithCompass(PlayerBase player, out string failReason)
	{
		failReason = string.Empty;

		if (!GetGame().IsServer() || !player || !player.IsAlive())
		{
			failReason = "Teleport indisponible.";
			return false;
		}

		EntityAI inHands = player.GetItemInHands();
		if (!inHands || inHands.GetType() != "MH_ART_Compas_Redux")
		{
			failReason = "Tenez la boussole en main.";
			return false;
		}

		vector targetPos;
		string targetName;
		if (!GetCompassTeleportLocation(targetPos, targetName))
		{
			failReason = "Aucune destination configuree.";
			return false;
		}

		int cooldownSeconds = 0;
		if (m_Config && m_Config.compassTeleport)
			cooldownSeconds = Math.Max(0, m_Config.compassTeleport.cooldownSeconds);

		if (cooldownSeconds > 0)
		{
			string key = GetPlayerTeleportKey(player);
			int lastMs = 0;
			if (m_LastCompassTeleportByPlayer.Find(key, lastMs))
			{
				int nowMs = GetGame().GetTime();
				int elapsed = nowMs - lastMs;
				int cooldownMs = cooldownSeconds * 1000;
				if (elapsed < cooldownMs)
				{
					int leftSec = Math.Ceil((cooldownMs - elapsed) / 1000.0);
					failReason = "Cooldown: " + leftSec.ToString() + "s.";
					return false;
				}
			}
		}

		player.SetPosition(targetPos);

		string finalKey = GetPlayerTeleportKey(player);
		m_LastCompassTeleportByPlayer.Set(finalKey, GetGame().GetTime());

		failReason = "tes dans la merde mon con";
		return true;
	}
}
