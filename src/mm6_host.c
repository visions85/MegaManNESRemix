/* Native MM6 equipment, palette and CHR-RAM descriptors remain authoritative. */
#include "mm6_words.h"
#include "mm6_adapt.h"
#include "mm6_lang.h"
#include "mm6_jukebox.h"
#include "mm6_post.h"
#include "mm6_stats.h"
#include "mm6_char.h"
#include "mm6_wget.h"
#include "mm6_sellook.h"
#include "mm6_proto.h"
#include "mm6_zero.h"
#include "mm6_bass.h"
#include "mm6_world.h"
#include "mm6_sprites.h"
#include "mm6_wide.h"
#include "mm6_coop.h"
#include "mm6_enemies.h"
#include "mm6_charge.h"
#include "mm6_net.h"
#include "mm6_menu.h"
#include "mm6_crossover.h"
#include "mm6_files.h"
#include "mm6_update.h"
#include "mm6_selfupdate.h"
#include "mm6_bug_post.h"
#include "mm6_select.h"
#include "mm6_weapons.h"
#include "mm6_wname.h"
#include "mm6_tanks.h"
#include "mm6_shop.h"
#include "cyc_core.h"
#include "cyc_host_extras.h"
#include "cyc_session.h"
#include "cyc_host.h"
#include "cyc_tcp.h"
#ifdef CYC_WITH_RECOMP_UI
#include "recomp_runtime_ui.h"
#endif
#include "cyc_input.h"
#include "cyc_mod.h"
#include "cyc_ring.h"
#include "logical_input.h"
#include "mod_runtime.h"
#include "cyc_widescreen.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include "mm6_save.h"
#include "mm6_wheel.h"
#include "mm6_retry.h"
#include "mm6_music.h"
#include "mm6_options.h"
#include "mm6_psel.h"
#include "mm6_switch.h"
#include "mm6_keep.h"
static void audio_mix(void *ctx,int16_t *s,size_t n){(void)ctx;mm6_music_mix(s,n);}
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define R(a) cyc_mod_peek((uint16_t)(a))
#define P(a,v) cyc_mod_poke((uint16_t)(a),(uint8_t)(v))
/* buster: the X button (CYC_GAME_X) fires the plain buster whatever weapon is
 * equipped, without unequipping it: 1 wanted, 2 on (B is held for the player
 * while X is, and 38:856A runs MM6's buster routine 38:862C in place of the
 * weapon's: mm6_controls_buster_fire), 3 X let go (the game sees B released:
 * a charged shot fires), then idle. $0699, Mega Man's colours and tiles and
 * the shots on screen are left alone. 4 is only met in an older save state
 * (the weapon was swapped out then): it is put back. slide: the Y button (CYC_GAME_Y) is Down +
 * a fresh A for one frame; with A already held, A is let go for a frame first
 * (slide = 1: press next frame; 2: this frame's Down + A are the button's). In the air it does nothing: its A was a second jump, or the
 * Super Adapter's (F9 b4a01a); on top of a ladder he slides instead of climbing down (slide_ladder, aabb6f). tank: the Z button (CYC_GAME_Z) was pressed, the
 * equipped tank is used at the next dispatch (mm6_tanks.c). wheel: what the weapon
 * wheel asks for at the next dispatch, with held its state (mm6_wheel.c: E1-E10), back: the
 * weapon before the favorite tool, + 1. Offline only, with the slide and the tank: all but L, R and X read 0 in a netplay room. */
enum {LR=CYC_GAME_L|CYC_GAME_R};     /* pending: both held is the Mega Buster (issue 107), whatever the first of the two has changed to */
enum {BUSTER_IDLE,BUSTER_WANT,BUSTER_ON,BUSTER_RELEASED,BUSTER_RESTORE};
typedef struct {char magic[4];uint8_t on,previous,pending,hurt;uint64_t changes;uint8_t buster,stash,slide,tank,tank_held,wheel,back,held;} Controls;
#define CONTROLS_V3 16   /* "M6W3" states: no buster fields */
_Static_assert(sizeof(Controls)==24 && offsetof(Controls,buster)==CONTROLS_V3,"Controls layout");
static Controls s_players[2];
#define S (s_players[mm6_coop_seat()])
static int s_on;
static int s_turn;       /* L / R pressed anew in this frame, for the menus' pages: -1 / 1 (issue 45) */
int mm6_host_page_turn(void){const int n=s_turn;s_turn=0;return n;}
static int s_random;     /* X pressed anew in this frame, for the stage select's random boss (issue 136) */
int mm6_host_random_press(void){const int n=s_random;s_random=0;return n;}
static struct {uint32_t at;int free;} s_loop[2];   /* the player's own loop: the frame it last ran in, and whether his weapon could be changed */
/* The weapon wheel is open: the action stands still. */
static int s_held;      /* the stage loop was held in this frame */
static int s_astray;    /* frames the wheel is open and the stage loop did not come by: a room change began in that very frame */
static int wheel_open(void){return s_on && ((s_players[0].held|s_players[1].held)>>4)!=0;}
static int s_proto_on,s_proto_mode=1,s_proto_start=1;
static int s_coop,s_roster,s_view_preference;
int mm6_host_view_preference(void){return s_view_preference;}
void mm6_host_view_set(int mode){s_view_preference=mode;mm6_coop_view_set(mode);}
static uint8_t *s_cart;
static size_t s_size;
static FILE *s_log;
static int s_wide,s_flicker;
static unsigned s_lines;
/* Lines of CPU time added to a frame (they are not seen): 262 with the slowdown option. A second player's turn is work MM6 never had: without
 * room for it one frame in 500 of a boss fight came too late, and a boss drawn in the background was torn in it (64 lines: one in 5000; 96: none). */
