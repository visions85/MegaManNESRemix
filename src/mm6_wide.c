/* Extend ordinary native actors; the stage director remains on its native camera. */
#include "mm6_wide.h"
#include "mm6_world.h"
#include "mm6_tall.h"
#include "mm6_enemies.h"
#include "mm6_proto.h"
#include "mm6_coop.h"
#include "mm6_net.h"
#include "cyc_mod.h"
#include "cyc_video.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <string.h>
#define R(a) cyc_mod_peek((uint16_t)(a))
#define P(a,v) cyc_mod_poke((uint16_t)(a),(uint8_t)(v))
typedef struct {char magic[4];uint8_t enabled,seen[128];uint64_t spawns,full,failed;} Wide;
static Wide S;static int s_on;
static int in_views(int x,int radius){
    int left[2];if(!mm6_coop_independent() || !mm6_coop_view_rects(left))return 0;
    return (x+radius>=left[0] && x-radius<left[0]+256) || (x+radius>=left[1] && x-radius<left[1]+256);
}
int mm6_wide_active(void){
    int independent=mm6_coop_independent(),camera,left,lo,hi,width=independent?256:mm6_net_simulation_width(cyc_video_width());
    return (independent || (s_on && width>256)) && R(0x3A0)==4 && !(R(0x3B7)&2) && mm6_world_geometry(width,&camera,&left,&lo,&hi);
}
/* The same for the picture only: every 8 px of scroll a column waits for its upload, and for that frame what stands beside the
 * console's 256 px was drawn 256 px to the left of its place. */
int mm6_wide_drawn(void){
    int independent=mm6_coop_independent(),width=independent?256:mm6_net_simulation_width(cyc_video_width());
    return (independent || (s_on && width>256)) && R(0x3A0)==4 && !(R(0x3B7)&2) && mm6_world_drawn(width);
}
static int one_wide(void){                                      /* the width of the one wide picture in play, or 0 */
    if(!s_on || mm6_coop_independent() || R(0x3A0)!=4 || (R(0x3B7)&2))return 0;
    int width=mm6_net_simulation_width(cyc_video_width());return width>256?width:0;
}
void mm6_wide_sides(int *l,int *r){int width=one_wide();*l=*r=0;if(width)mm6_world_sides(width,l,r);}
void mm6_wide_margins(int *l,int *r){int width=one_wide();*l=*r=0;if(width)mm6_world_margins(width,l,r);}
void mm6_wide_flight(int *l,int *r){int width=one_wide();*l=*r=0;if(width)mm6_world_flight(width,l,r);}
/* S.seen, by entry of the stage's list, while its place is in the picture: 1 it came in, 2 it took itself away (not killed) before the camera's 256 px
 * were there, so the original director still brings it, 3 they have been there: it had its turn, and comes again once its place has left the whole
 * picture, as a killed one (it stood there all at once in the middle of it: F9 report 063525). */
