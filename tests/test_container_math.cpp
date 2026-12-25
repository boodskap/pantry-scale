// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
// As in config.h, for one 20 kg bar load cell
#define SCALE_COUNTS_PER_GRAM 107.0f
#define SCALE_STEADY_COUNTS 3000
#include "../firmware/pantry_scale/container_math.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)
static bool near(float a, float b, float by) { return std::fabs(a - b) <= by; }

static container::Limits jar() {
  container::Limits l;
  l.emptyGrams = 500;
  l.fullGrams = 5500;
  l.refillGrams = 1000;
  l.bigStep = 400;
  l.refillMargin = 150;
  return l;
}
constexpr float kLeast = 1500;

static void testScale() {
  container::Scale s;
  CHECK(!s.isLoaded(400000, kLeast));             // no zero yet, so nothing can be said
  CHECK(!s.calibrate(400000, 5500, kLeast));
  s.zero = -120000;
  s.hasZero = true;
  const int32_t full = -120000 + static_cast<int32_t>(5500 * 98.0f);
  CHECK(!s.isLoaded(-119000, kLeast));
  CHECK(!s.calibrate(-119000, 5500, kLeast));     // nothing on it
  CHECK(s.calibrate(full, 5500, kLeast));
  CHECK(near(s.grams(full), 5500, 1));
  CHECK(near(s.grams(-120000), 0, 1));
  const int32_t half = -120000 + static_cast<int32_t>(4500 * 98.0f);
  CHECK(!s.calibrate(half, 5500, kLeast));        // a jar that was begun is not taken for a full one
  CHECK(near(s.grams(full), 5500, 1));            // and changes nothing

  container::Scale turned;                        // load cell the other way up, or two wires swapped
  turned.hasZero = true;
  CHECK(turned.calibrate(-5500 * 110, 5500, kLeast));
  CHECK(near(turned.grams(-2000 * 110), 2000, 1));

  container::Scale broken;                        // one that hardly answers, or answers too much
  broken.hasZero = true;
  CHECK(!broken.calibrate(5500 * 30, 5500, 1000));
  CHECK(!broken.calibrate(5500 * 400, 5500, kLeast));

  int32_t out = 0;
  int32_t good[] = {1000, 1010, 990, 1005, 900000, 995, 1000, -50000};  // two stray ones
  CHECK(container::steadyValue(good, 8, out) && near(out, 1000, 10));
  int32_t moving[] = {1000, 19000, 3000, 7000, 15000, 11000, 2000, 6000};
  CHECK(!container::steadyValue(moving, 8, out));
  int32_t loose[] = {8388607, 8388607, 8388607, 8388607, 8388607, 8388607, 8388607, 8388607};
  CHECK(!container::steadyValue(loose, 8, out));
  CHECK(!container::steadyValue(good, 3, out));
}

// A home that takes perDay grams in two goes, at 8 and at 19 h, and fills the jar up when it is
// nearly empty. The scale looks once an hour, with the drift that we expect.
static void testMonths(float perDay) {
  container::Usage u;
  u.gramsPerDay = 300;
  const container::Limits l = jar();
  float food = 5000;
  bool saving = false, warned = false;
  int fills = 1, falseAlarms = 0, late = 0, worstDays = 0;
  float leftAtWarning = 0;
  for (int hour = 0; hour < 120 * 24; hour++) {
    const int hourOfDay = hour % 24;
    if (hourOfDay == 8 || hourOfDay == 19) food -= perDay / 2;
    if (food < 200 || food < perDay / 2) {
      if (!warned) late++;
      food = 5000 - std::rand() % 200;
      fills++;
      warned = false;
    }
    const float drift = 20 * std::sin(hour * 0.26f) + hour * 0.005f;
    float noise = (std::rand() % 11) - 5;
    container::Reading r = u.update(500 + food + drift + noise, 3600, l, saving);
    CHECK(r.present);
    if (u.maybe) {  // the second look, 2 minutes later
      noise = (std::rand() % 11) - 5;
      r = u.update(500 + food + drift + noise, 120, l, saving);
      CHECK(!u.maybe);
    }
    CHECK(near(r.percent, food / 50, 1.5f));
    if (r.refill && !warned) {
      warned = true;
      leftAtWarning = food;
    }
    if (r.refill && food > 1200) falseAlarms++;
    if (hour > 30 * 24 && hourOfDay == 0) {
      const int off = std::abs(r.daysLeft - static_cast<int>(food / perDay));
      if (off > worstDays) worstDays = off;
    }
  }
  std::printf("  %.0f g a day: %d fills, average found %.0f g, days left off by at most %d, last warning at %.0f g\n", perDay, fills, u.gramsPerDay, worstDays, leftAtWarning);
  CHECK(falseAlarms == 0 && late == 0);
  CHECK(near(u.gramsPerDay, perDay, perDay * 0.12f + 10));
  CHECK(worstDays <= 2 + 500 / perDay);
}

static void testOddThings() {
  container::Usage u;
  u.gramsPerDay = 300;
  const container::Limits l = jar();
  bool saving = false;
  container::Reading r = u.update(3000, 0, l, saving);
  CHECK(r.present && saving && !r.refill && r.daysLeft == 8 && near(r.leftGrams, 2500, 1) && near(r.percent, 50, 0.1f));

  // Somebody lifts one side while scooping: for one look it seems nearly empty. No warning, nothing learned.
  r = u.update(900, 3600, l, saving);
  CHECK(!r.refill && u.maybe);
  r = u.update(2800, 120, l, saving);
  CHECK(!r.refill && !u.maybe && near(u.dayGrams, 200, 1));

  // On the kitchen counter while cooking, then back with 600 g less.
  r = u.update(5, 3600, l, saving);
  CHECK(!r.present && !u.maybe);
  u.update(2200, 3600, l, saving);
  r = u.update(2195, 120, l, saving);
  CHECK(r.present && !u.maybe && near(u.dayGrams, 805, 1));

  // Filled up: shown at once, and not taken for use.
  r = u.update(5450, 3600, l, saving);
  CHECK(u.maybe && near(r.percent, 99, 0.1f));
  r = u.update(5450, 120, l, saving);
  CHECK(!u.maybe && near(u.dayGrams, 805, 1));

  // Below the mark: warned after a second look, kept while it hovers there, and ended by filling it.
  u.update(1450, 3600, l, saving);
  r = u.update(1450, 120, l, saving);
  CHECK(r.refill && saving);
  r = u.update(1600, 3600, l, saving);
  CHECK(r.refill && !u.maybe);
  u.update(5500, 3600, l, saving);
  r = u.update(5500, 120, l, saving);
  CHECK(!r.refill && saving);

  // Filled above the mark for full: not over 100%.
  r = u.update(5800, 3600, l, saving);
  CHECK(r.percent == 100);

  // Empty, and lighter than the setting says: nothing left, and not less than that.
  container::Usage v;
  r = v.update(400, 0, l, saving);
  CHECK(r.present && r.leftGrams == 0 && r.daysLeft == 0 && r.refill);

  // Zero was set with the empty container on it, so its weight is 0. Full below empty is no crash.
  container::Limits odd = l;
  odd.emptyGrams = 0;
  odd.fullGrams = 0;
  container::Usage w;
  r = w.update(-20, 0, odd, saving);
  CHECK(r.present && r.leftGrams == 0 && r.percent == 0);
}

int main() {
  testScale();
  testMonths(100);
  testMonths(300);
  testMonths(900);
  testOddThings();
  std::printf(failures ? "%d checks failed\n" : "Scale arithmetic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
