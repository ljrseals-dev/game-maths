// Pixel Transformers — Reachability checker
// Implementation: Laila Star Seals
// Corresponds to paper §3.2 and §5.1

#include "pixel_transformers.hpp"
#include <algorithm>

namespace pixel_transformers {

bool segment_hits_box(Vec2 a, Vec2 b, const Box& box) {
    // Conservative sampled collision check; replace with swept AABB in production.
    const int N = 32;
    for (int i = 0; i <= N; ++i) {
        double t = double(i) / N;
        Vec2 p{ a.x + t * (b.x - a.x), a.y + t * (b.y - a.y) };
        if (p.x >= box.min.x && p.x <= box.max.x &&
            p.y >= box.min.y && p.y <= box.max.y) {
            return true;
        }
    }
    return false;
}

std::optional<double> reachability_margin(
    Vec2 src,
    Vec2 dst,
    const JumpParams& P,
    const std::vector<Box>& obstacles)
{
    double best = -1e9;
    const double vx_candidates[] = {
        -P.vx_max, -0.5 * P.vx_max, 0.0, 0.5 * P.vx_max, P.vx_max
    };

    for (double vx : vx_candidates) {
        if (std::abs(vx) < 1e-9 && std::abs(dst.x - src.x) > 1e-9) continue;

        double t_land = (std::abs(vx) < 1e-9) ? 0.0 : (dst.x - src.x) / vx;
        if (t_land <= 0.0) continue;

        for (double h = 0.0; h <= P.hold_max + 1e-12; h += P.hold_max / 8.0) {
            // Linear-impulse variable-height model (paper §3.2)
            double vy = P.vy_jump * std::sqrt(std::max(0.0, h / P.hold_max));

            double y_at_land = src.y + vy * t_land - 0.5 * P.g * t_land * t_land;
            if (std::abs(y_at_land - dst.y) > 0.25) continue; // landing tolerance

            double clearance = 1e9;
            const int S = 64;
            for (int s = 0; s <= S; ++s) {
                double tt = t_land * double(s) / S;
                Vec2 p{
                    src.x + vx * tt,
                    src.y + vy * tt - 0.5 * P.g * tt * tt
                };
                for (const auto& o : obstacles) {
                    double dx = std::max({o.min.x - p.x, 0.0, p.x - o.max.x});
                    double dy = std::max({o.min.y - p.y, 0.0, p.y - o.max.y});
                    clearance = std::min(clearance, std::sqrt(dx * dx + dy * dy));
                }
            }
            best = std::max(best, clearance);
        }
    }

    if (best > -1e8) {
        return best;
    }
    return std::nullopt;
}

} // namespace pixel_transformers
