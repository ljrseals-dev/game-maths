// Pixel Transformers — Reachability-Preserving Level Operators
// Implementation: Laila Star Seals
// Framework: Lewis James Seals Jr & Lawrence James Seals
// C++17 reference artifact (paper-with-code)

#pragma once

#include <vector>
#include <cmath>
#include <optional>
#include <string>
#include <functional>
#include <random>
#include <algorithm>
#include <limits>

namespace pixel_transformers {

// ---------------------------------------------------------------------------
// Basic geometry & controller parameters
// ---------------------------------------------------------------------------

struct Vec2 {
    double x = 0.0;
    double y = 0.0;
};

struct Box {
    Vec2 min;
    Vec2 max;
};

struct JumpParams {
    double g        = 9.81;   // gravity
    double vx_max   = 5.0;    // max horizontal speed
    double vy_jump  = 8.0;    // max launch vertical speed
    double hold_max = 1.0;    // max jump-hold duration (variable-height)
};

// ---------------------------------------------------------------------------
// 3.2 / 5.1  Reachability under constant gravity + variable-height
// ---------------------------------------------------------------------------

/** Conservative sampled segment-vs-AABB test. Replace with swept AABB in production. */
bool segment_hits_box(Vec2 a, Vec2 b, const Box& box);

/**
 * Compute the largest clearance (reachability margin) achievable for a jump
 * from src to dst under the given controller parameters, while clearing the
 * supplied static obstacles.
 *
 * Returns nullopt if no admissible (vx, hold) pair lands on the target surface
 * within a small tolerance; otherwise returns the best clearance observed.
 */
std::optional<double> reachability_margin(
    Vec2 src,
    Vec2 dst,
    const JumpParams& P,
    const std::vector<Box>& obstacles);

// ---------------------------------------------------------------------------
// 3.5 / 5.2  Brute Genius symbolic-search skeleton
// ---------------------------------------------------------------------------

struct Operator {
    std::string walk;    // walk / run force law expression
    std::string attack;  // attack-timing / reach expression
    std::string camera;  // camera-spring / orbit law
};

/** Minimal oracle interface expected from a Brute Genius / Offline-World-Builder substrate. */
struct ReachabilityOracle {
    std::function<bool(const std::string&)> preserves_reachability;
    std::function<double(const Operator&)>  behavioral_novelty;
};

double fitness(const Operator& op, const ReachabilityOracle& oracle);

Operator crossover(const Operator& a, const Operator& b, std::mt19937& rng);
Operator mutate(const Operator& a, std::mt19937& rng);

/**
 * Simple generational loop.  Real deployments should replace the toy
 * crossover/mutate with a proper typed genetic-programming engine that
 * respects the expression grammar of Section 3.5.
 */
Operator brute_genius(const std::vector<Operator>& seed,
                      const ReachabilityOracle& oracle,
                      std::mt19937& rng,
                      int generations = 50);

// ---------------------------------------------------------------------------
// 3.6 / 5.3  Camera envelope (2D side-scrolling)
// ---------------------------------------------------------------------------

/**
 * Returns true iff every point in `reachable` lies inside the axis-aligned
 * view rectangle defined by camera center and zoom.
 */
bool camera_envelope_safe(const std::vector<Vec2>& reachable,
                          Vec2 center,
                          double zoom,
                          double W,
                          double H);

} // namespace pixel_transformers
