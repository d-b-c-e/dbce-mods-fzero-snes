#include "../src/fzero_wheelkit_impact.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

static FzeroImpact energy_loss(unsigned damage) {
  FzeroImpactState state = {0};
  FzeroImpactSample sample = {.active = true, .energy = 800};
  FzeroImpactStep(&state, sample);
  sample.energy -= damage;
  return FzeroImpactStep(&state, sample);
}

int main(void) {
  assert(energy_loss(5).kind == FZERO_IMPACT_NONE);
  assert(fabsf(energy_loss(16).magnitude - 0.25f) < 0.0001f);
  assert(fabsf(energy_loss(24).magnitude - 0.275f) < 0.0001f);
  assert(fabsf(energy_loss(96).magnitude - 0.50f) < 0.0001f);
  assert(fabsf(energy_loss(240).magnitude - 0.50f) < 0.0001f);

  FzeroImpactState state = {0};
  FzeroImpactSample sample = {.active = true, .energy = 800};
  FzeroImpactStep(&state, sample);
  sample.boosted_button = true;
  sample.energy = 778;
  assert(FzeroImpactStep(&state, sample).kind == FZERO_IMPACT_NONE);
  sample.boosted_button = false;
  sample.boosting = true;
  sample.energy = 756;
  assert(FzeroImpactStep(&state, sample).kind == FZERO_IMPACT_NONE);
  sample.damage_timer = 9;
  sample.energy = 732;
  FzeroImpact hit = FzeroImpactStep(&state, sample);
  assert(hit.kind == FZERO_IMPACT_CONTACT && hit.damage == 24);
  sample.boosting = false;
  --sample.damage_timer;
  sample.energy = 708;
  assert(FzeroImpactStep(&state, sample).kind == FZERO_IMPACT_NONE);
  sample.energy = 620;
  assert(FzeroImpactStep(&state, sample).kind == FZERO_IMPACT_CONTACT);

  sample.crashed = true;
  assert(FzeroImpactStep(&state, sample).kind == FZERO_IMPACT_CRASH);
  assert(FzeroImpactStep(&state, sample).kind == FZERO_IMPACT_NONE);
  sample.active = false;
  assert(FzeroImpactStep(&state, sample).kind == FZERO_IMPACT_NONE);
  sample.active = true;
  assert(FzeroImpactStep(&state, sample).kind == FZERO_IMPACT_NONE);

  sample.crashed = false;
  sample.energy = 500;
  assert(FzeroImpactStep(&state, sample).kind == FZERO_IMPACT_NONE);
  sample.discontinuity = true;
  sample.energy = 120;
  assert(FzeroImpactStep(&state, sample).kind == FZERO_IMPACT_NONE);
  sample.discontinuity = false;
  sample.active = false;
  sample.energy = 20;
  assert(FzeroImpactStep(&state, sample).kind == FZERO_IMPACT_NONE);

  puts("F-Zero impact: severity, boost, cooldown, crash edge, finish and discontinuity passed");
  return 0;
}
