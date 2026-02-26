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
		s = s + "{\"className\":\"MH_ART_BloodStone_Redux\",\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3},";
		s = s + "{\"className\":\"MH_ART_GoldFish_Redux\",\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3},";
		s = s + "{\"className\":\"MH_ART_Kristal_Redux\",\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3},";
		s = s + "{\"className\":\"MH_ART_Battery_Redux\",\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3},";
		s = s + "{\"className\":\"MH_ART_Busi_Redux\",\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3},";
		s = s + "{\"className\":\"MH_ART_FireBall_Redux\",\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3},";
		s = s + "{\"className\":\"MH_ART_Gravi_Redux\",\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3},";
		s = s + "{\"className\":\"MH_ART_Soul_Redux\",\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3},";
		s = s + "{\"className\":\"MH_ART_Meduza_Redux\",\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3},";
		s = s + "{\"className\":\"MH_ART_Monolith_Redux\",\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3},";
		s = s + "{\"className\":\"MH_ART_Compas_Redux\",\"enablehealth\":1,\"health\":0,\"enableblood\":1,\"blood\":0,\"enableshock\":1,\"shock\":0,\"enablefood\":1,\"food\":0,\"enablewater\":1,\"water\":0,\"drainQty\":3}";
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

		// Food (Energy) et Water : API non exposée sur PlayerBase en 1.28 (pas de GetStatObject/Add).
		// Les champs enablefood, food, enablewater, water restent dans le JSON pour compatibilité ;
		// ils pourront être réactivés si une API script est documentée pour modifier ENERGY/WATER.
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
