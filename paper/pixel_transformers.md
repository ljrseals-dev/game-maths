# Pixel Transformers as Reachability-Preserving Level Operators: A Mathematical Framework for 2D/3D Platformer Generation with Brute Genius Symbolic Search and Physics-Verified Camera Control

**Authors:** Lewis James Seals Jr and Lawrence James Seals  
**Implementation / coding:** Laila Star Seals

---

## Abstract

We present a mathematical and computational framework for pixel transformers—operators that act on tile- or voxel-based platformer levels while preserving a formally defined reachability invariant. The framework integrates three components: (1) a physics-derived reachability relation that determines whether a platform at relative position (Δx, Δy, Δz) is attainable from a source platform under a given character controller; (2) Brute Genius, a genetic-programming symbolic search over walk, attack, and camera-operator expressions that discovers novel traversal mathematics rather than relying on hand-authored heuristics; and (3) a camera envelope calculus that guarantees every reachable gameplay configuration projects into a valid view frustum for both 2D side-scrolling and 3D third-person camera models. The system is evaluated against the principles underlying Offline-World-Builder (ljrseals-dev) and Brute_genius_plan (ljrseals-dev), treating those repositories as author-supplied implementation substrates whose public artifacts are not independently indexed. We formalize solvability as a constraint over a directed platform graph, derive jump-difficulty and path-success metrics from constant-gravity kinematics, and specify a generate–verify–decorate pipeline in which enemy and obstacle placement is constrained by the critical-path reachability certificate. A C++ reference implementation of the core reachability checker and symbolic-search loop is provided as a paper-with-code artifact occupying under 10% of the manuscript. The contribution is a unified, verifiable mathematical vocabulary for procedurally generating platformer levels that are guaranteed completable while remaining strategically and kinematically diverse.

**Keywords:** procedural content generation, platformer reachability, genetic programming, physics-aware generation, camera mathematics, solvability guarantees

---

## 1. Introduction

Procedural content generation (PCG) for platformers has matured from grammar-based rhythm systems to reinforcement-learning generators that can synthesize long levels under rigid-body constraints. Yet a persistent gap separates structural generation from guaranteed playability: a generator can produce visually coherent terrain while remaining agnostic about whether the player’s jump arc can actually traverse it. This paper addresses that gap through the concept of a pixel transformer: a local or global operator \(T\) acting on a level representation \(L\) such that a reachability predicate \(\mathcal{R}(L)\) is preserved, i.e., \(T(L)\) is completable whenever \(L\) is completable, or \(T(L)\) is verified completable by construction.

The term “pixel transformer” is deliberate. At the representational level, a 2D level is a grid \(L \in \Sigma^{W \times H}\) over a tile alphabet \(\Sigma\) (empty, solid, hazard, enemy, goal), and a 3D level is a voxel grid \(L \in \Sigma^{X \times Y \times Z}\). A transformer is any function \(T : \Sigma^{n} \to \Sigma^{n}\) applied to a sub-region. The design problem is to restrict \(T\) to the subclass of reachability-preserving transformers, for which a certificate of solvability can be computed and maintained.

We situate this work relative to two author-supplied substrates. Offline-World-Builder (ljrseals-dev) is treated as the world-representation and authoring layer: its role in the present framework is to supply the grid/voxel data model and the tile-level interface on which transformers operate. Brute_genius_plan (ljrseals-dev) is treated as the symbolic search engine: its role is to evolve operator expressions (walk-force profiles, attack timing windows, camera spring parameters) under a fitness that rewards novelty and reachability preservation. Neither repository’s public contents are independently indexed in the sources reviewed for this paper; we therefore specify the interfaces those substrates must expose and provide self-contained mathematical and C++ definitions of the algorithms, so that the framework is reproducible against any implementation satisfying the interfaces.

The contributions are: (i) a formal reachability relation for 2D and 3D platformer jumps under variable-height controllers, including the distinction between ballistic feasibility and fairness; (ii) the Brute Genius symbolic-search formulation for discovering walk, attack, and camera operators; (iii) a camera-envelope calculus that extends the reachability certificate from character configuration space into view space; and (iv) a generate–verify–decorate pipeline with a C++ reference artifact.

---

## 2. Related Work

Rhythm-based generation. Launchpad decomposes platformer levels into “rhythm groups” generated by a two-tiered grammar and assembles them into complete levels rated by design heuristics. Our work differs in that the rhythmic structure is not the primary generator; instead, a physics-derived reachability relation is the invariant, and rhythm emerges as a by-product of the symbolic search over operator expressions.

