# Wolf3D

## Présentation

**Wolf3D** est un moteur de jeu en 3D inspiré du célèbre jeu de tir à la première personne *Wolfenstein 3D*. Ce projet représente l’aboutissement de techniques de programmation avancées, utilisant le **langage C** et la bibliothèque **CSFML** pour créer un moteur de rendu 3D entièrement fonctionnel. Le jeu intègre un moteur de raycasting, des entités dynamiques, une interface utilisateur interactive, et une architecture modulaire pensée pour être évolutive et maintenable.

L’objectif de ce projet est de fournir une expérience de jeu immersive tout en démontrant la puissance de la programmation bas niveau et d’algorithmes efficaces. Il s’agit également d’un exercice d’apprentissage dans le développement de jeux, la programmation graphique et les principes d’ingénierie logicielle.

---

## Fonctionnalités

- **Moteur de Raycasting** : Un moteur de rendu 2.5D qui simule un environnement 3D à l’aide de techniques de raycasting.
- **Entités Dynamiques** : Prise en charge d’entités interactives comme les joueurs, ennemis et objets.
- **Scènes Personnalisables** : Système modulaire de gestion de scènes pour créer des menus, niveaux et états du jeu.
- **Interface Interactive** : Boutons survolables, éléments cliquables et animations pour une expérience utilisateur soignée.
- **Intégration Audio** : Musique de fond et effets sonores via le module audio de CSFML.
- **Éditeur de Cartes** : Outil séparé pour la création et l’édition de cartes du jeu.

---

## Prérequis

Avant de compiler et exécuter le projet, assurez-vous d’avoir les éléments suivants installés sur votre système :

- **GCC** (GNU Compiler Collection)
- **Make** (Outil d’automatisation de la compilation)
- **CSFML** (Simple and Fast Multimedia Library pour C)
- **Git** (Système de gestion de version)

Sur Linux, vous pouvez installer les dépendances nécessaires avec la commande suivante :

```bash
sudo apt update && sudo apt install build-essential libcsfml-dev git
```

---

## Compilation du Projet

### Cloner le Dépôt

Commencez par cloner le dépôt sur votre machine locale :

```bash
git clone https://github.com/Akinator31/The-Wolf3D
cd The-Wolf3D
```

### Compiler le Projet

Pour compiler le projet, il suffit de lancer la commande suivante :

```bash
make
```

Cela compilera le code source et générera l’exécutable `wolf3D` dans le répertoire du projet.

### Compilation en Mode Debug

Pour compiler le projet avec les symboles de débogage et l’activation de l’assainisseur d’adresses :

```bash
make debug
```

### Nettoyage Complet

Pour supprimer tous les fichiers compilés et repartir sur une base propre :

```bash
make fclean
```

---

## Lancement du Projet

Une fois le projet compilé, vous pouvez lancer le jeu avec la commande suivante :

```bash
./wolf3D
```

### Lancer les Tests

Pour exécuter les tests unitaires du projet :

```bash
make tests_run
```

Cela compilera et exécutera la suite de tests, avec des détails sur chaque cas de test.

---

## Éditeur de Cartes

Le projet comprend un **éditeur de cartes** pour créer et modifier les maps du jeu. Pour le compiler et le lancer :

1. Allez dans le dossier de l’éditeur :
   ```bash
   cd The-wolf3D-map-editor
   ```

2. Compilez l’éditeur :
   ```bash
   cargo build --release
   ```

3. Lancez l’éditeur :
   ```bash
   ./target/release/The-wolf3D-map-editor
   ```

---

## Structure du Projet

Le projet est organisé comme suit :

- **src** : Contient le code source du moteur de jeu et de la logique.
- **include** : Fichiers d’en-tête définissant les APIs et structures de données du projet.
- **lib** : Bibliothèques personnalisées utilisées (ex. vecteurs, tables de hachage).
- **assets** : Ressources du jeu comme les textures, sons et polices.
- **tests** : Tests unitaires.
- **The-wolf3D-map-editor** : Code source de l’éditeur de cartes.

---

## Contrôles

- **W/A/S/D** : Avancer, aller à gauche, reculer, aller à droite.
- **Souris** : Regarder autour et interagir avec l’interface.
- **Échap** : Pause ou retour au menu principal.

---

Projet de fin d'année réalisé par 3 étudiants d'Epitech Toulouse en première année : [@Akinator31](https://github.com/Akinator31), [@suleymanlaarabi](https://github.com/suleymanlaarabi) et [@Nogo4](https://github.com/Nogo4)
