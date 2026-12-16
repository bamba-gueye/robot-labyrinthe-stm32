# Robot résolveur de labyrinthe — STM32

Robot autonome conçu pour un tournoi de résolution de labyrinthe : trouver le chemin de la sortie le plus rapidement possible, sur un tracé inconnu à l'avance.

Projet réalisé en groupe de 3 étudiants dans le cadre du BUT GEII (IUT d'Aix-Marseille), module AP29, semestre 3 (2e année). Volume du projet : 35 h encadrées au premier semestre + 40 h au second, plus des heures en libre accès en salle robotique.

🎥 **Vidéo du test du robot :**

https://github.com/user-attachments/assets/a2852d67-95de-4439-99f9-838139ca8557

## Le défi

- Robot contenu dans un cube de **150 mm** de côté maximum, autonome, avec sa propre source d'énergie, sans communication vers l'extérieur pendant l'épreuve.
- **3 minutes** maximum par essai pour atteindre l'arrivée, **3 essais** par robot ; le plus rapide gagne.
- Le labyrinthe ne doit pas être programmé à l'avance : le robot doit le découvrir et le résoudre par lui-même.

## Conception

Le projet a commencé par un schéma d'agencement des composants dessiné à taille réelle sur papier, pour décider de l'implantation sur le circuit et le châssis.

![Agencement des composants dessiné à la main](images/01-agencement-papier.jpg)

## Électronique

La carte électronique a été conçue sous **Proteus** (schéma puis routage), gravée et soudée par nos soins. Elle intègre :

- **5 capteurs infrarouges CNY70** : 1 à l'avant pour détecter une sortie de piste, 2 pour le suivi de ligne, 1 à gauche et 1 à droite pour détecter les passages latéraux
- Une carte de développement **STM32 Nucleo-F303K8**, programmée en C++ sous l'IDE Arm Mbed (Mbed OS)
- Un pont en H **L298N** pour piloter les 2 moteurs **Pololu** (50:1 Micro Metal Gearmotor HP, roues 42 × 19 mm)
- Une alimentation par batterie 3,7 V avec module boost réglable (LM2577) et régulateur 7805
- Une bille de roulement Pololu et un interrupteur ON/ON

![Schéma électrique sous Proteus](images/02-schema-electrique-proteus.png)

![Routage du circuit imprimé sous Proteus](images/03-routage-pcb-proteus.png)

La carte gravée (version « MBG V1 »), avant la soudure des composants :

![Carte gravée MBG V1 avant soudure](images/11-carte-gravee-mbg-v1.jpg)

La carte réalisée, vue de dessus puis de dessous avec les capteurs :

![Carte électronique, face composants](images/04-carte-dessus.jpg)

![Carte électronique, face capteurs](images/05-carte-dessous.jpg)

## Mécanique

Le châssis a été modélisé en 3D sous **Tinkercad**, en tenant compte des dimensions et emplacements de chaque composant et du câblage, dans la limite des 150 mm du règlement : **145 × 90 × 5 mm**. Il a ensuite été imprimé en 3D, avec l'emplacement de la batterie intégré.

![Modélisation 3D du châssis sous Tinkercad](images/06-chassis-3d-tinkercad.jpg)

![Châssis imprimé avec la batterie dans son emplacement](images/07-chassis-reel-batterie.jpg)

![Châssis imprimé, vue de dessus](images/08-chassis-dessus.jpg)

![Châssis imprimé, vue de profil](images/09-chassis-profil.jpg)

## Tests

La carte a été testée sur alimentation de laboratoire, avec mesures au multimètre pour valider l'alimentation et les signaux avant l'intégration complète.

![Tests de la carte sur alimentation de laboratoire](images/10-tests-carte-alimentation.jpg)

Le robot en action sur le tracé du labyrinthe ligne : suivi de ligne, gestion des intersections et arrivée sur le cercle noir.

![Le robot pendant le test, en approche du cercle d'arrivée](images/12-test-video-arrivee.jpg)

[![Vidéo du test du robot labyrinthe](images/video-test-robot.gif)](https://github.com/bamba-gueye/robot-labyrinthe-stm32/raw/main/video-test-robot.mp4)

*▶️ Clique sur l'animation pour voir la vidéo complète du test (14 s).*

## État d'avancement

Ce dépôt documente la phase de conception (compte-rendu 1 du projet, janvier 2026) : agencement, schéma électrique, routage, fabrication de la carte et du châssis. Le code STM32 et les résultats des essais seront ajoutés ici.

## Compétences mobilisées

STM32 · Proteus (schéma, routage, simulation) · capteurs infrarouges · commande de moteurs (pont en H) · alimentation embarquée · modélisation et impression 3D (Tinkercad) · câblage et soudure