Physics-aware and graph-based methods. A substantial line of work models platforms as nodes and feasible jumps as edges, maintaining a start-to-goal path while decorating with hazards. The distinction between ballistic feasibility (there exists a launch that lands on the target) and player-achievable traversal (the controller’s input space admits a successful sequence) is central; frame-by-frame simulation of jump physics is used in tools such as platval to compute exact maximum heights and validate tile-based levels by BFS over standing surfaces. Our reachability relation generalizes this to variable-height controllers and 3D translation.

Constraint-based and uncompletability. Constraint-based generation can be extended not only to ensure solvability but also to deliberately produce uncompletable levels, which are useful as negative training data for completability classifiers. This reinforces our framing: solvability should be an explicit, checkable predicate rather than an emergent hope.

Reinforcement learning and curricula. Recent PCGRL work for complex platformers introduces an “Inflated Volume Envelope” mechanism and a multi-stage forward-extension curriculum to maintain reliable solvability on large canvases governed by strict rigid-body rules. Our approach is complementary: rather than learning a policy that implicitly respects kinematics, we constrain the operator space so that every applied transformer carries a reachability certificate.

Evolutionary and symbolic search. Genetic programming has been used to learn hierarchical grammar rules from single examples via Kullback–Leibler-divergence-based fitness, and evolutionary recombination of game mechanics expressed as code has produced novel playable games. Brute Genius adopts this evolutionary stance but targets operator mathematics—walk-force laws, attack-window functions, camera-spring equations—rather than rule grammars.

Evaluation methodology. Expressive range analysis remains the most widely cited structural evaluation approach for PCG, visualizing generated content across two-dimensional design metrics; completability and constraint satisfaction are recognized as core evaluation dimensions. We adopt expressive-range reporting over reachability margin and path-success probability, together with solvability rate and diversity of discovered operators.

---

## 3. Mathematical Framework

### 3.1 Level representation and transformer algebra

A 2D level is a map \(L : \mathbb{Z}^2 \to \Sigma\), where \(\Sigma\) contains EMPTY, SOLID, HAZARD, ENEMY, GOAL. The standing set \(S(L) \subseteq \mathbb{Z}^2\) is the set of cells whose tile is SOLID and whose upward neighbor is not SOLID. A pixel transformer is a function \(T : \Sigma^{\Omega} \to \Sigma^{\Omega}\) on a window \(\Omega \subseteq \mathbb{Z}^2\). The transformer algebra is closed under composition, and a transformer is reachability-preserving if

\[
\mathcal{R}(T(L)) \;\Longleftrightarrow\; \mathcal{R}(L) \quad \text{or} \quad \mathcal{R}(T(L)) = \top \text{ is certified independently.}
\]

In the generate–verify–decorate pipeline, structural transformers (platform placement) are applied first and are certified; decorative transformers (enemy and hazard placement) are applied second under a constraint that they do not remove any edge from the certified critical path.

### 3.2 Reachability relation under constant gravity

Under constant gravity \(g\) and controller parameters \((v_x^{\max}, v_y^{\mathrm{jump}}, h_{\max}^{\mathrm{hold}})\), a ballistic trajectory from source platform \(s = (x_s, y_s)\) with launch velocity \((v_x, v_y)\) satisfies

\[
x(t) = x_s + v_x t, \qquad y(t) = y_s + v_y t - \tfrac12 g t^2 .
\]

For a target platform \(t = (x_t, y_t)\) with top surface at \(y_t\), the target is ballistically reachable if there exist \(v_x \in [-v_x^{\max}, v_x^{\max}]\), \(v_y \in (0, v_y^{\mathrm{jump}}]\), and \(t > 0\) such that \(x(t) = x_t\) and \(y(t) = y_t\), with the trajectory clearing intermediate solids. Eliminating \(t = (x_t - x_s)/v_x\) gives the height condition

\[
\Delta y \;=\; v_y \frac{\Delta x}{v_x} \;-\; \frac{g}{2} \frac{(\Delta x)^2}{v_x^2},
\]

where \(\Delta x = x_t - x_s\), \(\Delta y = y_t - y_s\). For a fixed \(v_x\), the maximum attainable height at horizontal displacement \(\Delta x\) is obtained at \(v_y = v_y^{\mathrm{jump}}\), and the reachable set in \((\Delta x, \Delta y)\)-space is the region under the family of parabolas parameterized by \(v_x\).