unsigned mm6_host_lines(int slowdown,int coop){return slowdown?(unsigned)slowdown:coop?MM6_COOP_LINES:0;}
static bool budget(void){return cyc_set_extra_scanlines(mm6_host_lines((int)s_lines,s_coop));}
static char s_aspect[16]="fit";
static unsigned prg(unsigned bank,unsigned address) {
    size_t at=(size_t)bank*8192+(address&8191);
    return at<s_size?s_cart[at]:255;
}
unsigned mm6_controls_prg(unsigned bank,unsigned address){return prg(bank,address);}
int mm6_controls_cart(void){return s_cart!=NULL;}
static int graphics(unsigned id,int commit,uint8_t *decoded) {
    /* C95C: count in 16-byte units, destination in 16-byte units, a 9-bit
     * source offset in 16-byte units, and the physical source PRG bank. */
    unsigned descriptor=0x8000+4*id;
    unsigned count=prg(0x37,descriptor)*16,dest=prg(0x37,descriptor+1)*16;
    unsigned low=prg(0x37,descriptor+2),flags=prg(0x37,descriptor+3);
    dest|=(flags&128)<<5;
    size_t source=(size_t)((flags&126)>>1)*8192+(low|((flags&1)<<8))*16;
    if(!count || source+count>s_size || dest+count>8192)return 0;
    if(decoded){
        if(dest<0x1000 || dest+count>0x1800)return 0;
        memcpy(decoded+dest-0x1000,s_cart+source,count);
    }
    if(commit)for(unsigned i=0;i<count;i++)if(!cyc_mod_chr_poke((uint16_t)(dest+i),s_cart[source+i]))return 0;
    return 1;
}
static int palette(unsigned id,uint8_t out[32]) {
    /* C9EF: bit6 inserts the universal color, bit7 ends the packet. */
    unsigned pointer=prg(0x37,0x9000+id)|(prg(0x37,0x9100+id)<<8);
    if(pointer<0x8000 || pointer>=0xa000)return 0;
    unsigned at=prg(0x37,pointer);
    for(unsigned i=1;i<=65 && pointer+i<0xa000;i++) {
        unsigned value=prg(0x37,pointer+i);
        if(value&64){if(at>=32)return 0;out[at++]=15;}
        if(at>=32)return 0;
        out[at++]=(uint8_t)(value&63);
        if(value&128)return 1;
    }
    return 0;
}
int mm6_controls_restore_graphics(void) {
    /* Retail 95CC..95F5 reloads this same base/form and weapon packet.
     * The two native personal pools share one physical CHR-RAM window. */
    unsigned form=R(0x9B),weapon=R(0x699);
    if(!s_cart || form>2)return 0;
    int cross=weapon>9;if(cross)weapon=0;                 /* a crossover weapon: its own tiles over the buster's */
    unsigned base=prg(0x38,0x96C7+form),extra=prg(0x3F,0xF708+weapon);
    if(!graphics(base,0,NULL) || (weapon && !graphics(extra,0,NULL)))return 0;
    return graphics(base,1,NULL) && (!weapon || graphics(extra,1,NULL)) && (!cross || mm6_weapons_tiles(NULL));
}
int mm6_controls_read_graphics(uint8_t out[2048]) {
    unsigned form=R(0x9B),weapon=R(0x699);
    if(!s_cart || !out || form>2)return 0;
    int cross=weapon>9;if(cross)weapon=0;
    unsigned base=prg(0x38,0x96C7+form),extra=prg(0x3F,0xF708+weapon);
    return graphics(base,0,out) && (!weapon || graphics(extra,0,out)) && (!cross || mm6_weapons_tiles(out));
}
int mm6_controls_palette_colors(int seat,int id,uint8_t out[8]){
    uint8_t colors[32];for(int i=0;i<32;i++)colors[i]=R(0x360+i);
    for(int i=0;i<8;i++)colors[16+i]=(uint8_t)mm6_coop_read(seat,0x370+i);
    if(!s_cart || id<0 || id>255 || !palette((unsigned)id,colors))return 0;
    const int c=mm6_enemies_backdrop();if(c>=0)colors[16]=(uint8_t)c;
    memcpy(out,colors+16,8);return 1;
}
static int safe_for(int seat) {
    /* Native Start is evaluated here only in the live player loop. The
     * frozen bit marks the retail menu; nonzero 9B is a Rush adapter form. */
    if(mm6_coop_enabled() && (!mm6_coop_ready() || (R(0x3B7)&2)))return 0;
    return s_cart && mm6_coop_read(seat,0x3A0) && mm6_coop_read(seat,0x3E5)<28 && !s_players[seat].hurt &&
        !mm6_proto_swapping() && !mm6_coop_read(seat,0x9A) && !mm6_coop_read(seat,0x9B) && !(mm6_coop_read(seat,0x3B7)&2);
}
static int safe(void){return safe_for(mm6_coop_seat());}
/* He is being knocked back (38:84B0 to 38:851A). RAM $95 does not say so: it is whatever his state counts
 * (6 frames when he starts to walk, $19 in a slide), and a slide leaves it at 4 until he walks again. */
int mm6_controls_hurt(void) {return S.hurt;}
int mm6_controls_restore_palette(void) {
    uint8_t colors[32];for(int i=0;i<32;i++)colors[i]=R(0x360+i);
    if(!palette(R(0xae),colors))return 0;
    const int c=mm6_enemies_backdrop();if(c>=0)colors[16]=(uint8_t)c;
    for(int i=0;i<32;i++)P(0x360+i,colors[i]);P(0x46,R(0x46)+1);return 1;
}
/* A teleporter inside a stage loads the stage anew, and MM6 takes his weapon off as it does (3E:CE32). OUT notes what he has in hand; once the load
 * says that it was a teleporter's (IN) it goes back on in the first frame he stands (two players: mm6_coop.c, initialize). Any other load, a death's or the next
 * stage's, leaves him the buster (issues 129, 137, 140). */
static struct {uint8_t weapon[2],noted,go;} s_rearm;   /* go: bit 0 / 1 = this player's is still to come */
static int hurt_begin(uint16_t address) {(void)address;S.hurt=1;S.pending=0;mm6_shop_hit();return 0;}
static int hurt_end(uint16_t address) {
    S.hurt=0;S.pending=0;
    if(address==0x802D){S.buster=BUSTER_IDLE;S.stash=0;mm6_coop_arrival();}
    return 0;
}
/* Equip $0699 value `next`: an MM6 weapon 0-9, or a crossover weapon (>9,
 * mm6_weapons.c), which runs on the buster's base graphics and palette.
 * cancel: native 9617/9624, the personal firing task and its actors (slots
 * 1-7, crossover shots included) go, as a menu change does. */
