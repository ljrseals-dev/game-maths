// Pixel Transformers — Camera envelope predicate (2D)
// Implementation: Laila Star Seals
// Corresponds to paper §3.6 and §5.3

#include "pixel_transformers.hpp"

namespace pixel_transformers {

bool camera_envelope_safe(const std::vector<Vec2>& reachable,
                          Vec2 center,
                          double zoom,
                          double W,
                          double H)
{
    if (zoom <= 0.0) return false;
    const double half_w = W / (2.0 * zoom);
    const double half_h = H / (2.0 * zoom);

    for (const auto& p : reachable) {
        if (p.x < center.x - half_w || p.x > center.x + half_w ||
            p.y < center.y - half_h || p.y > center.y + half_h) {
            return false;
        }
    }
    return true;
}

} // namespace pixel_transformers
