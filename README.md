# Robot résolveur de labyrinthe — STM32

Robot autonome conçu pour un tournoi de résolution de labyrinthe : trouver le chemin de la sortie le plus rapidement possible, sur un tracé inconnu à l'avance.

Projet réalisé en groupe de 3 étudiants dans le cadre du BUT GEII (IUT d'Aix-Marseille), module AP29, semestre 3 (2e année). Volume du projet : 35 h encadrées au premier semestre + 40 h au second, plus des heures en libre accès en salle robotique.

## Le défi

- Robot contenu dans un cube de **150 mm** de côté maximum, autonome, avec sa propre source d'énergie, sans communication vers l'extérieur pendant l'épreuve.
- **3 minutes** maximum par essai pour atteindre l'arrivée, **3 essais** par robot ; le plus rapide gagne.
- Le labyrinthe ne doit pas être programmé à l'avance : le robot doit le découvrir et le résoudre par lui-même.

![Le tracé du labyrinthe](images/15-trace-labyrinthe.jpg)

## Conception

Le projet a commencé par un schéma d'agencement des composants dessiné à taille réelle sur papier, pour décider de l'implantation sur le circuit et le châssis.

![Agencement des composants dessiné à la main](images/01-agencement-papier.jpg)

## Architecture

![Architecture initiale du robot](images/16-architecture-initiale.png)

*Architecture initiale du robot, conçue au départ du projet : 5 capteurs CNY70, carte STM32 Nucleo-F303K8, pont en H L298N et deux moteurs avec encodeurs. La réalisation a ensuite évolué et certains composants ont changé ; les caractéristiques finales du robot sont celles décrites dans les sections ci-dessous (alimentation 3,7 V avec module boost LM2577).*

## Électronique

La carte électronique a été conçue sous **Proteus** (schéma puis routage), gravée et soudée par nos soins. Elle intègre :

- **5 capteurs infrarouges CNY70** : 1 à l'avant pour détecter une sortie de piste, 2 pour le suivi de ligne, 1 à gauche et 1 à droite pour détecter les passages latéraux
- Une carte de développement **STM32 Nucleo-F303K8**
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

![Dessous du châssis imprimé, logement batterie](images/14-chassis-dessous-batterie.jpg)

## Programmation

Le robot est programmé en **C++ sous Mbed OS** (Keil Studio), sur la carte **STM32 Nucleo-F303K8**. Le code source est dans ce dépôt : [`main.cpp`](main.cpp).

Le programme assure le suivi de ligne et la gestion des intersections du labyrinthe :

- **Régulation PD** : l'écart entre le robot et la ligne est calculé à partir des 5 capteurs CNY70, puis corrigé avec un gain proportionnel (kp = 0,67) et un gain dérivé (kd = 0,1), vitesse maximale limitée à 0,45.
- **Commande des moteurs** : signaux PWM (EnA, EnB) et sens de rotation (IN1 à IN4) vers le pont en H L298N.
- **Encodeurs** : comptage par interruptions, distance par tick de 0,156 et entraxe des roues de 98 mm pour mesurer les déplacements, avancer d'une distance précise et pivoter de 90° ou 180°.
- **Gestion des intersections** : quand 3 capteurs ou plus voient la ligne, le robot avance de 40 mm, relit les capteurs et classe la configuration (croix, T, virage à gauche ou à droite, impasse) avant de choisir sa direction.

![Projet Robot_Labyrinthe dans Keil Studio](images/17-keil-studio-projet-v3.png)

*Capture du projet dans Keil Studio : brochage, gains de régulation et encodeurs.*

Le programme a été développé en équipe : assemblage et ajustements communs, chacun apportant ses parties. La version publiée ici (V2, mai 2026) est celle échangée pendant le projet ; une version V3 a ensuite fait évoluer le brochage, visible sur la capture ci-dessus.

## Tests

La carte a été testée sur alimentation de laboratoire, avec mesures au multimètre pour valider l'alimentation et les signaux avant l'intégration complète.

![Tests de la carte sur alimentation de laboratoire](images/10-tests-carte-alimentation.jpg)

Le robot en action sur le tracé du labyrinthe ligne : suivi de ligne, gestion des intersections et arrivée sur le cercle noir.

![Le robot sur la piste, vue d'ensemble](images/13-test-piste-vue-ensemble.png)

🎥 [Voir la vidéo du test](https://github.com/bamba-gueye/robot-labyrinthe-stm32/issues/1)

## État d'avancement

Ce dépôt documente la conception (compte-rendu 1 du projet, janvier 2026), la réalisation de la carte et du châssis, et le code STM32 du robot (`main.cpp`, version V2 de mai 2026). La plateforme Mbed ayant fermé en juillet 2026, le code a été récupéré depuis les échanges du groupe.

## Compétences mobilisées

STM32 · C++ / Mbed OS · régulation PD · Proteus (schéma, routage) · capteurs infrarouges · commande de moteurs (pont en H) · encodeurs · alimentation embarquée · modélisation et impression 3D (Tinkercad) · câblage et soudure