static int equip(int next,int cancel) {
    int current=R(0x699),native=next>9?0:next;
    if(next==current)return 0;
    unsigned base_graphics=prg(0x38,0x96c7),weapon_graphics=prg(0x3f,0xf708+native);
    unsigned base_palette=prg(0x38,0x96ca),weapon_palette=prg(0x38,0x962f+native);
    uint8_t colors[32];for(int i=0;i<32;i++)colors[i]=R(0x360+i);
    if(!graphics(base_graphics,0,NULL) || (native && !graphics(weapon_graphics,0,NULL)) ||
        !palette(base_palette,colors) || (native && !palette(weapon_palette,colors)))return 0;
    if(!graphics(base_graphics,1,NULL) || (native && !graphics(weapon_graphics,1,NULL)))return 0;
    if(cancel){
        P(0xa5,255);P(0x9e,0);P(0x22,0);
        for(int slot=1;slot<=7;slot++)P(0x3a0+slot,0);
    }
    if(current>9)mm6_weapons_leave();
    P(0x699,native);
    const int c=mm6_enemies_backdrop();if(c>=0)colors[16]=(uint8_t)c;   /* (the packet's is black: a sky went dark for a frame, issue 53) */
    for(int i=0;i<32;i++)P(0x360+i,colors[i]);
    P(0xae,native?weapon_palette:base_palette);P(0x46,R(0x46)+1);
    if(next>9)mm6_weapons_equip(next,cancel);
    S.changes++;return 1;
}
/* what a player has in hand as a mm6_weapons_cycle() value ($3E is several weapons, and which one is not in RAM: each player's own is kept) */
static int in_hand(int seat){
    const uint8_t *kept=mm6_coop_kept(seat);
    uint8_t his[1+MM6_WEAPONS_SHARED],live[1+MM6_WEAPONS_SHARED];
    if(!kept)return mm6_weapons_value_now(mm6_coop_read(seat,0x699));
    memcpy(his,kept,sizeof his);
    mm6_weapons_shared(live,0);mm6_weapons_shared(his,1);
    const int v=mm6_weapons_value_now(mm6_coop_read(seat,0x699));
    mm6_weapons_shared(live,1);return v;
}
int mm6_controls_rearm_due(void){return s_rearm.go;}
void mm6_controls_rearm_put(int seat){
    const int put=s_rearm.go>>seat&1?s_rearm.weapon[seat]:0;
    s_rearm.go&=(uint8_t)~(1<<seat);
    if(put && !R(0x699))equip(put,0);
}
void mm6_controls_rearm(int what){
    if(what==MM6_REARM_OUT){
        for(int i=0;i<2;i++)s_rearm.weapon[i]=(uint8_t)in_hand(i);
        s_rearm.noted=1;s_rearm.go=0;
    }else if(what==MM6_REARM_NONE)s_rearm.go=0;
    else if(s_rearm.noted){s_rearm.noted=0;s_rearm.go=mm6_coop_enabled()?3:1;}
}
/* the menu name of a $0699 / mm6_weapons_cycle() value */
static const char *weapon_name(int v) {
    static const char *const mm6[10]={"M.BUSTER","Y.SPEAR","W.STORM","B.ATTACK","F.BLAST","PLANT.B","KNIGHT.C","SILVER.T","C.FLASH","BEAT"};
    if(!v && mm6_bass_selected())return MM6_BASS_BUSTER;
    if(!v && mm6_zero_selected())return MM6_ZERO_BUSTER;
    if(v>=0 && v<=9)return mm6[v];
    int k=mm6_weapons_value_k(v);
    return k?mm6_weapons_name(k):NULL;
}
static int dispatch(uint16_t address) {
    (void)address;
    if(mm6_proto_dispatch()){S.pending=0;return 1;}
    unsigned fresh=S.pending,tank=S.tank,wish=S.wheel&15;S.pending=0;S.tank=0;S.wheel&=0xF0;
    if(!s_on || !safe())return 0;
    mm6_wheel_frame(mm6_coop_seat());
    s_loop[mm6_coop_seat()].at=cyc_ring_frame;s_loop[mm6_coop_seat()].free=!S.buster && !mm6_weapons_busy();
    if(tank){mm6_tanks_button(mm6_coop_seat());return 0;}
    if(S.buster==BUSTER_WANT){
        if(mm6_weapons_busy())return 0;
        S.buster=BUSTER_ON;return 0;
    }
    if(S.buster==BUSTER_RESTORE){                   /* (a state saved by an older build) */
        if(mm6_weapons_busy())return 0;
        if(S.stash && !R(0x699))equip(S.stash,0);   /* the buster's shots stay out */
        S.buster=BUSTER_IDLE;S.stash=0;return 0;
    }
    if(wish && !S.buster && !mm6_weapons_busy()){
        const int now=mm6_weapons_value_now(R(0x699)),to=mm6_wheel_value(mm6_coop_seat(),(int)wish,now,&S.back);
        if(to>=0 && to!=now && equip(to,1))mm6_wname_show(weapon_name(to));
        return 0;
    }
    if(fresh==LR && (S.buster || mm6_weapons_busy())){S.pending=LR;return 0;}   /* as soon as it can be */
    if(S.buster || !fresh || mm6_weapons_busy())return 0;
    int current=R(0x699),next=fresh==LR?0:mm6_weapons_cycle(current,fresh==CYC_GAME_L?-1:1);
    if(next!=current && equip(next,1))mm6_wname_show(weapon_name(next));
    return 0;
}
/* 38:856A, the player's per-frame fire dispatch (JMP through a table by
 * $0699), while the X buster is on or just let go: $0699 reads 0 for that one
 * dispatch, so it jumps to MM6's buster routine 38:862C, whose first
 * instruction (hook mm6.controls.buster-entry) puts the weapon back before any
 * of it runs (862C..86CD never reads $0699). Nothing is swapped: a charged
 * shot's palette reload (C9EF with $AE) loads the equipped weapon's colours.
 * Called first by mm6_weapons.c's own 856A hook too (whichever runs first);
 * 1 = the buster runs this frame (the caller then leaves 856A to MM6). */
static uint8_t s_buster_weapon;   /* $0699 while 856A..862C sees 0, 0 = none */
int mm6_controls_buster_fire(void) {
    if(s_buster_weapon)return 1;
    if(!mm6_controls_buster_held() || !R(0x699) || R(0x9B))return 0;
    s_buster_weapon=R(0x699);P(0x699,0);if(s_buster_weapon>9)mm6_weapons_buster_shot();return 1;
}
int mm6_controls_buster_held(void){return s_on && (S.buster==BUSTER_ON || S.buster==BUSTER_RELEASED);}
int mm6_controls_buster_pressed(void){return s_on && S.buster>=BUSTER_WANT && S.buster<=BUSTER_RELEASED;}
/* MM6 buster shots count as the buster whatever is equipped: X is on, or a buster shot (shot
 * byte $1x: plain $11 .. full charge $13) is in slots 1-7 */
int mm6_controls_buster_out(void){
    if(mm6_controls_buster_held())return 1;
    for(int s=1;s<=7;s++)if(R(0x3A0+s) && (R(0x583+s)&0xF0)==0x10)return 1;
    return 0;
}
int mm6_controls_buster_tiles(uint8_t out[2048]){return s_cart && out && graphics(prg(0x38,0x96C7),0,out);}
static int buster_fire(uint16_t address){(void)address;mm6_controls_buster_fire();return 0;}
static int buster_entry(uint16_t address){
    (void)address;
    if(s_buster_weapon){P(0x699,s_buster_weapon);s_buster_weapon=0;}
    return 0;
}
int mm6_controls_slide(void){return s_on && S.slide==2;}
/* 38:8839, a ladder in reach and up or down held: in the first frame of a slide MM6 took the button's Down for it */
static int slide_ladder(uint16_t address){(void)address;return !cyc_mod_isolated() && mm6_controls_slide();}   /* (1: RTS, as 38:887D) */
void mm6_controls_refresh(void) {
    int active=s_on || mm6_proto_enabled() || mm6_coop_enabled();
    nes_mod_set_function_hook_enabled("mm6.player.inventory",active);
    nes_mod_set_function_hook_enabled("mm6.controls.slide-ladder",s_on);
    nes_mod_set_function_hook_enabled("mm6.controls.hurt",1);   /* always: mm6_controls_hurt() is asked by the stages too */
    nes_mod_set_function_hook_enabled("mm6.controls.hurt-end",1);
    nes_mod_set_function_hook_enabled("mm6.controls.arrival",1);
    nes_mod_set_function_hook_enabled("mm6.controls.buster",s_on);
    nes_mod_set_function_hook_enabled("mm6.controls.buster-entry",s_on);
    nes_mod_set_function_hook_enabled("mm6.retry.play",1);
    nes_mod_set_function_hook_enabled("mm6.controls.stage-loop",1);      /* (the retry window is there without the weapons too) */
}
static void enabled(int on) {s_on=on!=0;mm6_wname_enable(s_on);for(int i=0;i<2;i++)s_players[i].previous=s_players[i].pending=0;mm6_controls_refresh();}
/* 3E:CD52, the top of the stage loop (objects, sprites, scrolling, a frame's wait): with the wheel open only the wait. He may
 * be in a blink's dark half, or the last weapon's name over him: a few frames more, until he is seen and it is gone. MM6's other tasks (the scenery's moving colours) sleep on:
 * the NMI counts $25-$28 down, so they get the frame back. */
