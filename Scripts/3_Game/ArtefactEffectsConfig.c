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
}

class ArtefactEffectsConfigData
{
	float tickIntervalSeconds;
	ref array<ref ArtefactEffectEntry> artefacts;
}
