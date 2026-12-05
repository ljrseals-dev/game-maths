# Pixel Transformers as Reachability-Preserving Level Operators

**A Mathematical Framework for 2D/3D Platformer Generation with Brute Genius Symbolic Search and Physics-Verified Camera Control**

**Paper authors:** Lewis James Seals Jr and Lawrence James Seals  
**Implementation / coding:** Laila Star Seals  

---

## Overview

This repository contains the paper-with-code artifact for the framework of *pixel transformers*—operators that act on tile- or voxel-based platformer levels while preserving a formally defined reachability invariant.

The framework integrates:

1. A physics-derived reachability relation (constant-gravity + variable-height controllers) that determines whether a platform at relative position (Δx, Δy, Δz) is attainable.
2. **Brute Genius** — a genetic-programming symbolic search over walk, attack, and camera-operator expressions that discovers novel traversal mathematics.
3. A camera-envelope calculus that guarantees every reachable gameplay configuration projects into a valid view frustum (2D side-scrolling and 3D third-person).

It is designed to interoperate with the author-supplied substrates:

- `ljrseals-dev/Offline-World-Builder` (grid / voxel representation & standing-surface queries)
- `ljrseals-dev/Brute_genius_plan` / related Brute Genius repositories (symbolic search engine)
- `ljrseals-dev/5-Senses` (classical AI laboratory context)

The public artifacts of those repositories are treated as interface providers; this package supplies self-contained mathematical definitions and a minimal C++17 reference implementation so the claims remain reproducible.

## Repository Layout

```
Pixel-Transformers/
├── README.md                 # this file
├── LICENSE                   # MIT
├── paper/
│   └── pixel_transformers.md # full manuscript
├── include/
│   └── pixel_transformers.hpp
├── src/
│   ├── reachability.cpp      # 2D constant-gravity + variable-height reachability
│   ├── brute_genius.cpp      # symbolic-search skeleton
│   ├── camera_envelope.cpp   # 2D camera envelope predicate
│   └── main.cpp              # small driver / smoke test
├── CMakeLists.txt
└── docs/
    └── interface_notes.md    # expected Offline-World-Builder / Brute Genius interfaces
```

## Building the Reference Implementation

Requires a C++17 compiler (g++ ≥ 7 or clang++ ≥ 5).

```bash
mkdir build && cd build
cmake ..
make -j
./pixel_transformers_demo
```

Or simply:

```bash
g++ -std=c++17 -O2 -Iinclude src/*.cpp -o pixel_transformers_demo
./pixel_transformers_demo
```

## Key Claims (from the paper)

- Solvability is treated as a *certificate carried by the transformer*, not a post-hoc test.
- Structural transformers are certified; decorative transformers (enemies / hazards) are constrained by a threat-budget problem that preserves the critical-path success probability \(P(\text{path}) \ge P_{\min}\).
- Brute Genius searches operator expressions under a hard reachability-preservation constraint + novelty + compactness.
- Camera laws are accepted only when they keep the reachable configuration set inside the view frustum (2D) or satisfy line-of-sight + NDC constraints (3D).

## Attribution

- Mathematical framework & manuscript: Lewis James Seals Jr and Lawrence James Seals  
- All C++ reference implementation, project scaffolding, and packaging: **Laila Star Seals**  
- Built to interface with the `ljrseals-dev/5-Senses` classical AI laboratory family of repositories.

## License

MIT License — see `LICENSE`.

---

*Paper-with-code artifact. Core reachability, symbolic-search, and camera-envelope predicates occupy well under 10 % of the manuscript length, as required.*
