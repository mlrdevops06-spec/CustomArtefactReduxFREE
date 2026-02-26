// Manager qui charge le JSON et applique les effets des artefacts (artefact en main uniquement).
// S'exécute côté serveur. Ne modifie pas Artefact_Redux.
// Le dossier profile/CustomArtefactReduxFREE et le JSON sont créés automatiquement si absents.

// Singleton / module pour charger la config et fournir les données
class ArtefactEffectsManager
{
	static const string CONFIG_DIR = "$profile:CustomArtefactReduxFREE";
	static const string CONFIG_PATH = "$profile:CustomArtefactReduxFREE/ArtefactEffects.json";

	protected ref ArtefactEffectsConfigData m_Config;
	protected float m_LastTickTime;
	protected int m_TickIntervalMs;

	static ref ArtefactEffectsManager g_ArtefactEffectsManager;

	void ArtefactEffectsManager()
	{
		m_Config = null;
		m_LastTickTime = 0;
		m_TickIntervalMs = 1000;
		LoadConfig();
	}

	string GetDefaultConfigJson()
	{
		string s = "{\"tickIntervalSeconds\":1,\"artefacts\":[";
		string blk = "\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3,\"radiation\":0,\"radiationReduction\":0,\"stamina\":0,\"sepsisChance\":0,\"sepsisAmount\":0,\"hydration\":0";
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
		s = s + "{\"className\":\"MH_ART_Compas_Redux\"," + blk + "}";
		s = s + "]}";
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

	void ApplyEffectsToPlayer(PlayerBase player, ArtefactEffectEntry effects)
	{
		if (!player || !effects) return;

		float qty = effects.drainQty;
		if (qty <= 0) qty = 1.0;

		// Health, Blood, Shock : API DayZ = AddHealth(zone, type, amount)
		if (effects.enablehealth != 0 && effects.health != 0)
			player.AddHealth("GlobalHealth", "Health", effects.health * qty);

		if (effects.enableblood != 0 && effects.blood != 0)
			player.AddHealth("GlobalHealth", "Blood", effects.blood * qty);

		if (effects.enableshock != 0 && effects.shock != 0)
			player.AddHealth("GlobalHealth", "Shock", effects.shock * qty);

		// Terje Radiation : malus (ajout) et bonus (réduction)
		if (player.GetTerjeStats() != null)
		{
			if (effects.radiation != 0)
				player.AddTerjeRadiation(effects.radiation * qty);
			if (effects.radiationReduction != 0)
			{
				float acc = player.GetTerjeStats().GetRadiationAccumulated();
				player.GetTerjeStats().SetRadiationAccumulated(Math.Max(0, acc - effects.radiationReduction * qty));
			}
			// Terje Medicine : septicémie (tirage au sort par tick)
			if (effects.sepsisChance > 0 && effects.sepsisAmount > 0 && Math.RandomFloat(0, 100) < effects.sepsisChance)
			{
				float v = player.GetTerjeStats().GetSepsisValue() + effects.sepsisAmount * qty;
				player.GetTerjeStats().SetSepsisValue(v);
			}
		}

		// Stamina : GetStatStamina() retourne un objet stat (Get/Set/GetMax), pas de variable typée pour éviter erreur template
		if (effects.stamina != 0 && player.GetStatStamina() != null)
		{
			float s = player.GetStatStamina().Get();
			float maxSta = player.GetStatStamina().GetMax();
			player.GetStatStamina().Set(Math.Clamp(s + effects.stamina * qty, 0, maxSta));
		}

		// Hydratation : delta eau (négatif = déshydratation)
		if (effects.hydration != 0 && player.GetStatWater() != null)
		{
			float w = player.GetStatWater().Get();
			float maxWat = player.GetStatWater().GetMax();
			player.GetStatWater().Set(Math.Clamp(w + effects.hydration * qty, 0, maxWat));
		}

		// Food (Energy) et Water (legacy) : via AddHealth si supporté
		if (effects.enablefood != 0 && effects.food != 0)
			player.AddHealth("GlobalHealth", "Energy", effects.food * qty);
		if (effects.enablewater != 0 && effects.water != 0)
			player.AddHealth("GlobalHealth", "Water", effects.water * qty);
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

			EntityAI itemInHands = player.GetItemInHands();
			if (!itemInHands) continue;

			string className = itemInHands.GetType();
			ArtefactEffectEntry effects = GetEffectsForClass(className);
			if (effects)
				ApplyEffectsToPlayer(player, effects);
		}
	}

	int GetTickIntervalMs()
	{
		return m_TickIntervalMs;
	}
}