static uint8_t s_late;
static int stopped(void){return wheel_open() || mm6_retry_open();}            /* the action is to stand still */
static uint32_t s_stage_frame=0x80000000u;                    /* when the stage loop last came by */
static int stage_loop(uint16_t address){
    (void)address;
    if(cyc_mod_isolated())return 0;
    s_stage_frame=cyc_ring_frame;
    if(!stopped()){s_late=0;return 0;}
    s_astray=0;
    if(s_late<8 && (mm6_net_locked()?(R(0x3B7)&1)!=0:(mm6_wname_clear() || !mm6_view_player_drawn()))){s_late++;return 0;}   /* (online: only what both computers know) */
    for(int task=0;task<4;task++)if(task!=R(0x33) && R(0x21+task)==1)P(0x25+task,R(0x25+task)+1);
    CycModRegs r;cyc_mod_regs(&r);r.s=(uint8_t)(r.s-2);
    P(0x100+(uint8_t)(r.s+1),0x5F);P(0x100+(uint8_t)(r.s+2),0xCD);cyc_mod_set_regs(&r);s_held=1;mm6_retry_held();return 1;      /* on at CD60 */
}
/* No stage is played just now: the title, a select, the shop, a menu over the stage, a scene. (A room change holds the stage loop up for a moment.) */
static bool in_menu(void){
    return cyc_ring_frame-s_stage_frame>90 || mm6_weapons_menu_open() || mm6_options_open() || mm6_retry_open() || mm6_psel_is_open() || mm6_shop_is_open();
}
/* The turbo button (issue 147; no key or button until the player gives it one): B again and again in play (cyc_input_turbo), one press in a menu, where B
 * is BACK. Bass's buster fires by itself while B is down; with B let go in between he would walk and climb as he aims. */
