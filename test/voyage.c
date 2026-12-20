#include <assert.h>
#include "../src/c/voyage.h"

int main(void) {
  int minutes[5]={0};
  for (int h=0;h<24;h++) {
    for (int m=0;m<60;m++) {
      Encounter scene=chapter(h,m);
      assert(scene>=SAIL && scene<=TREASURE);
      minutes[scene]++;
      if (m<13 || m>=55) assert(scene==SAIL);
      else if (m<32) assert(scene==BATTLE || scene==KRAKEN);
      else if (m<45) assert(scene==ISLAND);
      else assert(scene==TREASURE);
    }
    assert(chapter(h,13)!=chapter(h,22));
    assert(chapter(h,13)!=chapter((h+1)%24,13));
  }
  assert(minutes[BATTLE]==minutes[KRAKEN]);
  assert(minutes[TREASURE]==240);
}
