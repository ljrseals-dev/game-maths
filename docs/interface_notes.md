# Expected Substrate Interfaces

This reference implementation is deliberately minimal.  Production use is expected to link against (or re-implement) the following interfaces supplied by the author repositories.

## Offline-World-Builder (`ljrseals-dev/Offline-World-Builder`)

Required capabilities:

- Mutable 2-D / 3-D grid or voxel store with tile / voxel accessors.
- `standing_surfaces()` query that returns the set of cells whose tile is SOLID and whose upward neighbour is not SOLID.
- Incremental update notification when a platform is added or removed so that the local platform-graph edges can be recomputed.

## Brute Genius family (`brute-genius-bench`, `Memphis-Dock`, `redesigned-fiesta`, etc.)

Required capabilities:

- Expression grammar over terminals `{x, y, z, t, vx, vy, g, h, θ, φ}` and operations `{+, -, ×, ÷, sin, cos, exp, log, if-then-else}`.
- Ability to evaluate or compile a walk-force law, an attack-timing function, and a camera-spring / orbit law.
- Archive of previously accepted behavioural signatures for the novelty term in the lexicographic fitness.

## 5-Senses classical AI laboratory (`ljrseals-dev/5-Senses`)

The present package is structured so that the reachability oracle and the camera-envelope predicate can be registered as additional “senses” or evaluation modules inside the 5-Senses laboratory.  No hard dependency is required; the C++ artifact stands alone.

---

When the concrete repositories are available, replace the toy `ReachabilityOracle` lambdas in `main.cpp` with calls into the real grid and search APIs.  The mathematical claims of Sections 3.2–3.6 remain unchanged.
