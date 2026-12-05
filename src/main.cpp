// Pixel Transformers — small smoke-test driver
// Implementation: Laila Star Seals

#include "pixel_transformers.hpp"
#include <iostream>
#include <vector>
#include <random>

int main() {
    using namespace pixel_transformers;

    std::cout << "Pixel Transformers — reference implementation smoke test\n"
              << "Code: Laila Star Seals | Framework: Lewis James Seals Jr & Lawrence James Seals\n\n";

    // --- Reachability margin demo ------------------------------------------------
    JumpParams params;
    params.g        = 9.81;
    params.vx_max   = 6.0;
    params.vy_jump  = 10.0;
    params.hold_max = 0.8;

    Vec2 src{0.0, 0.0};
    Vec2 dst{4.0, 2.0};          // a moderate gap + height gain
    std::vector<Box> obstacles;  // empty for this demo

    auto margin = reachability_margin(src, dst, params, obstacles);
    if (margin) {
        std::cout << "[reachability] margin = " << *margin << "\n";
    } else {
        std::cout << "[reachability] jump infeasible under current params\n";
    }

    // --- Camera envelope demo ----------------------------------------------------
    std::vector<Vec2> reachable = {
        {0.0, 0.0}, {1.5, 0.8}, {3.0, 1.2}, {4.0, 2.0}
    };
    Vec2 cam_center{2.0, 1.0};
    double zoom = 1.0;
    double W = 12.0, H = 8.0;

    bool safe = camera_envelope_safe(reachable, cam_center, zoom, W, H);
    std::cout << "[camera] envelope safe = " << (safe ? "yes" : "no") << "\n";

    // --- Brute Genius toy run ----------------------------------------------------
    ReachabilityOracle oracle;
    oracle.preserves_reachability = [](const std::string&) { return true; };
    oracle.behavioral_novelty     = [](const Operator& op) {
        // toy novelty: prefer longer camera expressions
        return static_cast<double>(op.camera.size());
    };

    std::vector<Operator> seed = {
        {"vx",          "attack_window(t)", "p + 0.3*v"},
        {"0.8*vx",      "0",                "p"},
        {"sign(vx)*max", "if(t<0.2,1,0)",    "p + kappa*v"}
    };

    std::mt19937 rng(42);
    Operator best = brute_genius(seed, oracle, rng, /*generations=*/20);

    std::cout << "[brute_genius] best walk   = " << best.walk   << "\n"
              << "               best attack = " << best.attack << "\n"
              << "               best camera = " << best.camera << "\n";

    std::cout << "\nSmoke test complete.\n";
    return 0;
}
