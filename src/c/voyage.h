#pragma once

typedef enum { SAIL, BATTLE, KRAKEN, ISLAND, TREASURE } Encounter;

// A new voyage every hour, with the two hazards in a different order.
static inline Encounter chapter(int hour, int minute) {
  if (minute < 13 || minute >= 55) return SAIL;
  if (minute < 22) return (hour & 1) ? KRAKEN : BATTLE;
  if (minute < 32) return (hour & 1) ? BATTLE : KRAKEN;
  return minute < 45 ? ISLAND : TREASURE;
}
