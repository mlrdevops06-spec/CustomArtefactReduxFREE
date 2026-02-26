// Injection dans MissionServer : crée le manager et appelle ServerTick à chaque frame.
// Aucune modification de la mission nécessaire.

modded class MissionServer
{
	override void OnUpdate(float timeslice)
	{
		super.OnUpdate(timeslice);
		if (ArtefactEffectsManager.g_ArtefactEffectsManager == null)
			ArtefactEffectsManager.g_ArtefactEffectsManager = new ArtefactEffectsManager();
		ArtefactEffectsManager.g_ArtefactEffectsManager.ServerTick();
	}
};
