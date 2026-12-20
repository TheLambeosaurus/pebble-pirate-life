#include "art.h"

GContext *canvas;
int frame;
static Window *window;
static Layer *root;
static AppTimer *timer;
static struct tm now;
static int battery;
static int coins;
static bool covered;
static int burst;
static int quest;
static Encounter encounter;
static int award;

enum { LOOT_KEY=1, FPS=4, QUEST_FRAMES=16*FPS, REWARD_FRAMES=4*FPS };

static void draw(Layer *layer,GContext *ctx) {
  canvas=ctx;
  graphics_context_set_antialiased(ctx,false);
  int seed=now.tm_yday*31+now.tm_hour;
  Encounter scene=quest?encounter:chapter(now.tm_hour,now.tm_min);
#ifdef DEBUG_SCENE
  scene=DEBUG_SCENE;
#endif
  const char *labels[]={"OPEN SEA","BROADSIDE","KRAKEN","LAND HO","TREASURE"};
  const char *label=labels[scene];
  if (quest>0 && quest<=REWARD_FRAMES) label=award==1?"1 COIN":award==2?"2 COINS":"3 COINS";
  int x=scene==SAIL?W/2:W/2-PBL_IF_ROUND_ELSE(34,30);
  int y=SEA+sway(frame,18,2);
  paint_sea(scene,now.tm_hour,seed);
  paint_ship(x,y);
  paint_encounter(scene,x,y,seed);
  paint_clock(&now,battery,coins,label);
}

static void animate(void *context);
static void schedule(void) {
  if (!covered && (burst || quest) && !timer)
    timer=app_timer_register(1000/FPS,animate,NULL);
}

static void animate(void *context) {
  timer=NULL;
  if (covered) return;
  frame++;
  if (burst) burst--;
  if (quest && --quest==REWARD_FRAMES) {
    coins=(coins+award)%1000;
    persist_write_int(LOOT_KEY,coins);
  }
  layer_mark_dirty(root);
  schedule();
}

static void tapped(AccelAxisType axis,int32_t direction) {
  if (covered || quest || quiet_time_is_active()) return;
  encounter=encounter==BATTLE?KRAKEN:encounter==KRAKEN?TREASURE:BATTLE;
  award=encounter==TREASURE?3:encounter==KRAKEN?2:1;
  quest=QUEST_FRAMES;
  layer_mark_dirty(root);
  schedule();
}

static void minute(struct tm *t,TimeUnits changed) {
  now=*t;
#ifdef DEBUG_HOUR
  now.tm_hour=DEBUG_HOUR;
#endif
#ifdef DEBUG_MIN
  now.tm_min=DEBUG_MIN;
#endif
  if (!quest) frame=now.tm_min*13;
  burst=(battery>20 && !quiet_time_is_active())?4*FPS:0;
  layer_mark_dirty(root);
  schedule();
}

static void charge(BatteryChargeState state) {
  battery=state.charge_percent;
  layer_mark_dirty(root);
}

static void focus(bool active) {
  covered=!active;
  if (covered && timer) {
    app_timer_cancel(timer);
    timer=NULL;
  }
  if (active) {
    layer_mark_dirty(root);
    schedule();
  }
}

int main(void) {
  window=window_create();
  root=window_get_root_layer(window);
  layer_set_update_proc(root,draw);
  coins=persist_read_int(LOOT_KEY);
  charge(battery_state_service_peek());
  time_t stamp=time(NULL);
  minute(localtime(&stamp),MINUTE_UNIT);
  encounter=chapter(now.tm_hour,now.tm_min);
  window_stack_push(window,true);
  tick_timer_service_subscribe(MINUTE_UNIT,minute);
  battery_state_service_subscribe(charge);
  accel_tap_service_subscribe(tapped);
  app_focus_service_subscribe_handlers((AppFocusHandlers){.will_focus=focus,.did_focus=focus});
  APP_LOG(APP_LOG_LEVEL_INFO,"Pirate Life ready. Free heap %d",(int)heap_bytes_free());
  app_event_loop();
  if (timer) app_timer_cancel(timer);
  tick_timer_service_unsubscribe();
  accel_tap_service_unsubscribe();
  battery_state_service_unsubscribe();
  app_focus_service_unsubscribe();
  window_destroy(window);
}