enum {CAME=1,LEFT=2,MET=3};
void mm6_wide_left(int id){if(id>=0 && id<128 && S.seen[id]==CAME)S.seen[id]=LEFT;}
static int room_for_side(int kind){int n=0;for(int slot=8;slot<=21;slot++)n+=!R(0x3A0+slot);return n>=(mm6_enemies_alone(kind)?2:5);}   /* (their shots need slots too, if they have any) */
static int spawn(uint16_t address){
    (void)address;int independent=mm6_coop_independent(),camera,left,lo,hi,width=independent?256:mm6_net_simulation_width(cyc_video_width());
    if(mm6_tall_on())return 0;                                /* ([MM7] mm6_tall.c brings them, by their heights too) */
    if(!mm6_wide_active() || cyc_mod_isolated() || (independent && mm6_coop_scene_locked()) || !mm6_world_geometry(width,&camera,&left,&lo,&hi))return 0;
    for(int id=0;id<128;id++){
        Mm6WorldActor a;if(!mm6_world_actor(id,&a))break;
        const int other=mm6_enemies_side(a.kind,a.x>>8);          /* the other games' kinds: -1 not one, 0 waits for the camera, 1 may come in at the sides */
        if((other<0?a.kind>=128:!other || independent) || a.y>=248)continue;
        int visible=independent?in_views(a.x,24):(a.x>=left+4 && a.x<left+width);
        if(a.x<lo || a.x>=hi || !visible){S.seen[id]=0;continue;}
        int bit=mm6_controls_prg(0x3E,0xDFB1+(id&7));if(R(0x650+(id>>3))&bit)continue;
        int exists=0;for(int slot=8;slot<=21;slot++)if(R(0x3FC+slot)==id)exists=1;
        const int met=a.x>=camera+4 && a.x<camera+256;
        if(exists){S.seen[id]=(uint8_t)(met || S.seen[id]==MET?MET:CAME);continue;}
        if(met && S.seen[id]==CAME)S.seen[id]=MET;
        if(S.seen[id] || met || (other>0 && !room_for_side(a.kind)))continue;
        if(!cyc_mod_isolate_begin()){S.failed++;break;}
        CycModRegs r;cyc_mod_regs(&r);r.y=0x3A;int ok=cyc_mod_call(0xCBC0,&r);
        r.y=(uint8_t)id;if(ok)ok=cyc_mod_call(0x81A7,&r);
        int slot=r.x,created=ok && slot>=8 && slot<=21 && R(0x3A0+slot)==a.kind && R(0x3FC+slot)==id;
        uint8_t fields[30];int n=0;if(created)for(int base=0x3A0;base<=0x63B;base+=23)fields[n++]=R(base+slot);
        cyc_mod_isolate_end();
        if(!ok){S.failed++;continue;}
        if(!created){S.full++;continue;}
        n=0;for(int base=0x3A0;base<=0x63B;base+=23)P(base+slot,fields[n++]);S.seen[id]=CAME;S.spawns++;
    }
    return 0;
}
static int authored(uint16_t address){
    (void)address;if(!mm6_wide_active() || cyc_mod_isolated() || mm6_tall_on())return 0;
    CycModRegs r;cyc_mod_regs(&r);Mm6WorldActor a;
    /* Native directional cursors may subsequently reach a killed margin
     * actor. Retain that authored identity until it leaves the whole view. */
    if(r.y>=128 || !mm6_world_actor(r.y,&a) || (a.kind>=128 && !S.seen[r.y]))return 0;
    if(mm6_coop_independent() && !mm6_coop_scene_locked() && !in_views(a.x,24)){S.seen[r.y]=0;return 1;}
    return S.seen[r.y]==CAME || S.seen[r.y]==MET;
}
static int reset(uint16_t address){(void)address;if(!cyc_mod_isolated())memset(S.seen,0,sizeof S.seen);return 0;}
/* 3E:D6F1 takes every object away. The ways into another room call it (3E:D71C-D86E: up, down, right, left, through a door), and
 * scripts do, with him staying where he is: the boss fight's (3F:FA3D) in the arena. */
int mm6_wide_room_change(void){
    CycModRegs r;cyc_mod_regs(&r);
    const int from=R(0x100|(uint8_t)(r.s+1))|(R(0x100|(uint8_t)(r.s+2))<<8);
    return from>=0xD71C && from<0xD880;
}
static int room(uint16_t address){                              /* none is in place any more (issue 31) */
    return mm6_wide_room_change()?reset(address):0;
}
static int cull(uint16_t address){
    (void)address;if(!mm6_wide_active() || cyc_mod_isolated())return 0;
    int independent=mm6_coop_independent();
    CycModRegs r;cyc_mod_regs(&r);int slot=r.x;if((slot<1 && !independent) || slot>21 || R(0x4B4+slot) || R(0x4CB+slot)>=248)return 0;
    int camera,left,lo,hi,width=independent?256:mm6_net_simulation_width(cyc_video_width()),x=(R(0x46F+slot)<<8)|R(0x486+slot);
    if(!mm6_world_geometry(width,&camera,&left,&lo,&hi))return 0;
    if(!independent && (slot<8 || R(0x3FC+slot)==0xFF)){        /* his shots and theirs go on to the picture's edge, past the walls of a room narrower than it */
        int l,r,sx=(int16_t)(x-camera);mm6_world_flight(width,&l,&r);if(sx<4-l || sx>=256+r)return 0;
    }else if(x<lo || x>=hi || (independent?!in_views(x,24):(x<left+4 || x>=left+width)))return 0;
    /* E485 has already performed the original coordinate calculations.
     * Change only its outside/inside result before its SEC/RTS tail. */
    r.p&=(uint8_t)~1;cyc_mod_set_regs(&r);return 1;
}
static int emitter(uint16_t address){
    (void)address;if(!mm6_wide_active() || cyc_mod_isolated())return 0;
    CycModRegs r;cyc_mod_regs(&r);int slot=r.x;if(slot<1 || slot>21)return 0;
    int caller=R(0x100|((r.s+1)&255))|(R(0x100|((r.s+2)&255))<<8);
    if(caller!=0xE265)return 0;
    int x=((R(0x46F+slot)<<8)|R(0x486+slot))-((R(0x57)<<8)|R(0x56));
    if(x>=4 && x<=255)return 0;
    /* Native E1E1 keeps updating animation, then skips only this ordinary
     * emitter call. A nonzero X prevents its full-OAM branch when OAM is empty;
     * the next iteration reloads X and the original caller restores its own X. */
    r.x=R(0x8C)?R(0x8C):1;cyc_mod_set_regs(&r);return 1;
}
/* Do two objects touch (3F:F726, Mega Man or his shot at $00/$01, the other in slot Y)? With the other one to the right MM6 takes
 * only the low byte of the distance, so one exactly a console screen (256 px) away counts as touching. On the console nothing is
 * that far off; in a wide picture, or with two views, an enemy there hurt him. As far apart as their half widths together
 * is a touch too (not so in height), and an enemy walking in passes through that (issue 77). */