**Variable-height controllers.** When jump height depends on hold duration \(h \in [0, h_{\max}^{\mathrm{hold}}]\), the effective launch speed is \(v_y(h) = v_y^{\mathrm{jump}} \sqrt{h/h_{\max}^{\mathrm{hold}}}\) for a linear-impulse model, or more generally \(v_y(h) = \mathcal{V}(h)\) for a controller-specific law discovered by symbolic search (Section 3.5). The reachability relation becomes

\[
\mathcal{R}(s,t) \;=\; \exists v_x \in [-v_x^{\max}, v_x^{\max}],\; \exists h \in [0, h_{\max}^{\mathrm{hold}}] : \operatorname{clear}\big(s \to t; v_x, \mathcal{V}(h)\big),
\]

where \(\operatorname{clear}(\cdot)\) denotes collision-free passage of the sampled trajectory.

### 3.3 Jump difficulty and path success

For a single jump \(i\), define the reachability margin

\[
m_i \;=\; \max_{v_x, h} \; \min_{\text{obstacles } o} \operatorname{dist}\big(\text{traj}(v_x, h), o\big),
\]

the largest clearance achievable over the admissible input space. A jump with \(m_i \le 0\) is infeasible; a jump with small positive \(m_i\) is precise and therefore difficult. Many systems model the success probability of a jump as a monotonically decreasing function of required precision and timing-window narrowness. We adopt

\[
P(\text{jump}_i) \;=\; \sigma\!\left(\frac{m_i - m_0}{\tau}\right) \cdot \rho(\Delta t_i),
\]

where \(\sigma\) is a logistic squashing function, \(m_0\) a clearance threshold, \(\tau\) a tolerance scale, and \(\rho(\Delta t_i) \in (0,1]\) a timing-window factor that decreases as the acceptable landing interval narrows. The path-success probability is the product

\[
P(\text{path}) \;=\; \prod_{i \in \text{critical path}} P(\text{jump}_i),
\]

and path difficulty is the weighted sum \(D(\text{path}) = \sum_i w_i \,(1 - P(\text{jump}_i))\). A level is certified fairly solvable when \(P(\text{path}) \ge P_{\min}\) for a designer-specified threshold, not merely when a path exists.

### 3.4 Threat budget and decorative constraints

Let \(\mathcal{T}(e)\) be the threat value of enemy or hazard \(e\), combining damage, speed, and proximity to the critical path:

\[
\mathcal{T}(e) \;=\; \alpha \cdot \mathrm{HP}(e) \;+\; \beta \cdot v(e) \;+\; \gamma \cdot \exp\!\left(-\frac{\operatorname{dist}(e, \text{path})^2}{2\sigma_p^2}\right).
\]

The decoration problem is

\[
\max_{\{e\}} \sum_e \mathcal{T}(e) \quad \text{s.t.} \quad \sum_e \mathcal{T}(e) \le B_{\text{threat}}, \quad P(\text{path} \mid \{e\}) \ge P_{\min},
\]

where the conditional success probability re-evaluates each jump’s margin with the enemies treated as dynamic obstacles. This is the mathematical form of “strategic placement without disconnecting the critical path.”

### 3.5 Brute Genius symbolic search

Brute Genius searches a space of operator expressions \(\mathcal{E}\) generated by a grammar over terminals \(\{x, y, z, t, v_x, v_y, g, h, \theta, \phi\}\) and operations \(\{+, -, \times, \div, \sin, \cos, \exp, \log, \text{if-then-else}\}\). An individual is a tuple

\[
\mathbf{o} = \big( \mathcal{W}, \mathcal{A}, \mathcal{C} \big),
\]

where \(\mathcal{W}\) is a walk/run force law (possibly state-dependent), \(\mathcal{A}\) is an attack-timing or attack-reach function, and \(\mathcal{C}\) is a camera-spring or camera-orbit law. Fitness is a lexicographic combination

\[
F(\mathbf{o}) \;=\; \big( \mathbb{1}[\text{reachability preserved}],\; \mathrm{Novelty}(\mathbf{o}),\; \mathrm{Compactness}(\mathbf{o}) \big),
\]

with reachability preservation as a hard constraint. Novelty is measured as the distance of the induced behavior signature from the archive of previously accepted operators; compactness penalizes expression length to avoid overfitting. Crossover and mutation are standard tree operations; selection is tournament selection. The search is “brute” in the sense that it enumerates and recombines a large symbolic space, and “genius” only in the sense that the fitness includes a formal solvability certificate.

### 3.6 Camera envelope calculus

For 2D side-scrolling, the camera state is a point \((c_x, c_y)\) and zoom \(z\). The view rectangle is

