# The Mysterious Fool

**A co-op mystery game where machine learning algorithms are the magic system.**

Every spell in this game is a real ML algorithm. You don't just "cast fireball" — you cast *k-Nearest Neighbors* to classify unknown artifacts, and the answer changes depending on how many neighbors you trust. The puzzles aren't dressed-up ML; the ML *is* the puzzle.

Built in Unreal Engine 5.8 with C++.

---

## The Concept

In a world where an ancient order called the **Pattern Seers** once read the hidden structure of reality, a catastrophic force called **the Noise** has shattered their civilization. You are the **Fool** — untrained, unranked, and the only one who can read the Seers' enchanted scrolls.

Each scroll teaches a spell. Each spell is a real machine learning algorithm:

| Scroll | ML Algorithm | What It Does In-Game |
|---|---|---|
| **Kindred Sense** | k-Nearest Neighbors | Classifies unknown objects by polling their nearest labeled neighbors |
| **Truth Scale** | Naive Bayes | Weighs evidence from multiple clues to determine probability of danger |
| **Gathering Call** | K-Means Clustering | Groups scattered objects by hidden similarity to reveal patterns |
| **Querying Hand** | Decision Tree | Asks a sequence of yes/no questions about an object's properties |
| **Foresight** | Linear Regression | Predicts a future value from observed trends |

The twist: these aren't abstractions. The kNN spell *actually computes Euclidean distances* between game objects, sorts them, and majority-votes a classification. The objects' positions in the room *are* the feature space. The value of *k* changes the answer — and that's the puzzle.

---

## Current State: Vertical Slice (Phase 2)

The game currently has a playable proof-of-concept with the first scroll implemented:

**What's working:**
- A torchlit dungeon chamber built with greybox geometry and atmospheric point lighting
- Five **OrbActors** (C++ class with a `UENUM` label system: Safe / Cursed / Unknown) placed as the kNN feature space
- The **Kindred Sense** spell: press **E** to trigger real k-Nearest Neighbors classification
  - Computes squared Euclidean distance from the Unknown orb to all labeled orbs
  - Sorts by distance, selects the *k* nearest (configurable, default k=3)
  - Majority-votes the classification (Safe vs. Cursed)
  - Swaps the Unknown orb's material at runtime to reflect the result
  - On-screen debug output showing the vote breakdown
- Full third-person character controller (UE5 Enhanced Input)
- The puzzle is designed so **k=1 gives the wrong answer** (nearest neighbor is Safe) but **k=3 gives the correct answer** (Cursed wins the vote) — teaching the player that trusting a single neighbor overfits

---

## Technical Architecture

### Stack
- **Engine:** Unreal Engine 5.8
- **Language:** C++ (with Blueprint integration for rapid iteration)
- **Platform:** macOS (Apple Silicon M4), targeting Windows/Mac desktop
- **Version Control:** Git + Git LFS for binary assets

### Core C++ Classes

```
Source/MysteriousFools/
├── OrbActor.h / .cpp              // Game object with UENUM label (Safe/Cursed/Unknown)
├── KindredSenseComponent.h / .cpp  // kNN algorithm as a UActorComponent
├── MysteriousFoolsCharacter.h / .cpp  // Extended Third Person character
```

**`AOrbActor`** — A data-backed game actor. Each orb carries:
- A `UStaticMeshComponent` (sphere mesh loaded via `ConstructorHelpers`)
- An `EOrbLabel` enum (`UENUM(BlueprintType)`) with values `Safe`, `Cursed`, `Unknown`
- Exposed to Blueprint for per-instance configuration in the editor

**`UKindredSenseComponent`** — The kNN spell, implemented as a reusable actor component:
- Creates its own `UInputAction` and `UInputMappingContext` in code (no content assets required)
- On trigger: iterates all `AOrbActor` instances via `TActorIterator`, identifies the Unknown target
- Sorts labeled orbs by squared Euclidean distance (avoiding unnecessary `sqrt` calls)
- Takes the top *k* neighbors (configurable `UPROPERTY`), counts votes per class
- Applies the winning class's material to the Unknown orb via `SetMaterial(0, ...)`
- Handles edge cases: missing Unknown orb, no labeled orbs, exact ties

### Design Philosophy

The architecture treats ML algorithms as **gameplay systems**, not UI overlays. Each algorithm is a C++ component that reads real spatial data from the game world. The orbs' positions in 3D space *are* the feature vectors. Distance is literal distance. This means:

