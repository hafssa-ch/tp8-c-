# Exercice 1 : Gestion de périphériques audio

## Classe abstraite : 
SortieAudio avec méthodes virtuelles pures ouvrir(), jouer(const std::string&), fermer().

## Classes dérivées :
HautParleur, CasqueBT, SortieHDMI.

## Fonctionnalité principale :
tester tous les périphériques via une fonction tester(SortieAudio*) utilisant le polymorphisme.

## Concepts clés :
Polymorphisme dynamique via pointeurs de classe de base.
Nécessité d’un destructeur virtuel pour éviter les fuites mémoire.
Tableaux de pointeurs vers des objets hétérogènes.
<img width="925" height="599" alt="image" src="https://github.com/user-attachments/assets/2bf268da-95f2-49a2-a799-2280b097fc41" />

 
# Exercice 2 : Moteur de rendu 3D

## Classe abstraite :
Lumiere avec méthode virtuelle pure float intensite(const Vec3& position).

## Classes dérivées :
LumiereDirectionnelle, LumierePonctuelle, LumiereSpot.

## Fonctionnalité principale :
calculer l’éclairage total d’un point en sommant les intensités de toutes les lumières.

## Concepts clés :
Utilisation de std::unique_ptr pour la gestion automatique de la mémoire.
Polymorphisme et algorithmes (sommation d’intensité).
Flexibilité d’une collection hétérogène d’objets dérivés.
<img width="934" height="375" alt="image" src="https://github.com/user-attachments/assets/50a6a63e-5bb3-4369-bceb-ad590199950d" />


# Exercice 3 : Système de plugins de traitement de texte

## Classe abstraite : 
Plugin avec méthodes virtuelles pures nom() et traiter(const std::string&).

## Classes dérivées : 
CorrecteurOrthographique, TraducteurAnglais, AnalyseurStyle.

## Fonctionnalité principale : 
appliquer successivement différents plugins sur un texte saisi par l’utilisateur.

## Concepts clés :

Polymorphisme dans un environnement extensible.
Factory interne (Plugin::creerPlugin) pour instancier dynamiquement les plugins.
Transformation progressive d’un texte à travers plusieurs modules indépendants.

<img width="933" height="641" alt="image" src="https://github.com/user-attachments/assets/e6ad2973-be2d-474e-8c3f-6a6296feac15" />
