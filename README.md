# GP-926 — Session de rattrapage C++ / SFML

**Durée : 1 h 30.** Vous recevez un petit jeu de *Memory* en C++ / SFML 3 : seize cartes
face cachée, on en retourne deux, elles restent visibles si elles font une paire, sinon elles
se recachent. Le jeu **ne compile pas** et, une fois compilé, **plante**. Votre travail :
le réparer, puis lui ajouter une fonctionnalité.

Le code tient en deux classes :

| Fichier | Rôle |
|---|---|
| `memory/include/card.h`, `memory/src/card.cc` | `Card` — une carte : valeur, position, état, dessin |
| `memory/include/board.h`, `memory/src/board.cc` | `Board` — la grille 4 × 4 et les règles du jeu |
| `memory/src/main.cc` | la fenêtre, la boucle de jeu, les clics |

## Ce qui est demandé

| # | Tâche | Points |
|---|---|---|
| 1 | Corriger les **3 erreurs de compilation** | 3 × 2 |
| 2 | Corriger l'**erreur d'exécution** qui fait planter le jeu au lancement | 5 |
| 3 | Ajouter la **fonctionnalité** décrite plus bas | 7 |
| 4 | Un **commit par tâche**, poussé sur votre fork, messages clairs | 2 |
|   | **Total** | **20** |

Pour chaque correction, ajoutez au-dessus de la ligne corrigée un commentaire d'une ligne qui
dit **ce qui n'allait pas** — pas seulement ce que vous avez changé. Une correction sans
explication vaut la moitié des points.

> Le compilateur affiche bien plus de trois erreurs : une seule faute en provoque souvent une
> cascade. Corrigez toujours **la première**, puis recompilez.

### La fonctionnalité à ajouter : compteur de coups, fin de partie, relance

1. Un **coup** = deux cartes retournées, qu'elles forment une paire ou non.
2. Le texte en haut de la fenêtre (`Find the pairs`) est remplacé par le nombre de coups :
   `Moves: 0`, `Moves: 1`, …, mis à jour à chaque coup.
3. Quand les **huit paires** sont trouvées, ce texte devient `You won in N moves!`.
4. Le joueur **acquitte la victoire et relance** une partie, au choix :
   - en appuyant sur la touche **`R`** ;
   - ou en cliquant sur un **bouton `Play again`** que vous dessinez (un rectangle et un
     texte SFML), affiché seulement en fin de partie.

   Relancer, c'est une partie neuve : cartes **remélangées** et cachées, compteur à **0**.
   Avant la fin de la partie, la touche ou le bouton ne fait rien.

Le décompte et la détection de la victoire sont des **règles du jeu** : ils appartiennent à
`Board`. `main.cc` les affiche et gère la touche ou le bouton.

## Minutage conseillé

| Début | Fin | Étape |
|---|---|---|
| 0:00 | 0:10 | Fork, clone, ouverture dans CLion, première compilation (qui échoue) |
| 0:10 | 0:30 | Les 3 erreurs de compilation — un commit, un push |
| 0:30 | 0:50 | L'erreur d'exécution — un commit, un push |
| 0:50 | 1:25 | La fonctionnalité — un commit, un push |
| 1:25 | 1:30 | Relecture, dernier push |

**Poussez après chaque étape.** Seul ce qui est sur votre fork à 1:30 est corrigé ; un push
arrivé après l'heure est ignoré.

## Procédure : fork, clone, rendu

### 1. Forker le dépôt

1. Connectez-vous à GitHub avec votre compte.
2. Ouvrez <https://github.com/SAE-Geneve/926_SFML_Rattrapage_Memory>.
3. Cliquez **Fork** (en haut à droite). *Owner* : votre compte. Gardez le nom du dépôt.
   Cliquez **Create fork**.

Vous avez maintenant `https://github.com/<votre-compte>/926_SFML_Rattrapage_Memory` : c'est
**votre rendu**. Ne travaillez jamais sur le dépôt `SAE-Geneve`.

### 2. Cloner votre fork

```bash
git clone https://github.com/<votre-compte>/926_SFML_Rattrapage_Memory.git
```

### 3. Ouvrir et compiler

1. CLion → **Open** → le dossier cloné.
2. SFML 3 vient de **vcpkg** : dans le panneau **Vcpkg** de CLion, activez l'intégration pour
   le profil **Debug**. La première configuration installe SFML et prend quelques minutes.
3. Choisissez la cible **`memory`**, en **Debug**, et compilez.

Compilez en **Debug** : c'est en Debug que l'erreur d'exécution se signale clairement.

Le jeu se lance depuis le dossier de son exécutable (CLion le fait), où CMake copie
`data/` avec la police. **Cliquez dans la fenêtre** pour lui donner le focus.

### 4. Committer et pousser à chaque étape

```bash
git add -A
git commit -m "Corrige les trois erreurs de compilation"
git push
```

Puis `"Corrige le plantage au lancement"` et
`"Ajoute le compteur de coups, la fin de partie et la relance"`.

### 5. Rendre

À la fin, **envoyez l'URL de votre fork** à l'enseignant. Vérifiez sur la page GitHub de votre
fork que vos trois commits y sont bien.

## Règles

- Travail **individuel**, aucune communication.
- Documentation autorisée : [cppreference](https://en.cppreference.com),
  [documentation SFML 3](https://www.sfml-dev.org/documentation/3.0.0/).
- Assistants IA **interdits**.
- Ne modifiez pas l'architecture : deux classes, mêmes fichiers. Ajouter des membres ou des
  méthodes est permis — c'est même nécessaire pour la tâche 3.

---

Police : Source Sans Pro (Adobe), SIL Open Font License — voir `memory/data/OFL-LICENSE.txt`.
