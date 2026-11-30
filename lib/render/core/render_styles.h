#pragma once

#include "render/core/color.h"

#include <array>
#include <cstdint>

enum class FillMode {
  None,
  Solid,
  LinearGradient,
};

enum class GradientDirection {
  Horizontal,
  Vertical,
};

enum class CornerShape {
  Convex,
  Concave,
};

struct CornerShapes {
  CornerShape tl = CornerShape::Convex;
  CornerShape tr = CornerShape::Convex;
  CornerShape br = CornerShape::Convex;
  CornerShape bl = CornerShape::Convex;
};

constexpr bool operator==(const CornerShapes& lhs, const CornerShapes& rhs) noexcept {
  return lhs.tl == rhs.tl && lhs.tr == rhs.tr && lhs.br == rhs.br && lhs.bl == rhs.bl;
}

struct RectInsets {
  float left = 0.0F;
  float top = 0.0F;
  float right = 0.0F;
  float bottom = 0.0F;
};

constexpr bool operator==(const RectInsets& lhs, const RectInsets& rhs) noexcept {
  return lhs.left == rhs.left && lhs.top == rhs.top && lhs.right == rhs.right && lhs.bottom == rhs.bottom;
}

// Per-corner radii: top-left, top-right, bottom-right, bottom-left.
// Implicit construction from a single float sets all four corners uniformly,
// so existing `.radius = value` assignments continue to compile unchanged.
struct Radii {
  float tl = 0.0F;
  float tr = 0.0F;
  float br = 0.0F;
  float bl = 0.0F;

  Radii() = default;
  /* implicit */ Radii(float r) : tl(r), tr(r), br(r), bl(r) {} // NOLINT(google-explicit-constructor)
  Radii(float tlv, float trv, float brv, float blv) : tl(tlv), tr(trv), br(brv), bl(blv) {}
};

constexpr bool operator==(const Radii& lhs, const Radii& rhs) noexcept {
  return lhs.tl == rhs.tl && lhs.tr == rhs.tr && lhs.br == rhs.br && lhs.bl == rhs.bl;
}

struct GradientStop {
  float position = 0.0F;
  Color color{};
};

constexpr bool operator==(const GradientStop& lhs, const GradientStop& rhs) noexcept {
  return lhs.position == rhs.position && lhs.color == rhs.color;
}

// Linear-gradient darkening applied to an image's texels inside the image draw, so the image and
// its scrim resolve to a single antialiased edge instead of two stacked rounded rects. Only the
// color is affected; transparent texels stay transparent.
struct ImageScrim {
  GradientDirection direction = GradientDirection::Horizontal;
  std::array<GradientStop, 4> stops{};
  bool enabled = false;
};

constexpr bool operator==(const ImageScrim& lhs, const ImageScrim& rhs) noexcept {
  return lhs.enabled == rhs.enabled && lhs.direction == rhs.direction && lhs.stops == rhs.stops;
}

struct RoundedRectStyle {
  Color fill{};
  Color border{};
  FillMode fillMode = FillMode::Solid;
  GradientDirection gradientDirection = GradientDirection::Horizontal;
  std::array<GradientStop, 4> gradientStops{};
  CornerShapes corners{};
  RectInsets logicalInset{};
  Radii radius;
  float softness = 1.0F;
  bool noAa = false;
  bool invertFill = false;
  float borderWidth = 0.0F;
  bool outerShadow = false;
  float shadowCutoutOffsetX = 0.0F;
  float shadowCutoutOffsetY = 0.0F;
  bool shadowExclusion = false;
  float shadowExclusionOffsetX = 0.0F;
  float shadowExclusionOffsetY = 0.0F;
  float shadowExclusionWidth = 0.0F;
  float shadowExclusionHeight = 0.0F;
  CornerShapes shadowExclusionCorners{};
  RectInsets shadowExclusionLogicalInset{};
  Radii shadowExclusionRadius;
};

