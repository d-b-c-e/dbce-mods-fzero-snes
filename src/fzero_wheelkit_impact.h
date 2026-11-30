#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef enum { FZERO_IMPACT_NONE, FZERO_IMPACT_CONTACT, FZERO_IMPACT_CRASH } FzeroImpactKind;

typedef struct {
  bool active, crashed, boosting, boosted_button, discontinuity;
  uint16_t energy;
  uint8_t damage_timer;
} FzeroImpactSample;

typedef struct {
  FzeroImpactSample previous;
  unsigned cooldown, severity;
} FzeroImpactState;

typedef struct {
  FzeroImpactKind kind;
  unsigned damage;
  float magnitude;
} FzeroImpact;

static inline FzeroImpact FzeroImpactStep(FzeroImpactState *state, FzeroImpactSample sample) {
  const FzeroImpactSample previous = state->previous;
  state->previous = sample;
  if (state->cooldown) --state->cooldown;
  if (!sample.active || sample.discontinuity || !previous.active) {
    state->cooldown = state->severity = 0;
    return (FzeroImpact){0};
  }
  if (sample.crashed)
    return previous.crashed ? (FzeroImpact){0} : (FzeroImpact){FZERO_IMPACT_CRASH, 0, 0.40f};
  if (previous.crashed || previous.energy >= 0x8000u || sample.energy >= 0x8000u ||
      previous.energy <= sample.energy) return (FzeroImpact){0};

  const unsigned damage = previous.energy - sample.energy;
  const bool confirmed = sample.damage_timer > previous.damage_timer;
  if (damage < 16 || ((sample.boosted_button || sample.boosting) && !confirmed)) return (FzeroImpact){0};
  const unsigned severity = damage < 96 ? damage : 96;
  if (state->cooldown && severity <= state->severity) return (FzeroImpact){0};
  state->severity = severity;
  state->cooldown = 8;
  return (FzeroImpact){FZERO_IMPACT_CONTACT, damage, 0.25f + (severity - 16) * (0.25f / 80.0f)};
}