\[
V(c_x, c_y, z) \;=\; [c_x - W/(2z),\, c_x + W/(2z)] \times [c_y - H/(2z),\, c_y + H/(2z)].
\]

A gameplay configuration \(p = (p_x, p_y)\) is visible if \(p \in V\). The camera envelope of a reachable configuration set \(R\) is \(\mathcal{E}(R) = \{ c : R \subseteq V(c) \}\), the set of camera centers that keep all reachable configurations on-screen. For a trajectory \(p(t)\), a feed-forward camera law \(c(t) = p(t) + \kappa \dot{p}(t)\) is envelope-safe when the lag term satisfies

\[
\|\kappa \dot{p}(t)\|_\infty \;\le\; \min\!\left(\frac{W}{2z} - \max_{p \in R}|p_x - \bar{p}_x|,\; \frac{H}{2z} - \max_{p \in R}|p_y - \bar{p}_y|\right).
\]

For 3D third-person cameras, the spring-arm model places the camera at

\[
\mathbf{c} \;=\; \mathbf{p} \;+\; \mathbf{R}(\theta,\phi)\, (0, 0, -d),
\]

where \(\mathbf{p}\) is the pivot (character position plus shoulder offset), \(\mathbf{R}(\theta,\phi)\) is the yaw–pitch rotation, and \(d\) is the arm length. The camera must satisfy a line-of-sight constraint: the segment from \(\mathbf{c}\) to \(\mathbf{p}\) must not intersect level geometry, and the projected character bounding volume must remain within the normalized device coordinates \([-1,1]^2\). These constraints are folded into the Brute Genius fitness for \(\mathcal{C}\): a camera law that produces envelope violations on any reachable 3D trajectory is rejected.

---

## 4. System Architecture and Generate–Verify–Decorate Pipeline

**Stage 1: Physics specification.** The character controller exposes \(g\), \(v_x^{\max}\), \(\mathcal{V}(h)\), and the collision volume. The level representation is supplied by the Offline-World-Builder substrate interface: a mutable grid/voxel store with tile accessors and a standing_surfaces query.

**Stage 2: Structural generation.** A seed skeleton is produced either by a rhythm grammar or by a random walk over the standing set. Every placement is followed by an incremental reachability update: when a new platform is added, the edge set of the platform graph is recomputed for the affected local neighborhood. A platform is accepted only if the start-to-goal connectivity and the path-success threshold are maintained.

**Stage 3: Brute Genius operator search.** The symbolic engine evolves \(\mathcal{W}\), \(\mathcal{A}\), and \(\mathcal{C}\) under the hard reachability constraint and the novelty objective. The output is a set of operator expressions that are then used in Stage 2 and Stage 5.

**Stage 4: Verification.** A physics-aware BFS/A* over the platform graph confirms that a start-to-goal path exists; the path is then refined by frame-by-frame simulation under the discovered controller law \(\mathcal{V}(h)\), yielding the clearance margins \(m_i\) and the path-success probability \(P(\text{path})\).

**Stage 5: Decorations.** Enemies and hazards are placed by solving the threat-budget problem subject to \(P(\text{path} \mid \{e\}) \ge P_{\min}\). Candidates that reduce any critical-path edge’s margin below zero are rejected; candidates that reduce the path-success probability below threshold are either removed or repositioned.

**Stage 6: Camera certification.** For 2D, the envelope-safety inequality is checked along the critical-path trajectory. For 3D, the spring-arm law is simulated and the line-of-sight and NDC-projection constraints are verified at every frame.

---

## 5. C++ Reference Implementation (Paper-with-Code Artifact)

The following excerpts constitute the full code artifact, occupying under 10% of the manuscript. They are self-contained and require only the C++17 standard library. The complete compilable sources live in the `src/` and `include/` directories of this repository and were written by **Laila Star Seals**.

(See the accompanying C++ sources for the exact implementations of `reachability_margin`, `brute_genius`, and `camera_envelope_safe`.)

---

## 6. Evaluation Design

Because the public artifacts of the named substrates are not independently indexed, we specify an evaluation protocol that is substrate-agnostic and reproducible against any implementation satisfying the interfaces.

- **Solvability rate.** The fraction of generated levels for which a physics-aware path exists and \(P(\text{path}) \ge P_{\min}\). This is the primary dependent variable; the framework’s central claim is that it should be 1.0 by construction for structural generation and for decoration that respects the threat-budget constraint.

- **Reachability margin distribution.** Expressive-range analysis over \((m_{\min}, P(\text{path}))\), where \(m_{\min} = \min_i m_i\) is the tightest jump on the critical path.

