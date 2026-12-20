#include "art.h"

// Seven-row small caps, ordered A-Z then 0-9.
static const uint8_t caps[][7] = {
  {14,17,17,31,17,17,17}, {30,17,17,30,17,17,30}, {15,16,16,16,16,16,15},
  {30,17,17,17,17,17,30}, {31,16,16,30,16,16,31}, {31,16,16,30,16,16,16},
  {15,16,16,19,17,17,15}, {17,17,17,31,17,17,17}, {31,4,4,4,4,4,31},
  {7,2,2,2,2,18,12}, {17,18,20,24,20,18,17}, {16,16,16,16,16,16,31},
  {17,27,21,21,17,17,17}, {17,25,25,21,19,19,17}, {14,17,17,17,17,17,14},
  {30,17,17,30,16,16,16}, {14,17,17,17,21,18,13}, {30,17,17,30,20,18,17},
  {15,16,16,14,1,1,30}, {31,4,4,4,4,4,4}, {17,17,17,17,17,17,14},
  {17,17,17,17,17,10,4}, {17,17,17,21,21,21,10}, {17,17,10,4,10,17,17},
  {17,17,10,4,4,4,4}, {31,1,2,4,8,16,31},
  {14,17,17,17,17,17,14}, {4,12,4,4,4,4,14}, {30,1,1,14,16,16,31},
  {30,1,1,14,1,1,30}, {2,6,10,18,31,2,2}, {31,16,16,30,1,1,30},
  {14,16,16,30,17,17,14}, {31,1,2,4,4,8,8}, {14,17,17,14,17,17,14},
  {14,17,17,15,1,1,14}
};

// Heavy slab figures with clipped corners.
static const uint8_t figures[][10] = {
  {62,127,99,99,99,99,99,99,127,62},
  {12,28,60,12,12,12,12,12,63,63},
  {62,127,99,3,14,56,96,96,127,127},
  {126,127,3,3,30,30,3,3,127,126},
  {6,14,30,54,102,102,127,127,6,6},
  {127,127,96,96,126,127,3,3,127,126},
  {30,62,96,96,126,127,99,99,127,62},
  {127,127,99,6,6,12,12,24,24,24},
  {62,127,99,99,62,62,99,99,127,62},
  {62,127,99,99,127,63,3,3,62,60}
};

static void glyph(int x,int y,const uint8_t *rows,int w,int h,int scale,GColor c) {
  for (int j=0;j<h;j++) {
    int run=0;
    for (int i=0;i<=w;i++) {
      if (i<w && (rows[j] & (1<<(w-1-i)))) run++;
      else if (run) {
        box(x+(i-run)*scale,y+j*scale,run*scale,scale,c);
        run=0;
      }
    }
  }
}

static void text(int center,int y,const char *msg,int spacing,GColor c) {
  int x=center-((int)strlen(msg)*spacing-spacing+5)/2;
  for (;*msg;msg++,x+=spacing) {
    if (*msg==' ') continue;
    int i=*msg>='A'? *msg-'A':*msg-'0'+26;
    if (i>=0 && i<36) glyph(x,y,caps[i],5,7,1,c);
  }
}

static void clock_digits(int h,int m,bool leading,int x,int y,GColor c) {
  if (leading) glyph(x,y,figures[h/10],7,10,3,c);
  glyph(x+(leading?24:0),y,figures[h%10],7,10,3,c);
  x+=leading?49:25;
  box(x,y+7,5,5,c);
  box(x,y+19,5,5,c);
  glyph(x+9,y,figures[m/10],7,10,3,c);
  glyph(x+33,y,figures[m%10],7,10,3,c);
}

void paint_clock(struct tm *now,int battery,int coins,const char *label) {
  const char *days="SUNMONTUEWEDTHUFRISAT";
  const char *months="JANFEBMARAPRMAYJUNJULAUGSEPOCTNOVDEC";
  char date[11];
  snprintf(date,sizeof(date),"%.3s %02d %.3s",days+now->tm_wday*3,now->tm_mday,months+now->tm_mon*3);
  int top=PBL_IF_ROUND_ELSE(10,6);
  text(W/2,top,date,7,PAPER);
  int h=now->tm_hour;
  h=(h+11)%12+1;
  bool lead=h>=10;
  text(W/2+(lead?62:51),top+30,now->tm_hour<12?"AM":"PM",6,PAPER);
  int x=W/2-(lead?52:40);
  clock_digits(h,now->tm_min,lead,x+2,top+14,INK);
  clock_digits(h,now->tm_min,lead,x,top+12,LIGHT);

  int y=H-PBL_IF_ROUND_ELSE(33,14);
  text(W/2,y,label,7,PAPER);
  int left=PBL_IF_ROUND_ELSE(W/2-30,7);
  int right=PBL_IF_ROUND_ELSE(W/2+2,W-35);
  y+=PBL_IF_ROUND_ELSE(13,0);
  box(left,y-1,18,9,LIGHT);
  box(left+18,y+1,2,5,LIGHT);
  box(left+1,y,16,7,INK);
  box(left+2,y+1,(battery*14+50)/100,5,battery<=20?RED:C(55FFAA,White));

  disc(right+4,y+3,4,GOLD);
  box(right+3,y,3,7,PAPER);
  box(right+4,y+1,1,5,RUST);
  char count[4];
  snprintf(count,sizeof(count),"%03d",coins);
  text(right+20,y,count,6,LIGHT);
}