static bool turbo(void *ctx,int player){(void)ctx;return !in_menu() && !(!player && mm6_bass_selected() && !R(0x699));}
#ifdef __SWITCH__
static void pads(void *ctx,const struct CycBindings *b,const struct CycInputFrame *in,struct CycInputState *st){(void)ctx;mm6_switch_pads_game(in_menu(),b,in,st);}
#endif
static void input(void *ctx,uint8_t buttons[2]) {
    (void)ctx;s_held=0;mm6_retry_input(buttons);
    if(!stopped())s_astray=0;
    else if(++s_astray>4){mm6_retry_drop();for(int i=0;i<2;i++){s_players[i].wheel&=0xC0;s_players[i].held=0;s_loop[i].free=0;}}     /* shut; it opens after the change */
    for(int i=0;i<2;i++){                                      /* the weapon wheel (mm6_wheel.c) */
        Controls *p=&s_players[i];
        const unsigned bits=(i && !mm6_coop_enabled()?0:nes_input_game_buttons(i+1))/CYC_GAME_E(1);
        if(!mm6_weapons_menu_open()){
            const int loop=(p->held>>4) || (s_loop[i].free && cyc_ring_frame-s_loop[i].at<=4);   /* not in a room change, nor with Rush out.. */
            mm6_wheel_play(i,&p->wheel,&p->held,bits,s_on && loop && safe_for(i) && !mm6_tanks_busy() && !mm6_retry_open());
            if(!safe_for(i))p->wheel&=0xF0;                   /* (else what he picked waits: a room change may come between) */
        }else if(i==mm6_coop_seat() && !(mm6_coop_enabled() && !mm6_coop_ready()) && s_on && !mm6_options_open())mm6_wheel_menu(i,&p->wheel,&p->held,bits);
        else p->wheel=p->held=0;
    }
    const int still=stopped();
    if(still && !s_astray)s_astray=1;                         /* until the stage loop comes by, in this frame as a rule */
    for(int i=0;i<2;i++){
        Controls *p=&s_players[i];
        unsigned game=i && !mm6_coop_enabled()?0:nes_input_game_buttons(i+1);
        const int menu=i==mm6_coop_seat() && !(mm6_coop_enabled() && !mm6_coop_ready());           /* co-op: the pause menu is its opener's */
        if(menu || !i){                                        /* (else player 1: the title, the stage select) */
            const unsigned lr=game&(CYC_GAME_L|CYC_GAME_R),now=lr&~p->previous;
            s_turn=now&&lr!=(CYC_GAME_L|CYC_GAME_R)?now&CYC_GAME_R?1:-1:0;
        }
        if(!i)s_random=0;
        if((game&CYC_GAME_X) && !(p->previous&CYC_GAME_X))s_random=1;     /* either player's: the select is both's (mm6_coop_input) */
        if(menu && mm6_options_game_input(&buttons[i])){mm6_weapons_menu_pane(3);buttons[i]|=0x20;}   /* the OPTIONS over the pause menu */
        unsigned held=game&(CYC_GAME_L|CYC_GAME_R),fresh=held&~p->previous,x=game&CYC_GAME_X,y=game&CYC_GAME_Y;
        unsigned slide=y && !(p->previous&CYC_GAME_Y);const unsigned xheld=p->previous&CYC_GAME_X;
        if(menu && mm6_weapons_menu_open() && !mm6_options_open()){    /* the pause menu: L1 / L2 the items, R1 the weapons */
            const int to=(fresh&CYC_GAME_L) || ((game&CYC_GAME_Z) && !p->tank_held)?1:fresh&CYC_GAME_R?2:0;
            if(to){mm6_weapons_menu_pane(to);buttons[i]|=0x20;}      /* NES Select, which its loops look at */
        }
        if(still){                                             /* the wheel is open: no other button does anything (the X buster stays as it is) */
            p->pending=p->tank=p->slide=0;p->previous=(uint8_t)(held|x|y);p->tank_held=(game&CYC_GAME_Z)?1:0;continue;
        }
        if(!s_on || !safe_for(i) || mm6_tanks_busy())p->pending=0;
        else if(fresh)p->pending=(uint8_t)(held==LR?LR:fresh);
        p->previous=(uint8_t)(held|x|y);
        if(!s_on || !safe_for(i) || mm6_tanks_busy())p->tank=0;
        else if((game&CYC_GAME_Z) && !p->tank_held)p->tank=1;
        p->tank_held=(game&CYC_GAME_Z)?1:0;
        if(!s_on || !safe_for(i))p->slide=0;
        else if(p->slide==1){p->slide=2;buttons[i]|=0x84;}           /* Down + A */
        else{
            if(slide && mm6_coop_read(i,0x94)==7 && (i || !mm6_zero_selected()))slide=0;   /* ([ZERO] his dash in the air) */
            p->slide=slide?(buttons[i]&0x80?1:2):0;
            if(p->slide==1)buttons[i]&=(uint8_t)~0x80u;
            else if(p->slide)buttons[i]|=0x84;
        }
        const int saber=!i && mm6_zero_selected();             /* [ZERO] his X button is the Z-Saber */
        if(saber && x && !xheld && safe_for(i))mm6_zero_slash();   /* (with the other extra buttons off too: it is half his weapons) */
        if(!s_on || saber)p->buster=BUSTER_IDLE;
        else if(x){
            if(p->buster>=BUSTER_RELEASED)p->buster=BUSTER_ON;
            else if(p->buster==BUSTER_IDLE && safe_for(i) && !(buttons[i]&0x40))p->buster=BUSTER_WANT;   /* not over B: with both held (or on one button) the weapon in hand goes first; the Pharaoh Shot's ball became a charged shot (issue 127) */
            if(p->buster==BUSTER_ON)buttons[i]|=0x40;           /* NES B */
        }
        else if(p->buster==BUSTER_WANT)p->buster=BUSTER_IDLE;
        else if(p->buster==BUSTER_ON){p->buster=BUSTER_RELEASED;buttons[i]&=(uint8_t)~0x40u;}   /* (B held as well: it is let go for this frame, or his charge never ended) */
        else if(p->buster==BUSTER_RELEASED)p->buster=BUSTER_IDLE;
    }
    mm6_menu_input(buttons);mm6_coop_input(buttons);
}
void mm6_title_power(void);   /* mm6_title.c: the title's game for this power-on */
static void power(void *ctx) {
    static int again;
    (void)ctx;mm6_files_power();
    /* a second start in one run (an online match, or the launcher after one): nothing of the game before stays, as from a
     * state without the modules' records; online both computers must begin alike */
    for(int i=0;again && i<nes_mod_savestate_hook_count();i++){
        NESModSavestateValidate ok=nes_mod_savestate_hook_validate_at(i);NESModSavestateSet set=nes_mod_savestate_hook_find_set(nes_mod_savestate_hook_id_at(i));
        if(set && (!ok || ok(NULL,0)))set(NULL,0);
    }
    if(again)mm6_stats_power();
    again=1;
    memset(s_players,0,sizeof s_players);memset(&s_rearm,0,sizeof s_rearm);s_buster_weapon=0;mm6_wheel_power();mm6_retry_power();mm6_coop_power();mm6_proto_power();mm6_bass_power();mm6_zero_power();mm6_adapt_power();mm6_wide_power();free(s_cart);s_cart=NULL;s_size=0;   /* no cartridge until it is copied below: an online match powers on twice */
    mm6_crossover_power();
    mm6_select_power();
    mm6_psel_power();
    mm6_title_power();
    s_size=cyc_mod_copy_cart_payload(NULL,0);
    if(s_size>=0x80000) {
        s_cart=malloc(s_size);
        if(s_cart && cyc_mod_copy_cart_payload(s_cart,s_size)!=s_size){free(s_cart);s_cart=NULL;}
    }
    if(!budget())fprintf(stderr,"[Mods] MM6 extra CPU budget is unavailable for this cartridge\n");
}
void mm6_host_power_again(void){power(NULL);}
uint32_t mm6_host_cart_hash(void){uint32_t h=2166136261u;for(size_t i=0;i<s_size;i++)h=(h^s_cart[i])*16777619u;return h;}
static void state_loaded(void *ctx){(void)ctx;budget();}
void mm6_title_frame(void);   /* mm6_title.c: START/A skips the copyright screen and CAPCOM logo */
void mm6_skip_frame(void);    /* mm6_skip.c: A held 3 s skips an ending */
void mm6_view_overlay_ice(void);   /* mm6_view.c: [MM10] the ice box on Wily 2's first page */
static void end(void *ctx) {
    (void)ctx;mm6_title_frame();mm6_psel_frame_end();mm6_skip_frame();mm6_wheel_show(!s_astray);mm6_retry_frame();mm6_view_overlay_ice();mm6_view_overlay_wheel(mm6_retry_paint(NULL,0) || mm6_wheel_paint(NULL,0,0,-1) || (mm6_weapons_menu_open() && mm6_wheel_marks()));if(!safe())S.pending=0;mm6_proto_end();if(!s_held){mm6_bass_end();mm6_adapt_end();}mm6_coop_end();if(!s_held)mm6_charge_end();mm6_menu_frame();
    if(s_rearm.go && !mm6_coop_enabled() && !R(0xF0) && R(0x3A0)==4)mm6_controls_rearm_put(0);      /* (before the arenas' intros, which keep his colours) */
    if(!s_held)mm6_crossover_frame(cyc_ring_frame);            /* (the stages' own clocks: colours, appearing blocks, layers) */
    mm6_jukebox_frame_end();mm6_music_frame();mm6_tanks_frame();mm6_shop_frame();mm6_options_frame_end();mm6_post_frame_end();mm6_wget_frame_end();mm6_select_frame_end();mm6_words_frame();mm6_stats_frame();mm6_save_room_frame();
    char fields[512],coop[2048],wide[256];mm6_proto_json(fields,sizeof fields);mm6_coop_json(coop,sizeof coop);mm6_wide_json(wide,sizeof wide);
    if(s_log)fprintf(s_log,"{\"frame\":%u,\"weapon\":%u,\"form\":%u,\"terrain\":%u,\"pose_kind\":%u,\"hurt\":%u,\"hp\":%u,\"boss\":%d,\"charge\":%u,\"held\":%u,\"cpu_lines\":%u,\"changes\":%llu,\"in_hand\":[%d,%d],\"tanks\":[%u,%u,%u],%s,%s,%s}\n",
        cyc_ring_frame,R(0x699),R(0x9b),R(0xa7),R(0x94),S.hurt,R(0x3e5),R(0x642)?R(0x3ed):-1,R(0x9e),S.previous,cyc_extra_scanlines(),(unsigned long long)S.changes,in_hand(0),in_hand(1),R(0x6A1),mm6_tanks_w(),mm6_tanks_m(),fields,coop,wide);
}
static bool option(void *ctx,const char *name,const char *value) {
    (void)ctx;
    if(mm6_net_locked() && strcmp(name,"--coop-view"))return false;
    mm6_net_note_option(name);
    if(!strcmp(name,"--mm6-coop-poke"))return mm6_coop_test_poke(value)!=0;
    if(!strcmp(name,"--coop-wait")){
        if(strcmp(value,"either") && strcmp(value,"both"))return false;
        mm6_coop_wait_set(!strcmp(value,"both"));return true;
    }
    if(!strcmp(name,"--coop-view")){
        int mode=!strcmp(value,"shared")?0:!strcmp(value,"split")?1:!strcmp(value,"player1")?2:!strcmp(value,"player2")?3:-1;
        if(mode<0 || !mm6_net_view_allowed(mode))return false;mm6_host_view_set(mode);return true;
    }
    if(!strcmp(name,"--coop") || !strcmp(name,"--coop-roster")) {
        if(!strcmp(name,"--coop")) {
            if(strcmp(value,"on") && strcmp(value,"off"))return false;
            s_coop=!strcmp(value,"on");
        }else{
            if(strcmp(value,"megaman-protoman") && strcmp(value,"protoman-megaman"))return false;
            s_roster=!strcmp(value,"protoman-megaman");
        }
        if(!mm6_proto_set(s_proto_on || s_coop,s_proto_mode,s_proto_start))return false;
        mm6_coop_set(s_coop,s_roster);budget();mm6_controls_refresh();return true;
    }
    if(!strcmp(name,"--mm6-controls-log")){if(s_log)fclose(s_log);s_log=fopen(value,"w");return s_log!=NULL;}
    {const int files=mm6_files_option(name,value);if(files>=0)return files!=0;}   /* where the games are */
    if(!strcmp(name,"--progress-file"))return mm6_save_set_path(value);
    if(!strcmp(name,"--mm2-stage"))return mm6_crossover_set_stage(value);
    if(!strcmp(name,"--mm2-dump"))return mm6_crossover_set_dump(value);
    if(!strcmp(name,"--mm2-checkpoint"))return mm6_crossover_set_checkpoint(value);
    if(!strcmp(name,"--world-audit"))return mm6_world_audit_file(value)!=0;
    if(!strcmp(name,"--sprite-audit"))return mm6_sprites_audit_file(value)!=0;
    if(!strcmp(name,"--wide")){
        if(strcmp(value,"on") && strcmp(value,"off"))return false;
        s_wide=!strcmp(value,"on");mm6_view_wide(s_wide,s_aspect);return true;
    }
    if(!strcmp(name,"--aspect")){
        if(strcmp(value,"fit") && strcmp(value,"stock") && strcmp(value,"16-9") && strcmp(value,"21-9") && strcmp(value,"32-9"))return false;
        snprintf(s_aspect,sizeof s_aspect,"%s",value);mm6_view_wide(s_wide,s_aspect);return true;
    }
    if(!strcmp(name,"--no-flicker")){
        if(strcmp(value,"on") && strcmp(value,"off"))return false;
        s_flicker=!strcmp(value,"on");mm6_view_no_flicker(s_flicker);return true;
    }
    if(!strcmp(name,"--slowdown-reduction")){
        if(strcmp(value,"on") && strcmp(value,"off"))return false;
        s_lines=!strcmp(value,"on")?262:0;budget();return true;
    }
    if(!strcmp(name,"--protoman")) {
        if(strcmp(value,"on") && strcmp(value,"off"))return false;
        s_proto_on=!strcmp(value,"on");return mm6_proto_set(s_proto_on || s_coop,s_proto_mode,s_proto_start);
    }
    if(!strcmp(name,"--proto-mode") || !strcmp(name,"--proto-start")) {
        if(strcmp(value,"megaman") && strcmp(value,"protoman"))return false;
        if(!strcmp(name,"--proto-mode"))s_proto_mode=!strcmp(value,"protoman");else s_proto_start=!strcmp(value,"protoman");
        return mm6_proto_set(s_proto_on || s_coop,s_proto_mode,s_proto_start);
    }
    if(strcmp(name,"--weapon-cycle") || (strcmp(value,"on") && strcmp(value,"off")))return false;
    enabled(!strcmp(value,"on"));return true;
}
static int get(uint8_t *out,int capacity) {
    if(capacity<sizeof s_players)return -1;
    for(int i=0;i<2;i++){memcpy(s_players[i].magic,"M6W4",4);s_players[i].on=(uint8_t)s_on;}
    memcpy(out,s_players,sizeof s_players);return sizeof s_players;
}
static int valid(const uint8_t *in,int len) {
    if(!len)return !s_on;
    int old=len==2*CONTROLS_V3;
    if(!in || (len!=sizeof s_players && !old))return 0;
    Controls p[2];memset(p,0,sizeof p);
    for(int i=0;i<2;i++)memcpy(&p[i],in+i*(old?CONTROLS_V3:(int)sizeof(Controls)),old?CONTROLS_V3:sizeof(Controls));
    for(int i=0;i<2;i++)if(memcmp(p[i].magic,old?"M6W3":"M6W4",4) || p[i].on!=s_on || p[i].previous>15 || p[i].slide>2 || p[i].pending>3 ||
        p[i].hurt>1 || p[i].buster>BUSTER_RESTORE || p[i].tank>1 || p[i].tank_held>1)return 0;
    return 1;
}
static int set(const uint8_t *in,int len) {
    if(!valid(in,len))return 0;
    memset(s_players,0,sizeof s_players);s_astray=0;
    int old=len==2*CONTROLS_V3;
    for(int i=0;i<2 && len;i++)memcpy(&s_players[i],in+i*(old?CONTROLS_V3:(int)sizeof(Controls)),old?CONTROLS_V3:sizeof(Controls));
    return 1;
}
static void reset(void){if(mm6_net_locked())return;enabled(0);s_coop=0;mm6_coop_set(0,s_roster);mm6_coop_wait_set(0);s_proto_on=0;mm6_proto_set(0,s_proto_mode,s_proto_start);s_flicker=0;mm6_view_no_flicker(0);s_lines=0;budget();s_wide=0;mm6_view_wide(0,s_aspect);}
static void activate(void){enabled(1);}
static void no_flicker(void){if(mm6_net_locked())return;s_flicker=1;mm6_view_no_flicker(1);}
static int option_value(const char *package,const char *feature,const char *key,const char *wanted,const char *fallback){
    char value[32];if(!nes_mod_option_value(package,feature,key,value,sizeof value))snprintf(value,sizeof value,"%s",fallback);return !strcmp(value,wanted);
}
static void proto_activate(void){
    if(mm6_net_locked())return;
    const char *id="mega-man-6-usa.character.protoman";
    s_proto_on=1;s_proto_mode=option_value(id,"protoman","mode","protoman","protoman");
    s_proto_start=option_value(id,"protoman","start","protoman","protoman");
    mm6_proto_set(1,s_proto_mode,s_proto_start);
}
static void coop_activate(void){
    if(mm6_net_locked())return;const char *id="mega-man-6-usa.coop";
    s_coop=1;s_roster=option_value(id,"coop","player-one","protoman","megaman");
    mm6_coop_wait_set(option_value(id,"coop","wait-for-both","both","either"));
    mm6_proto_set(1,s_proto_mode,s_proto_start);mm6_coop_set(1,s_roster);
    int view=option_value(id,"coop","coop-view","split","shared")?1:option_value(id,"coop","coop-view","p1","shared")?2:option_value(id,"coop","coop-view","p2","shared")?3:0;
    mm6_host_view_set(view);budget();mm6_controls_refresh();
}
/* Mega Man 6's projection on the engine's Widescreen mod (cyc_widescreen.h). */
static void engine_widescreen(void *ctx,bool on,const char *aspect){
    (void)ctx;if(mm6_net_locked())return;
    if(!on){s_wide=0;mm6_view_wide(0,s_aspect);return;}
    snprintf(s_aspect,sizeof s_aspect,"%s",aspect?aspect:"fit");s_wide=1;mm6_view_wide(1,s_aspect);
}
static const CycWidescreen s_engine_widescreen={engine_widescreen,NULL};
static void slowdown_activate(void){if(mm6_net_locked())return;s_lines=262;budget();}
Mm6Settings mm6_host_settings(void){
    Mm6Settings c={s_coop,mm6_coop_independent(),s_roster,s_proto_on,s_proto_mode,s_proto_start,s_on,s_wide,s_flicker,(int)s_lines,mm6_coop_wait_both()};return c;
}
int mm6_host_apply_settings(Mm6Settings c,int seat){
    int view=s_view_preference;const char *layout=c.independent?(view?view==1?"split":view==2?"player1":"player2":seat==1?"player2":"player1"):"shared";
    return option(NULL,"--coop",c.coop?"on":"off") && option(NULL,"--coop-roster",c.roster?"protoman-megaman":"megaman-protoman") &&
        option(NULL,"--coop-view",layout) && option(NULL,"--coop-wait",c.wait?"both":"either") && option(NULL,"--protoman",c.proto?"on":"off") &&
        option(NULL,"--proto-mode",c.mode?"protoman":"megaman") && option(NULL,"--proto-start",c.start?"protoman":"megaman") &&
        option(NULL,"--weapon-cycle",c.weapons?"on":"off") && option(NULL,"--wide",c.wide?"on":"off") &&
        option(NULL,"--no-flicker",c.flicker?"on":"off") && option(NULL,"--slowdown-reduction",c.lines?"on":"off");
}
NES_MOD_CONSTRUCTOR(register_mm6_controls) {
    mm6_proto_register();
    mm6_bass_register();
    mm6_zero_register();
    mm6_adapt_register();
    mm6_coop_register();
    mm6_wide_register();
    mm6_crossover_register();
    mm6_select_register();
    mm6_retry_register();                                                 /* (its look at 924D before those that may take it) */
    MM6_KEEP("host.held",s_held);MM6_KEEP("host.astray",s_astray);MM6_KEEP("host.late",s_late);
    nes_mod_register_function_entry_plugin("mm6.player.inventory",0x924d,dispatch);
    nes_mod_register_function_entry_plugin("mm6.controls.hurt",0x84b0,hurt_begin);
    nes_mod_register_function_entry_plugin("mm6.controls.hurt-end",0x851a,hurt_end);
    nes_mod_register_function_entry_plugin("mm6.controls.arrival",0x802d,hurt_end);
    nes_mod_register_function_entry_plugin("mm6.controls.buster",0x856a,buster_fire);
    nes_mod_register_function_entry_plugin("mm6.controls.buster-entry",0x862c,buster_entry);
    nes_mod_register_function_entry_plugin("mm6.controls.slide-ladder",0x8839,slide_ladder);
    nes_mod_register_function_entry_plugin("mm6.controls.stage-loop",0xcd52,stage_loop);
    nes_mod_register_savestate_hook("mm6.controls",get,set);nes_mod_register_savestate_validator("mm6.controls",valid);
    nes_mod_register_reset_callback(reset);nes_mod_register_activation_plugin("mega-man-6-usa.weapons",activate);
    nes_mod_register_activation_plugin("mega-man-6-usa.noflicker",no_flicker);
    nes_mod_register_activation_plugin("mm6.protoman",proto_activate);nes_mod_register_activation_plugin("mm6.coop",coop_activate);
    cyc_widescreen_register(&s_engine_widescreen);nes_mod_register_activation_plugin("mm6.slowdown",slowdown_activate);
}
static void tcp_state(int id,const char *line){
    char view[16];if(cyc_tcp_str(line,"view",view,sizeof view)){
        int mode=!strcmp(view,"shared")?0:!strcmp(view,"split")?1:!strcmp(view,"player1")?2:!strcmp(view,"player2")?3:-1;
        if(mode<0 || !mm6_coop_enabled() || !mm6_net_view_allowed(mode)){cyc_tcp_err(id,"view needs active co-op and an allowed shared|split|player1|player2 layout");return;}
        mm6_host_view_set(mode);
    }
    char fields[2048];int n=snprintf(fields,sizeof fields,"\"view\":%d,",mm6_coop_view_mode());
    mm6_coop_json(fields+n,sizeof fields-n);cyc_tcp_ok(id,fields);
}
static void tcp_crossover(int id,const char *line){(void)line;char f[768];int n=mm6_crossover_json(f,sizeof f);
    f[n++]=',';mm6_select_json(f+n,sizeof f-(unsigned long)n);cyc_tcp_ok(id,f);}