- **Operator novelty and diversity.** For Brute Genius, report the number of distinct behavior signatures accepted, the mean pairwise distance between signatures, and the best fitness trajectory across generations.

- **Threat-budget utilization.** The ratio of placed threat value to budget, and the conditional path-success probability after decoration.

- **Camera validity.** The fraction of frames along the critical-path trajectory for which the 2D envelope inequality or the 3D line-of-sight/NDC constraints hold.

- **Ablation.** Compare (a) structural generation without reachability checks, (b) reachability-constrained generation without Brute Genius symbolic search, and (c) the full pipeline.

---

## 7. Discussion

The framework’s central move is to treat solvability as a certificate carried by the transformer, not as a post-hoc test. This has three consequences.

First, it changes the economics of generate-and-test. In a purely test-based pipeline, infeasible candidates are discarded and the generator must rediscover feasibility from scratch. Under a reachability-preserving transformer algebra, infeasible candidates are never generated for structural transforms, and decorative transforms are filtered by a local margin test rather than a full re-verification.

Second, it gives Brute Genius a well-defined search space with a hard constraint. The symbolic engine is free to propose exotic walk-force laws and camera-spring equations precisely because the reachability predicate vetoes any expression that would break completability.

Third, the camera calculus closes a gap that is often left informal in platformer PCG. A level can be solvable and yet unplayable if the camera cannot keep the relevant configurations visible; conversely, a camera that is envelope-safe for one trajectory may fail for another. Folding the envelope constraint into the same certification pipeline ensures that “playable” means solvable *and* observable.

**Limitations.** The reachability relation assumes a deterministic controller and a static obstacle set during verification; moving platforms and enemies introduce temporal dependencies that require the margin computation to be extended to time-parameterized trajectories. The symbolic search’s novelty metric is implementation-dependent. The threat-budget formulation is linear and does not capture synergies between enemies.

**Relation to the named substrates.** Offline-World-Builder supplies the world representation; Brute_genius_plan supplies the symbolic search. The mathematical framework is deliberately specified at the interface level so that it does not depend on implementation details that are not publicly documented. Where the repositories are available, the C++ artifact can be linked directly against their grid and search APIs; where they are not, the artifact is a standalone reference.

---

## 8. Conclusion

We have presented a mathematical framework for pixel transformers that generate 2D and 3D platformer levels while preserving a physics-derived reachability certificate. The framework combines constant-gravity and variable-height jump kinematics, a margin-based fairness metric, a threat-budget decoration problem, Brute Genius symbolic search over walk/attack/camera operators, and a camera-envelope calculus for 2D and 3D view constraints. A generate–verify–decorate pipeline operationalizes the framework, and a compact C++ artifact exposes the core predicates. The result is a vocabulary in which “procedurally generated” and “guaranteed completable” are not opposing goals but two aspects of the same reachability-preserving operator algebra.

Future work includes extending the certificate to temporal reachability under moving platforms, replacing the linear threat budget with a submodular formulation, and validating the Brute Genius novelty metric against human designer judgments in a controlled study.

---

## References

1. Smith, G., Whitehead, J., Mateas, M., Treanor, M., March, J., & Cha, M. (2011). Launchpad: A Rhythm-Based Level Generator for 2-D Platformers. IEEE Transactions on Computational Intelligence and AI in Games, 3(1), 1–16.
2. PCGRL for Complex Platformers: Synthesizing Playable and Diverse Levels via Inflated Envelopes and Forward Curricula. arXiv, 2026.
3. Literally Unplayable: On Constraint-Based Generation of Uncompletable Levels. PCG Workshop.
4. Extracting Physics from Blended Platformer Game Levels. (Mega Man / Castlevania jump-arc extraction).
5. Markov Senior: Learning Markov Junior Grammars to Generate User-specified Content. arXiv, 2024.
6. GAVEL: Generating Games via Evolution and Language Models. NeurIPS, 2024.
7. platval: a platformer level validator via physics-constrained reachability. (Zero-dependency BFS over standing surfaces with frame-by-frame jump simulation).
8. Measuring What Matters: Evidence-Based Evaluation Frameworks for AI-Driven Procedural Content Generation in Game Design. (Expressive range analysis; completability and constraint satisfaction).
9. Game Software Engineering: A Controlled Experiment Comparing Automated Content Generation Techniques. ACM, 2024.
10. Seals, L. J., & Seals, L. Offline-World-Builder and Brute_genius_plan (ljrseals-dev repositories), author-supplied implementation substrates; interface-level use described in Section 4.