static int far_apart(uint16_t address){
    (void)address;CycModRegs r;cyc_mod_regs(&r);if(r.y>22)return 0;
    int dx=((R(0x46F+r.y)<<8)|R(0x486+r.y))-((R(0x01)<<8)|R(0x00));
    int dy=((R(0x4B4+r.y)<<8)|R(0x4CB+r.y))-((R(0x03)<<8)|R(0x02)),a=R(0x08),b=R(0x0A);   /* a, b: their boxes */
    if(dx<256 || (dx&255)>(int)(mm6_controls_prg(0x3F,0xF7DC+a)+mm6_controls_prg(0x3F,0xF7DC+b)))return 0;
    if((dy<0?-dy:dy&255)>=(int)(mm6_controls_prg(0x3F,0xF845+a)+mm6_controls_prg(0x3F,0xF845+b)))return 0;   /* no touch: MM6's own way, its time kept */
    P(0x11,0);r.a=r.x;cyc_mod_set_regs(&r);return 1;
}
void mm6_wide_power(void){memset(&S,0,sizeof S);}
void mm6_wide_views_changed(void){
    int active=s_on || mm6_coop_independent();
    nes_mod_set_function_hook_enabled("mm6.wide.spawn",active);nes_mod_set_function_hook_enabled("mm6.wide.cull",active);
    nes_mod_set_function_hook_enabled("mm6.wide.emitter",active);nes_mod_set_function_hook_enabled("mm6.wide.authored",active);
    nes_mod_set_function_hook_enabled("mm6.wide.reset",active);nes_mod_set_function_hook_enabled("mm6.wide.room",active);nes_mod_set_function_hook_enabled("mm6.wide.touch",active);
}
void mm6_wide_set(int enabled){
    if(s_on!=(enabled!=0))memset(S.seen,0,sizeof S.seen);
    s_on=enabled!=0;mm6_wide_views_changed();
}
static int get(uint8_t *out,int cap){if(cap<sizeof S)return -1;memcpy(S.magic,"M6X2",4);S.enabled=(uint8_t)s_on;memcpy(out,&S,sizeof S);return sizeof S;}
static int valid(const uint8_t *in,int len){
    if(!len)return !(s_on || mm6_coop_independent());
    if(!in || len!=sizeof S || memcmp(in,"M6X2",4) || in[4]!=s_on)return 0;
    for(int i=0;i<128;i++)if(in[5+i]>MET)return 0;return 1;
}
static int set(const uint8_t *in,int len){if(!valid(in,len))return 0;if(len)memcpy(&S,in,sizeof S);else mm6_wide_power();return 1;}
int mm6_wide_json(char *out,size_t cap){return snprintf(out,cap,"\"wide\":{\"on\":%d,\"spawns\":%llu,\"full\":%llu,\"failed\":%llu}",s_on,(unsigned long long)S.spawns,(unsigned long long)S.full,(unsigned long long)S.failed);}
void mm6_wide_register(void){
    nes_mod_register_function_entry_plugin("mm6.wide.spawn",0x8120,spawn);nes_mod_register_function_entry_plugin("mm6.wide.cull",0xE4A5,cull);
    nes_mod_register_function_entry_plugin("mm6.wide.emitter",0xE2A9,emitter);
    nes_mod_register_function_entry_plugin("mm6.wide.authored",0x81A7,authored);nes_mod_register_function_entry_plugin("mm6.wide.reset",0x8032,reset);
    nes_mod_register_function_entry_plugin("mm6.wide.room",0xD6F1,room);
    nes_mod_register_function_entry_plugin("mm6.wide.touch",0xF726,far_apart);
    nes_mod_register_savestate_hook("mm6.wide",get,set);nes_mod_register_savestate_validator("mm6.wide",valid);
}
