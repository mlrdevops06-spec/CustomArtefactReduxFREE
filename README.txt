Custom Artefact Redux FREE
=========================

Mod DayZ qui ajoute des effets configurables (santé, sang, choc, faim, soif) aux artefacts d'Artefact_Redux.
Les effets s'appliquent UNIQUEMENT quand le joueur tient l'artefact en main.

DÉPENDANCE
----------
  - Artefact_Redux (doit être chargé avant ce mod).

INSTALLATION
------------
  1. Placer le dossier "Custom Artefact Redux FREE" avec les autres mods (ex: dossier du serveur ou !Workshop).
  2. Ajouter "Custom Artefact Redux FREE" dans les mods de la mission, APRÈS Artefact_Redux.
  3. Le fichier config/ArtefactEffects.json est fourni par défaut. Vous pouvez le modifier pour ajuster les valeurs par artefact.

CONFIGURATION (config/ArtefactEffects.json)
-------------------------------------------
  - tickIntervalSeconds : fréquence d'application des effets en secondes (ex: 1.0 = toutes les secondes).
  - artefacts : liste des artefacts (classes MH_ART_*_Redux) avec pour chacun :
      className     : nom exact de la classe (ne pas modifier sauf si vous ajoutez un artefact).
      enablehealth  : 1 = activer effet santé, 0 = désactiver.
      health        : valeur à ajouter à la santé par tick (négatif = dégâts, positif = soin).
      enableblood   : idem pour le sang.
      blood         : valeur sang.
      enableshock   : idem pour le choc.
      shock         : valeur choc.
      enablefood    : idem pour la faim.
      food         : valeur faim.
      enablewater   : idem pour la soif.
      water        : valeur soif.
      drainQty     : multiplicateur appliqué aux valeurs (ex: 3.0 = les valeurs sont multipliées par 3 à chaque tick).

  Pour désactiver les effets pour un artefact : mettre les valeurs à 0 ou les enable* à 0.

CHEMIN DU FICHIER JSON
-----------------------
  Le mod charge le JSON depuis le chemin défini dans le script (par défaut "Custom Artefact Redux FREE/config/ArtefactEffects.json").
  Si le chargement échoue, vérifier que le fichier existe bien dans le dossier du mod et que le nom du dossier du mod est exactement "Custom Artefact Redux FREE".

NOTE
----
  Aucun fichier d'Artefact_Redux n'est modifié. Ce mod utilise uniquement les noms de classes des artefacts pour détecter l'item en main et appliquer les effets.

STRUCTURE DU MOD
----------------
  config/ArtefactEffects.json   - Configuration des effets par artefact (éditable).
  Scripts/3_Game/ArtefactEffectsConfig.c  - Classes de données pour le JSON.
  Scripts/4_World/ArtefactEffectsManager.c - Chargement config + application des effets (serveur).
  Scripts/5_Mission/MissionServer.c       - Démarrage du tick serveur.

  Si votre version de DayZ n'a pas PlayerBase.GetItemInHands(), remplacer dans ArtefactEffectsManager.c
  par la méthode appropriée (ex. GetHumanInventory().GetEntityInHands() selon la doc de votre version).

EFFETS PAR ARTEFACT (résumé)
----------------------------

  Artefact        | Bonus (effet dans le mod)              | Malus (effet dans le mod)
  ----------------|----------------------------------------|------------------------------------------
  Busi            | Regen sang, réduction radiation        | Radiation faible, fatigue, sepsis ~4 %
  Battery         | Stamina +, résistance choc (shock)     | Radiation
  BloodStone      | Regen sang                             | Radiation constante, sepsis 5 %
  Soul            | Regen santé                             | Radiation modérée
  FireBall        | Regen sang (cautérisation)              | Radiation faible, déshydratation (eau)
  GoldFish        | Endurance (stamina +)                   | Ponction vie, radiation faible
  Gravi           | —                                      | Radiation faible, fatigue
  Kristal         | Réduction absorption radiations        | Émet radiations, fatigue
  Meduza          | —                                      | Ponction vie, fatigue
  Compas          | —                                      | Aucun (à définir)
  Monolith        | Protection radiations                  | Ponction vie, fatigue


