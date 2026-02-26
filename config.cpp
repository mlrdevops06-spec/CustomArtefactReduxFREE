class CfgPatches
{
	class CustomArtefactReduxFREE
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = { "DZ_Data", "DZ_Scripts", "MH_Artefact_Redux", "TerjeCore", "TerjeRadiation", "TerjeMedicine" };
	};
};

class CfgMods
{
	class CustomArtefactReduxFREE
	{
		dir = "CustomArtefactReduxFREE";
		name = "Custom Artefact Redux FREE";
		picture = "";
		action = "";
		hideName = 1;
		hidePicture = 1;
		author = "";
		version = "1.0";
		type = "mod";
		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] = { "CustomArtefactReduxFREE/Scripts/3_Game" };
			};
			class worldScriptModule
			{
				value = "";
				files[] = { "CustomArtefactReduxFREE/Scripts/4_World" };
			};
			class missionScriptModule
			{
				value = "";
				files[] = { "CustomArtefactReduxFREE/Scripts/5_Mission" };
			};
		};
	};
};
