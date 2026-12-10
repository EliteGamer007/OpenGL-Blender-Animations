#ifndef SPACE_ANIMATION_FLIGHT_H
#define SPACE_ANIMATION_FLIGHT_H

#include <algorithm>

struct FlightFrame {
    float progress;
    float x;
    float y;
    float angleDegrees;
    float cameraLeft;
    float cameraRight;
    float cameraBottom;
    float cameraTop;
};

inline FlightFrame sampleFlight(int elapsedMilliseconds) {
    constexpr float flightDuration = 16000.0f;
    constexpr float zoomDuration = 3200.0f;
    const float elapsed = static_cast<float>(std::max(0, elapsedMilliseconds));
    const float t = std::min(1.0f, elapsed / flightDuration);
    const float u = 1.0f - t;
    const float zoom = std::max(0.0f, std::min(1.0f, (elapsed - flightDuration) / zoomDuration));

    // Follow the quadratic flight path, then zoom from the full scene toward the landing planet.
    return {
        t,
        u * u * 100.0f + 2.0f * u * t * 400.0f + t * t * 700.0f,
        u * u * 370.0f + 2.0f * u * t * 550.0f + t * t * 400.0f,
        -360.0f * t * u,
        50.0f - 50.0f * t + 600.0f * zoom,
        150.0f + 650.0f * t,
        250.0f - 250.0f * t + 200.0f * zoom,
        450.0f + 150.0f * t - 200.0f * zoom,
    };
}

#endif