/* A bug report (cyc_bug_report.h): where the player is. */
static void report_info(void *ctx,FILE *f){
    (void)ctx;static const char *const who[MM6_CHARS]={"Mega Man","Proto Man","Bass","Zero"};
    char stage[64],json[2048];const int c=mm6_char_who();
    mm6_stats_where(stage,sizeof stage);
    fprintf(f,"Stage (the last one chosen): %s, screen %u, player x %u y %u, state %u\n",stage,cyc_mod_peek(0x46F),cyc_mod_peek(0x486),cyc_mod_peek(0x4CB),cyc_mod_peek(0x94));
    fprintf(f,"Character: %s, energy %u of 28, crossover weapon %d (0: buster or MM6's own)\n",c>=0&&c<MM6_CHARS?who[c]:"?",cyc_mod_peek(0x3E5)>27?0u:cyc_mod_peek(0x3E5)+1u,mm6_weapons_selected());
    fprintf(f,"Cheats: infinite health %s, infinite ammo %s, infinite lives %s, infinite screws %s, one-hit enemies %s, one-hit bosses %s, moon jump %s\n",mm6_save_cheat(MM6_CHEAT_HEALTH,-1)?"on":"off",mm6_save_cheat(MM6_CHEAT_AMMO,-1)?"on":"off",
        mm6_save_cheat(MM6_CHEAT_LIVES,-1)?"on":"off",mm6_save_cheat(MM6_CHEAT_SCREWS,-1)?"on":"off",
        mm6_save_cheat(MM6_CHEAT_ENEMIES,-1)?"on":"off",mm6_save_cheat(MM6_CHEAT_BOSSES,-1)?"on":"off",mm6_save_cheat(MM6_CHEAT_JUMP,-1)?"on":"off");
    fprintf(f,"Mega Man 2's version: %s\n",mm6_crossover_mm2_mode()?"difficult":"normal");
    mm6_crossover_json(json,sizeof json);fprintf(f,"Crossover: %s\n",json);
    mm6_select_json(json,sizeof json);fprintf(f,"Select: %s\n",json);
    if(mm6_coop_enabled()){mm6_coop_json(json,sizeof json);fprintf(f,"Co-op: view %d, %s\n",mm6_coop_view_mode(),json);}
}
static void tcp(void *ctx){(void)ctx;cyc_tcp_register("mm6_state","MM6 co-op state and local view selection",tcp_state);
    cyc_tcp_register("mm6_crossover","Expanded cartridge size and Mega Man 2 data presence",tcp_crossover);}
