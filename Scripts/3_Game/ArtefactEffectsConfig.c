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
	// Terje Medicine (si TerjeMedicine chargé) — valeurs par seconde
	float sepsisAmount;        // septicémie
	float pain;                // douleur
	float influenza;           // grippe
	float overdose;            // overdose
	float poison;              // poison / toxique
	float biohazard;           // biohazard
	float zVirus;              // virus zombie
	float contusion;           // contusion
	float hematomas;           // hématomes
	float mind;                // mental / psy
	float sleeping;            // fatigue / sommeil
	float rabies;              // rage
	// Terje Medicine — entiers / booléen
	int stubWounds;            // plaies par éclat : delta par tick (négatif = retirer)
	int viscera;               // viscères : 0 = false, 1 = true (appliqué chaque tick)
	int painLevel;             // niveau douleur 0–3 ; -1 = ne pas modifier
}

class ArtefactEffectsConfigData
{
	float tickIntervalSeconds;
	ref array<ref ArtefactEffectEntry> artefacts;
	ref CompassTeleportConfig compassTeleport;
}

class CompassTeleportLocation
{
	string name;
	float x;
	float y;
	float z;
}

class CompassTeleportConfig
{
	int enabled;
	int randomLocation;
	int cooldownSeconds;
	ref array<ref CompassTeleportLocation> locations;
}
