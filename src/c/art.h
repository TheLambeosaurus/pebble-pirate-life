#pragma once
#include <pebble.h>
#include "voyage.h"

// All coordinates are in the original 144/180 pixel displays' units.
#define W PBL_IF_ROUND_ELSE(180,144)
#define H ((PBL_DISPLAY_HEIGHT*W+PBL_DISPLAY_WIDTH/2)/PBL_DISPLAY_WIDTH)
#define SEA (H-PBL_IF_ROUND_ELSE(49,39))

#define C(rgb,bw) PBL_IF_COLOR_ELSE(GColorFromHEX(0x##rgb), GColor##bw)
#define INK   GColorBlack
#define NAVY  C(000055,Black)
#define DEEP  C(005555,Black)
#define FOAM  C(AAFFFF,White)
#define PAPER C(FFFFAA,White)
#define GOLD  C(FFAA00,White)
#define LIGHT GColorWhite
#define WOOD  C(AA5500,White)
#define RUST  C(550000,Black)
#define RED   C(FF0000,White)
#define PEACH C(FFAA55,White)

extern GContext *canvas;
extern int frame;
static inline int px(int v) { return (v * PBL_DISPLAY_WIDTH + W*64 + W/2)/W - 64; }
static inline void box(int x,int y,int w,int h,GColor c) {
  graphics_context_set_fill_color(canvas,c);
  graphics_fill_rect(canvas,GRect(px(x),px(y),px(x+w)-px(x),px(y+h)-px(y)),0,GCornerNone);
}
static inline void dot(int x,int y,GColor c) { box(x,y,1,1,c); }
static inline void line(int x,int y,int X,int Y,GColor c) {
  graphics_context_set_stroke_color(canvas,c);
  graphics_draw_line(canvas,GPoint(px(x),px(y)),GPoint(px(X),px(Y)));
}
static inline void disc(int x,int y,int r,GColor c) {
  graphics_context_set_fill_color(canvas,c);
  graphics_fill_circle(canvas,GPoint(px(x),px(y)),px(r));
}
static inline int sway(int phase,int period,int amplitude) {
  return sin_lookup((phase%period)*TRIG_MAX_ANGLE/period)*amplitude/TRIG_MAX_RATIO;
}

void paint_sea(Encounter scene,int hour,int seed);
void paint_ship(int x,int y);
void paint_encounter(Encounter scene,int x,int y,int seed);
void paint_clock(struct tm *now,int battery,int coins,const char *label);