#ifdef CYC_WITH_RECOMP_UI
static int menu_get(void *ctx,const RecompRuntimeUiItem *item,int *out){
    (void)ctx;if(!strcmp(item->key,"mm6.coop_wait")){*out=mm6_coop_wait_both();return 1;}
    if(!strcmp(item->key,"mm6.update_check")){*out=mm6_update_check_setting(-1);return 1;}
    if(strcmp(item->key,"mm6.coop_view"))return 0;*out=mm6_coop_view_mode();return 1;
}
static int menu_set(void *ctx,const RecompRuntimeUiItem *item,int value){
    (void)ctx;if(!strcmp(item->key,"mm6.coop_wait")){
        if(!mm6_coop_enabled() || mm6_net_locked() || value<0 || value>1)return 0;
        mm6_coop_wait_set(value);return 1;
    }
    if(!strcmp(item->key,"mm6.update_check")){if(value<0 || value>1)return 0;mm6_update_check_setting(value);return 1;}
    if(strcmp(item->key,"mm6.coop_view") || !mm6_coop_enabled() || value<0 || value>3 || !mm6_net_view_allowed(value))return 0;
    mm6_host_view_set(value);return mm6_coop_view_mode()==value;
}
static int menu_enabled(void *ctx,const RecompRuntimeUiItem *item){
    (void)ctx;if(!strcmp(item->key,"mm6.coop_wait"))return mm6_coop_enabled() && !mm6_net_locked();
    if(!strcmp(item->key,"mm6.update_check"))return 1;
    return !strcmp(item->key,"mm6.coop_view") && mm6_coop_enabled() && (!mm6_net_locked() || mm6_coop_independent());
}
static bool menu_netplay_allowed(void *ctx,const RecompRuntimeUiItem *item,int value){
    (void)ctx;return item && !strcmp(item->key,"mm6.coop_view") && value>=1 && value<=3 && mm6_coop_enabled() && mm6_coop_independent();
}
static const char *const view_choices[]={"Shared screen","Split screen","Player one","Player two"};
static const char *const wait_choices[]={"Either player can lead","Wait for both players"};
static const RecompRuntimeUiItem menu_items[]={
    {.key="mm6.coop_view",.section="Display",.label="Two-player view",
     .description="Choose a shared screen, split screen, or either player.",
     .type=RECOMP_RUNTIME_UI_CHOICE,.minimum=0,.maximum=3,.step=1,.choices=view_choices,.choice_count=4},
    {.key="mm6.coop_wait",.section="Gameplay",.label="Room transitions",
     .description="Choose whether either player can lead or both must approach an exit.",
     .type=RECOMP_RUNTIME_UI_CHOICE,.minimum=0,.maximum=1,.step=1,.choices=wait_choices,.choice_count=2},
    {.key="mm6.update_check",.section="System",.label="Check for updates",
     .description="When the game starts, look for a newer version. Nothing is downloaded before you say so.",
     .type=RECOMP_RUNTIME_UI_BOOL,.minimum=0,.maximum=1,.step=1}
};
static const RecompRuntimeUiCallbacks menu_callbacks={.get_value=menu_get,.set_value=menu_set,.is_enabled=menu_enabled};
#endif
/* (a window's start: config.ini is read, the launcher comes next) */
static const char *find_rom(void *ctx,const char *given) { if(!cyc_mod_headless())mm6_update_begin();return mm6_files_find(ctx,given); }
static bool straight_in(void *ctx) { (void)ctx;return mm6_selfupdate_again()!=0; }
static void load_setting(void *ctx,const char *key,const char *value) { mm6_files_load_setting(ctx,key,value); mm6_update_load_setting(key,value); }
static void save_settings(void *ctx,FILE *f) { mm6_files_save_settings(ctx,f); mm6_update_save_settings(f); }
const CycHostExtras *cyc_host_extras(void) {
    mm6_selfupdate_start();   /* (called once, before anything reads the program's files) */
#ifdef __SWITCH__   /* (buttons go by what is on them there: mm6_switch_pads.c) */
#define PAD_TOP "x"
#define PAD_RIGHT "a"
#else
#define PAD_TOP "y"
#define PAD_RIGHT "b"
#endif
    static const CycInputProfile profile={.id="megaman-weapons-1",.game_label={"Previous weapon (L)","Next weapon (R)","Mega Buster (X)","Slide (Y)","Use tank (Z)",
            "Favorite up","Favorite up right","Favorite right","Favorite down right","Favorite down","Favorite down left","Favorite left","Favorite up left","Favorite tool","Mega Buster in hand","Turbo fire"},   /* mm6_wheel.c */
        .game_key={"a","s","c","v","f","1","2","3","4","5","6","7","8","9","0"},.game_pad={"leftshoulder","rightshoulder",PAD_TOP,PAD_RIGHT,"lefttrigger+",[13]="leftstick",[14]="rightstick"},.stick_first=5,.tap=3u<<13,.tap_pad=0x20,.turbo=15,.turbo_pad=0x40,.shortcut_pad={"none","leftstick+rightstick",NULL,NULL,NULL,NULL,NULL},.shortcut_key={[CYC_SC_QUICK_SAVE]="F5",[CYC_SC_QUICK_LOAD]="F6"},.touch_label={"L","R","BUSTER","SLIDE",NULL}};
    static const CycHostOption options[]={{"--weapon-cycle",true,"on|off: L/R cycle every owned weapon, L + R is the Mega Buster, X fires the Mega Buster, Y slides"},
        {"--mm6-controls-log",true,"FILE: native equipment state for QA"},
        {"--protoman",true,"on|off: development solo character and swapping"},
        {"--proto-mode",true,"protoman|megaman: character traits or reskin"},
        {"--proto-start",true,"protoman|megaman: starting character"},
        {"--coop",true,"on|off: development native coroutine controls prototype"},
        {"--coop-roster",true,"megaman-protoman|protoman-megaman: development roster"},
        {"--coop-wait",true,"either|both: room exit admission policy"},
        {"--no-flicker",true,"on|off: complete native sprite presentation"},
        {"--slowdown-reduction",true,"on|off: extra native CPU time to reduce slowdown"},
        {"--mm2-rom",true,"FILE: Mega Man 2 (USA) for the crossover banks"},
        {"--mm1-rom",true,"FILE: Mega Man (USA) for the crossover banks and the stage select"},
        {"--mm3-rom",true,"FILE: Mega Man 3 (USA) for the crossover banks"},
        {"--mm4-rom",true,"FILE: Mega Man 4 (USA) (Rev 1 or Rev 0) for the crossover banks"},
        {"--mm5-rom",true,"FILE: Mega Man 5 (USA) for the crossover banks and the stage select"},
        {"--mm7-dir",true,"DIR: the fan game Rockman 7 FC (version final2), its .zip or its files, in any folders inside DIR; needed to play"},
        {"--mm9-dir",true,"DIR: unpacked Mega Man 9 (WiiWare) files with the DLC, in any folders inside DIR; needed to play"},
        {"--mm10-dir",true,"DIR: unpacked Mega Man 10 (WiiWare) files, as --mm9-dir; needed to play"},
        {"--mm-rom-dir",true,"DIR: find the Mega Man 1-6 (USA) ROMs in DIR by their contents (default: roms beside the program)"},
        {"--rockman-dir",true,"DIR: the Japanese Mega Man 1-6 ROMs, for the Japanese texts and names; optional (default: rockman beside the program, and the folder of the USA ones)"},
        {"--progress-file",true,"FILE: crossover progress save (headless runs save only with this)"},
        {"--mm2-dump",true,"FILE: QA, write the patched PRG (holds ROM data; keep local)"},
        {"--mm2-checkpoint",true,"FRAME:PAGE: QA, respawn page after the next death"},
        {"--mm2-stage",true,"NAME: test a crossover stage in the Blizzard Man slot (MM2 heat..crash, MM3 needle..shadow, MM4 bright..skull, MM5 gravity..crystal, MM1 cut ice bomb fire elec guts, MM2 Wily wily1..wily6, MM9 concrete)"},
        {"--world-audit",true,"FILE: native horizontal terrain conformance for QA"},
        {"--sprite-audit",true,"FILE: the wide / no-flicker sprites against the console's for QA"},
        {"--wide",true,"on|off: development authored horizontal terrain"},
        {"--aspect",true,"fit|stock|16-9|21-9|32-9: development terrain aspect"},
        {"--coop-view",true,"shared|split|player1|player2: local co-op presentation"},
        {"--mm6-coop-poke",true,"FRAME:SEAT:HEX_ADDRESS:HEX_VALUE: personal QA prerequisite"}};
    static const CycHostExtras extras={.state_name="mega-man-nes-remix",
#ifdef __SWITCH__
        .pads=pads,
#endif
        .power_on=power,.input=input,.turbo=turbo,.frame_end=end,.audio_mix=audio_mix,.state_loaded=state_loaded,.option=option,.tcp_setup=tcp,.report_info=report_info,.find_rom=find_rom,.straight_in=straight_in,.files_ready=mm6_files_ready,.load_setting=load_setting,.save_settings=save_settings,
        .options=options,.option_count=sizeof options/sizeof *options,.input_profile=&profile,
#ifdef CYC_WITH_RECOMP_UI
        .menu_items=menu_items,.menu_item_count=sizeof menu_items/sizeof *menu_items,.menu_callbacks=&menu_callbacks,.game_files=&mm6_files_list,.update_check=&mm6_update_check,.post_bug_report=mm6_bug_post,
#ifdef CYC_HOST_EXTRAS_HAS_NETPLAY_VALUE_POLICY
        .menu_netplay_value_allowed=menu_netplay_allowed,
#endif
#endif
    };
    return &extras;
}
/* (in every save state: mm6_keep.h) */
NES_MOD_CONSTRUCTOR(keep_mm6_host)
{
    MM6_KEEP("host.buster-weapon", s_buster_weapon);
    MM6_KEEP("host.rearm", s_rearm);
}
