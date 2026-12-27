/* Do the math libraries of all systems give the same weapons? Every formula with sin(), cos(), atan2() or sqrt() whose
 * result reaches a save state, for every input: build it on each system as the game is built (-O3; Android with
 * -ffp-contract=off), run it, and compare the lines. All must be equal, or online play between systems drifts apart.
 * dive: mm6_wpn4_dive.c; hornet, vel, jewel: mm6_wpn9.c; ring: mm6_wpn4_ring.c; shield: mm6_wpn10b.c;
 * wave: mm6_remix.c; scene9, scene10, end10, throw: mm6_scene9.c, mm6_scene10.c, mm6_ending10.c. */
#define _USE_MATH_DEFINES
#include <math.h>
#include <stdio.h>
#include <stdint.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
static uint32_t H; static void p(long v){H=(H^(uint32_t)v)*16777619u;}
#define S(n,...) H=2166136261u; {__VA_ARGS__} printf("%s=%08x ",n,H);
int main(void){
 S("dive",for(int x=-1024;x<=1024;x++)for(int y=-300;y<=300;y++){double dx=x,dy=y;p((int)lround(atan2(dx,-dy)/(M_PI/8))&15);})
 S("hornet",for(int x=-1024;x<=1024;x++)for(int y=-300;y<=300;y++)p((uint16_t)(int)lround(atan2(y,x)*65536.0/6.283185307179586));)
 S("vel",for(int i=0;i<65536;i++){uint16_t a=(uint16_t)i;double r=a*6.283185307179586/65536.0;p((int)lround(cos(r)*512));p((int)lround(sin(r)*512));})
 S("ring",for(int sp=0x100;sp<=0x800;sp+=0x80)for(int x=-512;x<=512;x++)for(int y=-256;y<=256;y++){double dx=x,dy=y,d=sqrt(dx*dx+dy*dy);if(d<1)d=1;p((int)lround(sp*dx/d));p((int)lround(sp*dy/d));})
 S("shield",for(int g=-512;g<768;g++)for(int R=0;R<256;R++){double a=g*6.283185307179586/256;p((int)lround(cos(a)*R));p((int)lround(sin(a)*R));})
 S("jewel",for(int a=0;a<256;a++){double rad=20+2*sin(a*2*6.283185307179586/256);for(int i=0;i<4;i++){double r=(a+64*i)*6.283185307179586/256;p((int)lround(cos(r)*rad));p((int)lround(sin(r)*rad));}})
 S("wave",static const int w[][2]={{46,9},{64,5},{80,4}};for(int k=0;k<3;k++)for(int t=-2000;t<4000;t++)p((int)lround(sin(6.2831853*t/w[k][0])*w[k][1]));)
 S("scene10",for(int s=0;s<1024;s++)for(int half=0;half<8;half++)p((int)lround(sin(2*s*3.14159265358979/128)*(0x6000-half*0xDB6)/256));)
 S("scene9",for(int s=0;s<256;s++)p((int)lround(sin(s*3.14159265358979/128)*0x50));)
 S("end10",for(int w=0;w<256;w++)for(int d=0;d<32;d++){const double way=w*3.14159265358979/128;p((int)(cos(way)*d));p((int)(sin(way)*d));})
 S("throw",for(int h=1;h<65536;h++){const double up=sqrt(2.0*0x40*h);p(-(int)up);for(int x=-60000;x<60000;x+=9973)p((int)(x/(2*up/0x40)));})
 puts("");return 0;}