- The player can **walk around the feature space** and develop spatial intuition
- Repositioning orbs changes the classification — the algorithm responds to the world
- The value of *k* is a tunable property, enabling puzzles where the "right" *k* matters

---

## The Story

### The World

The Pattern Seers were scholars who could read the hidden structure of reality — correlations in weather, predictions of disaster, patterns in chaos. They built a civilization on this gift. Then **the Noise** came: a force of irreducible randomness that shattered every pattern they trusted. The order fell. Their knowledge survives only in enchanted scrolls scattered through their ruined vaults.

### The Fool

You are not a scholar. You have no training, no rank, no understanding of the Seers' methods. But you can read the scrolls — *because* you're untrained. The Seers fell because they were too trained: they memorized the old world and broke when it shifted. They **overfit**. You generalize where they memorized. Your ignorance is your advantage.

The title pays off: **the Fool is the one who doesn't overfit.**

### The Antagonist: The Hollow Seer

The greatest Pattern Seer didn't fall with the others — he fell *before* them. He saw patterns in everything, including pure noise. He found signal that wasn't there, drowned in false correlations, and became the origin of the Noise itself. He is **overfitting, personified.** The final antagonist isn't randomness — it's a mind that couldn't stop finding patterns.

### The Choice

The endgame poses a question the ML field itself hasn't settled: **what if some things are irreducibly random?** The Seers believed everything had structure. The Noise suggests otherwise. The player chooses: seal the Noise for total order, or accept that some things can't be predicted — the **Bayes error limit**, delivered as a philosophical dilemma.

### Key Characters

- **The Archivist** — The last automaton the Seers built, running on incomplete training data. Helpful but subtly wrong sometimes. He's model bias with a personality, and he quietly teaches players not to blind-trust an oracle.
- **The Gilded** — A rival faction of Fools who want to weaponize the Noise, convinced they can read even randomness. They're the people who p-hack, who trust a model that aced the training set and fails everywhere else.

---

## Roadmap

### Completed
- [x] Phase 0: UE5 C++ project setup, Git + LFS, toolchain (Xcode/Metal)
- [x] Phase 1: Dungeon chamber with atmospheric torch lighting
- [x] Phase 2: Kindred Sense (kNN) — first ML spell working end-to-end

### In Progress
- [ ] Phase 2.5: Visual feedback — nearest orbs glow when spell fires, visible "vote beams"
- [ ] Phase 3: Vault door that opens on correct classification, Library hub, Archivist NPC

### Planned
- [ ] Phase 4: Co-op multiplayer (listen server, UE5 replication)
- [ ] Phase 5: Vertical slice polish — Noise post-process effect, sound design, ping system
- [ ] Scrolls 2–5: Truth Scale (Naive Bayes), Gathering Call (K-Means), Querying Hand (Decision Tree), Foresight (Linear Regression)
- [ ] Full story arc with journal fragments, the Hollow Seer, and the Gilded faction
- [ ] Procedural dungeon generation
- [ ] Steam release

---

## Building from Source

### Requirements
- Unreal Engine 5.8
- Xcode (macOS) or Visual Studio 2022 with C++ game dev workload (Windows)
- Git LFS

### Setup
```bash
git clone https://github.com/mohibul-07/The-Mysterious-Fool.git
cd The-Mysterious-Fool
git lfs pull
```
Open `MysteriousFools.uproject` in Unreal Engine 5.8. The project compiles as a C++ project — first build may take a few minutes.

### Playing the Demo
1. Open the `Dungeon_01` level (Content → Maps)
2. Press Play
3. Walk near the orbs and press **E** to cast Kindred Sense
4. Watch the kNN algorithm classify the Unknown orb in real time

---

## Why This Exists

Most "ML education" is slides and notebooks. This game makes the algorithms tangible — you walk inside the feature space, you see the neighbors light up, you feel the consequences of choosing k=1 vs k=3. The goal isn't to teach ML through a game; it's to build a game where ML *is* the gameplay, and understanding emerges from play.

---

## Author

**Md Mohibul Alam**
- GitHub: [mohibul-07](https://github.com/mohibul-07)
- ML Research: CUNY Research Scholars Program — CRC risk prediction, pan-cancer germline predisposition analysis on NIH All of Us

---

## License

This project is currently in active development and not yet licensed for distribution. All rights reserved.
