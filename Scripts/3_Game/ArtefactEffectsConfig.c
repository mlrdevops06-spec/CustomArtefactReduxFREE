// Classes pour JsonFileLoader (ArtefactEffects.json)
// Ne pas modifier Artefact_Redux.

class ArtefactEffectEntry
{
	string className;
	int enablehealth;
	float health;
	int enableblood;
	float blood;
	int enableshock;
	float shock;
	int enablefood;
	float food;
	int enablewater;
	float water;
	float drainQty;
	// Terje Radiation (Medicine/Radiation uniquement, pas de skills)
	float radiation;           // malus : ajout de radiation par tick (> 0)
	float radiationReduction;  // bonus : réduction de radiation par tick (> 0)
	// Stamina : bonus ou malus par tick (négatif = fatigue)
	float stamina;
	// Terje Medicine : septicémie (si TerjeMedicine chargé)
	float sepsisChance;        // chance 0–100 par tick de déclencher
	float sepsisAmount;        // valeur ajoutée à la sepsis quand déclenchée
	// Hydratation : delta eau par tick (négatif = déshydratation)
	float hydration;
}

class ArtefactEffectsConfigData
{
	float tickIntervalSeconds;
	ref array<ref ArtefactEffectEntry> artefacts;
}