constexpr bool operator==(const RoundedRectStyle& lhs, const RoundedRectStyle& rhs) noexcept {
  return lhs.fill == rhs.fill
      && lhs.border == rhs.border
      && lhs.fillMode == rhs.fillMode
      && lhs.gradientDirection == rhs.gradientDirection
      && lhs.corners == rhs.corners
      && lhs.gradientStops == rhs.gradientStops
      && lhs.logicalInset == rhs.logicalInset
      && lhs.radius == rhs.radius
      && lhs.softness == rhs.softness
      && lhs.noAa == rhs.noAa
      && lhs.invertFill == rhs.invertFill
      && lhs.borderWidth == rhs.borderWidth
      && lhs.outerShadow == rhs.outerShadow
      && lhs.shadowCutoutOffsetX == rhs.shadowCutoutOffsetX
      && lhs.shadowCutoutOffsetY == rhs.shadowCutoutOffsetY
      && lhs.shadowExclusion == rhs.shadowExclusion
      && lhs.shadowExclusionOffsetX == rhs.shadowExclusionOffsetX
      && lhs.shadowExclusionOffsetY == rhs.shadowExclusionOffsetY
      && lhs.shadowExclusionWidth == rhs.shadowExclusionWidth
      && lhs.shadowExclusionHeight == rhs.shadowExclusionHeight
      && lhs.shadowExclusionCorners == rhs.shadowExclusionCorners
      && lhs.shadowExclusionLogicalInset == rhs.shadowExclusionLogicalInset
      && lhs.shadowExclusionRadius == rhs.shadowExclusionRadius;
}

struct SpinnerStyle {
  Color color{};
  float thickness = 2.0F;
};

// Whole-scene post-process applied when a surface's scene is composited: the
// scene renders to an offscreen texture that the effect program then resamples,
// so it can displace and re-colour content, which per-node draws cannot.
enum class PostEffectType : std::uint8_t { None, Crt };

// Tunables of the CRT post-effect. Defaults are the "very light" look; a plugin
// panel overrides them through panel.setEffect{...} using the snake_case keys
// noted on each field.
struct CrtEffectParams {
  float speed = 1.0F;           // speed: multiplier on the glitch clock
  float staticRate = 0.012F;    // static_rate: share of 2px rows that jitter
  float staticStrength = 0.005F; // static_strength: jitter distance (fraction of width)
  float burstChance = 0.05F;    // burst_chance: how often a whole frame fills with static
  float burstRate = 0.3F;       // burst_rate: row share during such a frame
  float burstStrength = 0.012F; // burst_strength: jitter distance during such a frame
  float slipChance = 0.035F;    // slip_chance: how often the lower part slips vertically
  float slipStrength = 0.05F;   // slip_strength: slip distance (fraction of height)
  float bandChance = 0.09F;     // band_chance: how often a horizontal band tears sideways
  float bandStrength = 0.1F;    // band_strength: tear distance (fraction of width)
  float bandHeight = 0.08F;     // band_height: max band height (fraction of height)
  float fringe = 1.5F;          // fringe: red/blue channel offset in displaced areas (px)
  float posterize = 6.0F;       // posterize: colour levels in displaced areas (0 = off)
  float lift = 0.2F;            // lift: brightness lift of displaced areas
  float scanline = 0.06F;       // scanline: darkening of scanline rows
  float scanlinePeriod = 2.0F;  // scanline_period: one dark row every N device rows
  float vignette = 0.5F;        // vignette: corner darkening strength
  float vignetteScale = 0.6F;   // vignette_scale: how far the darkening reaches inward

  bool operator==(const CrtEffectParams&) const = default;
};

struct ScenePostEffect {
  PostEffectType type = PostEffectType::None;
  float time = 0.0F;
  // Card rectangle in surface logical pixels: the region that gets scanlines and
  // vignette. Displacement applies to the whole surface.
  float rectX = 0.0F;
  float rectY = 0.0F;
  float rectWidth = 0.0F;
  float rectHeight = 0.0F;
  float radius = 0.0F;
  // intensity: 0..1 overall strength.
  float intensity = 1.0F;
  CrtEffectParams crt;

  bool operator==(const ScenePostEffect&) const = default;
};

// Circular progress gauge: a full track circle with a clockwise fill arc from 12 o'clock. Lengths are logical px.
struct RingStyle {
  Color fill{};
  Color track{};
  float thickness = 2.0F;
  float progress = 0.0F; // clamped 0-1
};
