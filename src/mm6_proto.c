/* Keep MM6's coroutine, native charge, slide and adapter mechanisms intact.
 * [PM] In the Remix Proto Man is always there: PLAYER SELECT chooses him (mm6_psel.c, mm6_char.c,
 * mm6_select.c), so solo play follows mm6_char_proto() and Select no longer swaps during a stage. */
#include "mm6_enemies9x.h"   /* mm6_en7x_seized */
#include "mm6_adapt.h"
#include "mm6_turn.h"
#include "mm6_wpose.h"
#include "mm6_wpose7.h"
#include "mm6_wget.h"
#include "mm6_music9.h"
#include "mm6_crossover.h"
#include "mm6_weapons.h"
#include <stdlib.h>
#define PM_LOG(...) do { if (getenv("MM6_PROTO_DEBUG")) fprintf(stderr, "[proto] frame %u: ", (unsigned)cyc_ring_frame), fprintf(stderr, __VA_ARGS__); } while (0)
#include "mm6_proto.h"
#include "mm6_coop.h"
#include "mm6_char.h"
#include "mm6_bass.h"
#include "mm6_keep.h"
#include "mm6_enemies9x.h"
#include "mm6_shop.h"
#include "mm6_zero.h"
#include "mm6_proto_sheet.h"
#include "mm6_net.h"
#ifdef NESRECOMP_NET
#include "nes_netplay_identity.h"
#endif
#include "cyc_mod.h"
#include "cyc_ring.h"
#include "mod_runtime.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <string.h>
#define R(a) cyc_mod_peek((uint16_t)(a))
#define P(a,v) cyc_mod_poke((uint16_t)(a),(uint8_t)(v))
typedef struct {uint16_t x;uint8_t y,right;} Reflection;
typedef struct {
    char magic[4];
    uint8_t enabled,mode,selected,teleport,saved_inv,saved_phase,saved_timer,native_animation;
    uint8_t reflected[3],pending[3],muzzle[3];
    Reflection reflection[3];
    uint64_t switches,limited,blocks,reflections,damage_events;
    uint8_t last_enemy,last_damage;
    uint8_t was_ready;   /* [PM] the player object was READY last frame (the whistle) */
} ProtoState;
_Static_assert(sizeof(ProtoState)==88,"[PM] was_ready must fit the old padding: savestates keep their size");
static ProtoState s_players[2];
#define S (s_players[mm6_coop_seat()])
static CycProtoAtlas s_atlas;
static int s_loaded,s_on,s_mode=1,s_start=1;
int mm6_proto_source_hash(uint8_t out[32]) {
#ifdef NESRECOMP_NET
    /* Native adapter armor/wings are part of the separately hashed cartridge.
     * Include the source art and exact cropped-head policy in this identity. */
    static const char adapter[]="MM6 adapter head v1: IDLE0 rows8..19; mask dx[-8,8] dy[-13,-1]; native armor,wings,punches,exhaust";
    uint8_t sources[96];nes_sha256(MM6_PROTO_PNG,sizeof MM6_PROTO_PNG,sources);
    nes_sha256(MM6_PROTO_JUMP_PNG,sizeof MM6_PROTO_JUMP_PNG,sources+32);
    nes_sha256(adapter,sizeof adapter-1,sources+64);nes_sha256(sources,sizeof sources,out);return 1;
#else
    (void)out;return 0;
#endif
}
int mm6_proto_enabled(void) {return s_on;}
/* [PM] MM9's Hero / Superhero, its special stage are Mega Man's (MM9 forces character 0; in its Endless Attack too: here everyone runs, the user's choice) */
#define mega_only mm6_proto_mega_only
int mega_only(void) {
    int k=mm6_crossover_current();
    if(k<0)return 0;
    if(k==MM6X_SPEC9)return 1;
    return mm6x_is_mm9(k) && mm6_crossover_mm9_mode()!=0;
}
int mm6_proto_selected(void) {int character=mm6_coop_character();return s_on && (character>=0?character:mm6_char_proto() && !mega_only());}   /* [PM] */
int mm6_proto_swapping(void) {return s_on && !mm6_coop_enabled() && S.teleport;}
const CycProtoAtlas *mm6_proto_atlas(void) {return s_loaded?&s_atlas:NULL;}
void mm6_proto_animation(int animation) {S.native_animation=(uint8_t)animation;}
/* 5 lands, 6 leaves, $66 the beam (3F:E0BF, E02B, E05B, 3E:DFCC) */
int mm6_proto_beaming(void) {return S.native_animation==5?2:S.native_animation==6 || S.native_animation==0x66;}
/* The beam is in the player's own two colours ($0372/3), and those are Mega Man's: Proto Man and Bass come and go in theirs
 * (issue 23), MM10's: the suit's trim, and grey. In the console's palette, so that it holds with every way of drawing. A weapon's
 * colours stay, as in MM10. Nothing to remember: with the buster only this code makes these pairs. */
static const uint8_t mega[2]={0x2C,0x11},own[3][2]={{0x10,0x16},{0x00,0x27},{0x28,0x16}};   /* [ZERO] yellow and red */
static int guest(void) {return mm6_zero_selected()?2:mm6_bass_selected();}
/* Two players: the picture alone (mm6_view.c), a console colour of the beam for this character */
int mm6_proto_beam_color(int proto,int index,int value) {return proto && (index==2 || index==3) && value==mega[index-2]?own[0][index-2]:value;}
/* What he can pick up is in the player's colours too (issue 27), as in MM10, whose items have none of their own. The picture alone
 * (mm6_sprites.c); c: the row an item has, Mega Man's. By colour, not by place: a full charge turns the row round. Bass's light colour is
 * the orange, his dark one the grey: the other way round than in his beam, whose colours the row has while he comes in. 0: the row's will
 * do (a weapon's colours stay). */
int mm6_proto_item_colors(uint8_t c[4]) {
    static const uint8_t mine[3][2]={{0x10,0x16},{0x27,0x00},{0x28,0x16}};
    if(mm6_coop_enabled() || !mm6_bass_guest() || R(0x699))return 0;
    const uint8_t *from=mega,*to=mine[guest()];
    for(int pair=0;pair<2;pair++,from=own[guest()]){
        int light=0,dark=0;for(int i=1;i<4;i++){if(c[i]==from[0])light=i;if(c[i]==from[1])dark=i;}
        if(light && dark){c[light]=to[0];c[dark]=to[1];return 1;}
    }
    return 0;
}
/* His charged shots are Mega Man 9's (reported 2027-01-02): sprite set $100, motion 0 the ball of a half charge, motion 2 the full one,
 * grey and red twice, then white, 4 frames each. The set has no colours: they are his own (set $5C: 2 grey, 3 red, 6 white, 7 skin). They are the picture's: MM6's shot (types $0A, $0B in slots 1-3) is not drawn
 * then (mm6x_sprite_rule, sprite_at). Without the MM9 files, and with two players, it stays. */
enum { SHOTS = 0x100, SHOT_COLORS = 0x5C, SHOT_MID = 10, SHOT_FULL = 11 };
typedef struct { uint8_t type[3], right[3], frame[3]; int16_t x[3], y[3]; } Shots;
static struct { uint8_t type[3], t[3]; Shots made, shown; } s_shots;
NES_MOD_CONSTRUCTOR(keep_proto_shots) { MM6_KEEP("proto.shots", s_shots); }
static const uint8_t *shot_colors(void) {                       /* a set's palette follows its tiles */
    uint32_t n;const uint8_t *f=mm6_en9x_part(1,SHOTS,&n)?mm6_en9x_part(1,SHOT_COLORS,&n):NULL;if(!f || n<20)return NULL;
    const uint32_t at=20+(uint32_t)(f[4]<<8|f[5])*8u;
    return at+32<=n?f+at:NULL;
}
static int own_shot(int slot) {
    const int type=slot>=1 && slot<=3?R(0x3a0+slot):0;
    return (type==SHOT_MID || type==SHOT_FULL) && s_mode && !mm6_coop_enabled() && mm6_proto_selected() && !S.reflected[slot-1] && shot_colors()?type:0;
}
int mm6_proto_shot_hides(int slot,int shown) {return shown?slot>=1 && slot<=3 && s_shots.shown.type[slot-1]:own_shot(slot);}
void mm6_proto_shots_build(void) {
    if(cyc_mod_isolated())return;
    memset(&s_shots.made,0,sizeof s_shots.made);
    for(int i=0;i<3;i++){
        const int slot=i+1,type=own_shot(slot);
        s_shots.t[i]=type && s_shots.type[i]==type?(uint8_t)((s_shots.t[i]+1)%12):0;s_shots.type[i]=(uint8_t)type;
        if(!type)continue;
        s_shots.made.type[i]=(uint8_t)type;s_shots.made.right[i]=!((int8_t)R(0x5c8+slot)<0);
        s_shots.made.frame[i]=(uint8_t)mm6_shop_motion_frame(SHOTS,type==SHOT_FULL?2:0,s_shots.t[i]);
        s_shots.made.x[i]=(int16_t)((R(0x46f+slot)<<8|R(0x486+slot))-(R(0x57)<<8|R(0x56)));s_shots.made.y[i]=(int16_t)R(0x4cb+slot);
    }
}
void mm6_proto_shots_latch(void) {s_shots.shown=s_shots.made;}
int mm6_proto_shots(void) {return s_shots.shown.type[0] || s_shots.shown.type[1] || s_shots.shown.type[2];}
typedef struct {uint32_t *out;int width,origin,x,right;const uint8_t *colors;} ShotCanvas;
static void shot_dot(void *ctx,int x,int y,int c) {              /* (the set's pictures look left) */
    const ShotCanvas *v=ctx;const unsigned w=(unsigned)(v->colors[2*c]<<8|v->colors[2*c+1]);
    mm6_view_dot(v->out,v->width,v->origin,v->right?2*v->x-1-x:x,y,0xFF000000u|(w>>11)*255/31<<16|(w>>6&31)*255/31<<8|(w>>1&31)*255/31);
}
void mm6_proto_shots_draw(uint32_t *out,int width,int origin) {
    const uint8_t *colors=mm6_proto_shots()?shot_colors():NULL;if(!colors)return;
    for(int i=0;i<3;i++)if(s_shots.shown.type[i]){
        ShotCanvas v={out,width,origin,s_shots.shown.x[i],s_shots.shown.right[i],colors};
        mm6_bass_plot(SHOTS,s_shots.shown.frame[i],v.x,s_shots.shown.y[i],shot_dot,&v);
    }
}
static void beam_colors(void) {
    if(cyc_mod_isolated() || mm6_coop_enabled() || !mm6_bass_guest() || R(0x699))return;
    const uint8_t *mine=own[guest()],type=R(0x3a0);
    const int beam=type==3 || (type==4 && mm6_proto_beaming());
    if(!beam && type!=4)return;
    const uint8_t *from=beam?mega:mine,*to=beam?mine:mega;
    if(R(0x372)!=from[0] || R(0x373)!=from[1])return;
    P(0x372,to[0]);P(0x373,to[1]);P(0x46,1);
}
void mm6_proto_clone_animation(int from,int to) {
    if(from>=0 && from<2 && to>=0 && to<2)s_players[to].native_animation=s_players[from].native_animation;
}
static int safe(void) {
    return R(0x3a0)==4 && R(0x3e5)<28 && !mm6_controls_hurt() &&
        !(R(0x3b7)&2) && R(0x94)!=3 && !R(0x47) && !R(0x60);
}
int mm6_proto_dispatch(void) {
    if(!s_on || mm6_coop_enabled() || cyc_mod_isolated())return 0;
    if(!S.teleport && 0 && (R(0x42)&32) && safe()) {   /* [PM] no swap in a stage: the stage select chooses */
        S.teleport=1;S.switches++;S.saved_inv=R(0xa2);
        S.saved_phase=R(0x510);S.saved_timer=R(0x555);
        P(0x555,255);
        P(0x9e,0);P(0xa5,255);P(0x22,0);P(0xdc,0x24);
        mm6_controls_restore_palette();
    }
    if(S.teleport) {P(0xa2,2);return 1;}
    return 0;
}
static int actor(uint16_t address) {
    (void)address;
    if(!S.teleport || !s_on || cyc_mod_isolated())return 0;
    CycModRegs r;cyc_mod_regs(&r);
    /* Skip this invocation of actor0's saved continuation. The native loop
     * still restores its stack/banks and advances all other actors once. */
    return r.x==0 && R(0x8f)==0 && R(0x08)==R(0x42a) && R(0x09)==R(0x413);
}
/* [PM] MM9's buster budget for Proto Man (r13-$782C): normal and mid shots weigh 3, the full
 * shot 6, against 6: two small shots at once, a full shot only when none is out (and nothing
 * else while it is). MM6's own retry then fires it as soon as there is room. */
static int shot_weight(int type) {return type==9 || type==10?3:type==11?6:0;}
static int limit(uint16_t address) {
    (void)address;CycModRegs r;cyc_mod_regs(&r);
    if(!mm6_proto_selected() || !s_mode || cyc_mod_isolated() || !shot_weight(r.y))return 0;
    int used=0;
    for(int slot=1;slot<=3;slot++)if(!S.reflected[slot-1])used+=shot_weight(R(0x3a0+slot));
    if(used+shot_weight(r.y)<=6)return 0;
    PM_LOG("no room for shot %02X (weight out %d)\n",r.y,used);
    S.limited++;r.p|=1;cyc_mod_set_regs(&r);return 1;
}
static int created(uint16_t address) {
    (void)address;if(cyc_mod_isolated())return 0;
    CycModRegs r;cyc_mod_regs(&r);
    if(r.x>=1 && r.x<=3) {
        S.reflected[r.x-1]=S.pending[r.x-1]=0;
        S.muzzle[r.x-1]=(uint8_t)(r.y>=9 && r.y<=11);
    }
    return 0;
}
static int muzzle(uint16_t address) {
    (void)address;if(cyc_mod_isolated())return 0;
    CycModRegs r;cyc_mod_regs(&r);int slot=r.x;
    if(slot<1 || slot>3)return 0;
    if(S.pending[slot-1]) {
        Reflection *p=&S.reflection[slot-1];
        P(0x486+slot,p->x);P(0x46f+slot,p->x>>8);P(0x4cb+slot,p->y);P(0x4b4+slot,0);
        P(0x3ce + slot,p->right?1:2);P(0x3b7+slot,p->right?64:0);
        P(0x5c8+slot,p->right?4:252);P(0x5df+slot,0);
        S.pending[slot-1]=S.muzzle[slot-1]=0;return 0;
    }
    if(S.muzzle[slot-1] && mm6_proto_selected() && !R(0x9b)) {
        int kind=R(0x94),offset=(kind==4 || kind==5)?-4:3;
        int y=R(0x4cb+slot)+offset;
        if(y>=0 && y<240)P(0x4cb+slot,y);
    }
    S.muzzle[slot-1]=0;
    if(R(0x3a0+slot)==11 && mm6_proto_selected() && s_mode && !S.reflected[slot-1]) {
        /* [PM] MM9's full shot: $700 for Proto Man against Mega Man's $600. MM6 moves shots by
         * whole pixels (3F:E4CB clears the fraction), so add the sixth through the shot's own
         * x fraction ($049D) and carry it here. */
        int vx=(int8_t)R(0x5c8+slot),add=(vx<0?-vx:vx)*256/6,sub=R(0x49d+slot)+add;
        P(0x49d+slot,sub);
        if(sub>255) {
            int x=((R(0x46f+slot)<<8)|R(0x486+slot))+(vx<0?-1:1);
            P(0x486+slot,x);P(0x46f+slot,x>>8);
        }
    }
    return 0;
}
static int shield_up(void);
static int damage(uint16_t address) {
    (void)address;
    if(!mm6_proto_selected() || !s_mode || S.teleport || cyc_mod_isolated())return 0;
    CycModRegs r;cyc_mod_regs(&r);int amount=R(4);
    S.last_damage=(uint8_t)amount;S.last_enemy=R(0x3a0+r.y);S.damage_events++;
    PM_LOG("hit by slot %d type %02X box %02X index %02X pose %d shield %d\n",r.y,R(0x3a0+r.y),R(0x59a+r.y),R(0x3fc+r.y),R(0x94),shield_up());
    r.a=(uint8_t)(r.a>amount?r.a-amount:0);cyc_mod_set_regs(&r);return 0;
}
/* [PM] 38:8504, each frame of MM6's knockback, its x speed just read into $EB/$ED (0.5 px a
 * frame, MM9's $80): Proto Man is pushed twice as far, as MM9's $100 (800AEB1C). */
static int knockback(uint16_t address) {
    (void)address;
    if(!mm6_proto_selected() || !s_mode || mm6_coop_enabled() || cyc_mod_isolated())return 0;
    int v=(int16_t)(R(0xed)<<8|R(0xeb))*2;
    P(0xeb,v);P(0xed,v>>8);return 0;
}
/* [PM] MM9's sounds for him (when its files are there): MM6's charge cue $29 is SE_BLUES_CHARGE,
 * the charged-shot $28 of a full shot (type $0B) is SE_BLUES_SHOT. 1 = played: MM6's is skipped. */
int mm6_proto_sound(uint8_t id) {
    if(!mm6_proto_selected() || !s_mode || mm6_coop_enabled() || cyc_mod_isolated())return 0;
    if((id==0x29 || id==0x28))PM_LOG("sound %02X (shot type %02X)\n",id,R(0x3a0+(R(0x8f)&31)));
    if(id==0x29 && !R(0x9b))return mm6_music9_sfx(SE9_BLUES_CHARGE);
    if(id==0x28 && R(0x3a0+(R(0x8f)&31))==11) {mm6_music9_sfx_stop(SE9_BLUES_CHARGE);return mm6_music9_sfx(SE9_BLUES_SHOT);}
    return 0;
}
/* [PM] 38:933D, the pause menu, $0694 just read: bit 0 (one of MM6's Robot Masters) is what lets MM6 offer the
 * Jet form. Proto Man has his Jet from the start (MM9: weapons |= $400), so it is offered to him always. */
static int jet(uint16_t address) {
    (void)address;
    if(!mm6_proto_selected() || !s_mode || cyc_mod_isolated())return 0;
    CycModRegs r;cyc_mod_regs(&r);r.a|=1;cyc_mod_set_regs(&r);return 0;
}
/* [PM] 39:8C6C, X Crusher's room script (Mr. X 4) right after its death explosion: the rest of the script is
 * MM6's Mr. X -> Wily reveal (text $6C-$6F, screen $42). Proto Man has no story: end it as the script's own
 * end does (39:8DDD-8DE6: $069F = 0, $F0 = 1, the thread's object gone), after its first step's clears;
 * then stock: $51 = 12, the Wily map, Wily 1. */
static int reveal(uint16_t address) {
    (void)address;
    if(R(0x51)!=0x0b || !mm6_bass_guest() || cyc_mod_isolated())return 0;
    P(0x69d,0);P(0x69c,0);P(0x682,0);P(0x69f,0);P(0xf0,1);
    int x=R(0x8f)&31;P(0x3a0+x,0);P(0x3fc+x,255);P(0x3e5+x,255);
    PM_LOG("Mr. X reveal skipped\n");return 1;
}
static int shield_up(void) {
    return mm6_proto_selected() && s_mode && !S.teleport && !mm6_controls_hurt() &&
        R(0x94)==7 && !R(0x98) && !R(0x9d) && !(R(0x3b7)&2);
}
/* [PM] MM9's shield stops every game's shots, not only MM6's two pellets (reflected above).
 * A shot here: an object made during play (not from the stage's list: index $FF) that hurts,
 * with a hitbox of at most 8x8 half-size (MM6's tables 3F:F7DC / F845), so no enemy body. */
static int foe_shot(int slot) {
    int box=R(0x59a+slot);
    return R(0x3fc+slot)==0xff && box<0x69 && R(0xf7dc+box)<=8 && R(0xf845+box)<=8;
}
static int shield(uint16_t address) {
    (void)address;if(!shield_up() || cyc_mod_isolated())return 0;
    CycModRegs r;cyc_mod_regs(&r);int enemy=r.y;
    /* 14/1A are the native small hostile pellets. DA/E4 are friendly
     * ricochets created in slot6 by the game and must not be shield targets. */
    if(enemy<8 || enemy>=22)return 0;
    int pellet=R(0x3a0+enemy)==0x14 || R(0x3a0+enemy)==0x1a;
    if(!pellet && !foe_shot(enemy))return 0;
    int x=(R(0x46f)<<8)|R(0x486),ex=(R(0x46f+enemy)<<8)|R(0x486+enemy);
    int dx=ex-x,dy=(int)R(0x4cb+enemy)-R(0x4cb),right=(R(0x3b7)&64)!=0;
    if(R(0x4b4+enemy)!=R(0x4b4) || dy<-16 || dy>12 || (right?(dx<0 || dx>20):(dx>0 || dx<-20)))return 0;
    PM_LOG("shield: slot %d type %02X box %02X%s\n",enemy,R(0x3a0+enemy),R(0x59a+enemy),pellet?" (reflected)":"");
    if(!pellet) {mm6_weapons_shot_gone(enemy);S.blocks++;P(0xdc,0x27);return 1;}   /* [PM] gone (MM9's shield) */
    int slot;for(slot=1;slot<=3;slot++)if(!R(0x3a0+slot))break;
    if(slot<=3 && cyc_mod_isolate_begin()) {
        CycModRegs ctor=r;
        /* CBC0 is the ordinary returning two-bank setter. CB91 creates
         * a native nested bank frame and requires its matching CBE9 tail. */
        ctor.y=0x3a;int ok=cyc_mod_call(0xcbc0,&ctor);
        ctor.x=(uint8_t)slot;ctor.y=9;if(ok)ok=cyc_mod_call(0x81f0,&ctor);
        uint8_t fields[30];int n=0;
        for(int base=0x3a0;base<=0x63b;base+=23)fields[n++]=R(base+slot);
        cyc_mod_isolate_end();
        if(ok) {
            n=0;for(int base=0x3a0;base<=0x63b;base+=23)P(base+slot,fields[n++]);
            P(0x3fc+slot,255);
            S.reflected[slot-1]=S.pending[slot-1]=1;S.muzzle[slot-1]=0;
            S.reflection[slot-1].x=(uint16_t)ex;S.reflection[slot-1].y=R(0x4cb+enemy);
            S.reflection[slot-1].right=(uint8_t)right;S.reflections++;
        }
    }
    P(0x3a0+enemy,0);P(0x3fc+enemy,255);P(0x3e5+enemy,255);S.blocks++;P(0xdc,0x27);return 1;
}
static void body_of(Mm6ProtoBody *b) {
    if(mm6_zero_selected()){mm6_zero_body(b);return;}   /* [ZERO] */
    if(!S.teleport && !mm6_coop_teleport(mm6_coop_seat()) && mm6_wpose7_body(b))return;   /* [WPOSE7] MM7's weapons, whoever he is */
    if(!mm6_coop_enabled() && mm6_bass_selected()){mm6_bass_body(b);return;}   /* [BASS] */
    if(!S.teleport && mm6_adapt_body(b))return;   /* [S.ADAPT] */
    if(!S.teleport && mm6_hair_body(b))return;   /* [HAIR] */
    if(!S.teleport && !mm6_proto_selected() && !mm6_coop_teleport(mm6_coop_seat()) && mm6_wpose_body(b))return;   /* [WPOSE] */
    memset(b,0,sizeof *b);
    b->active=(uint8_t)((mm6_proto_selected() || S.teleport) && R(0x3a0)==4 && R(0x3e5)<28);
    b->x=(uint8_t)(R(0x486)-R(0xf7));b->y=(uint8_t)(R(0x4cb)-R(0xf9));
    b->right=(R(0x3b7)&64)!=0;b->flipped=(R(0x3b7)&128)!=0 || mm6x_player_upside();b->behind=(R(0x3b7)&32)!=0;
    b->weapon=R(0x699);b->charge=R(0x9e);b->form=R(0x9b)<=2?R(0x9b):0;
    for(int i=0;i<8;i++)b->palette[i]=R(0x370+i);
    int beam=mm6_coop_teleport(mm6_coop_seat());
    if(beam && R(0x3A0)==4 && R(0x3E5)<28){
        b->active=1;b->pose=CYC_PROTO_TELEPORT;b->weapon=b->charge=b->form=0;
        b->native_palette=(uint8_t)!mm6_proto_selected();b->y-=(int16_t)((beam>0?beam-1:32+beam)*16);return;
    }
    int kind=mm6_wpn4_wire_pose()>=MM6_WIRE_HANG?7:R(0x94),phase=(R(0x510)/2)&3,firing=R(0x98)!=0 || R(0x9d)!=0;
    static const int run[]={0,1,2,1};
    const int open=R(0x98) && mm6_wpose_now()!=MM6_WPOSE_NONE;      /* [WPOSE] his open hand (the fist's punch is Mega Man's alone) */
    if(S.teleport) {b->pose=CYC_PROTO_TELEPORT;b->y-=(S.teleport<=16?S.teleport-1:32-S.teleport)*16;}
    else if(mm6_controls_hurt() || mm6_wpose_stone() || mm6_en7x_seized())b->pose=CYC_PROTO_HURT;
    else if(kind==3)b->pose=CYC_PROTO_SLIDE;
    else if(kind==4 || kind==5) {
        b->pose=open?CYC_PROTO_LADDER_FIRE1:firing?CYC_PROTO_LADDER_FIRE0:kind==5?CYC_PROTO_LADDER_TOP0:CYC_PROTO_LADDER0;
        if(!firing)b->right=(uint8_t)(phase&1);
    }
    else if(kind==7) {
        b->pose=open?CYC_PROTO_THROW_JUMP:firing?CYC_PROTO_JUMP_FIRE:shield_up()?CYC_PROTO_JUMP_GUARD:CYC_PROTO_JUMP_OPEN;
        if(b->pose==CYC_PROTO_JUMP_GUARD)b->y+=b->flipped?-8:8;   /* the atlas has this one 8 px higher than the other two: he dropped when he fired */
        if(b->pose==CYC_PROTO_THROW_JUMP)b->y+=b->flipped?-6:6;    /* (and this one 6) */
    }
    else if(kind==2 && open){b->pose=(uint8_t)(CYC_PROTO_THROW_RUN0+run[phase]);b->y+=b->flipped?-1:1;}   /* (these 1) */
    else if(kind==2)b->pose=(uint8_t)((firing?CYC_PROTO_FIRE_RUN0:CYC_PROTO_RUN0)+run[phase]);
    else if(kind==1)b->pose=(uint8_t)(CYC_PROTO_STEP0+(phase&1));
    else b->pose=(uint8_t)(open?CYC_PROTO_THROW_IDLE:firing?CYC_PROTO_FIRE_IDLE0:CYC_PROTO_IDLE0+((cyc_ring_frame>>3)&3));
    /* Adapter armor and animation remain native. The compositor replaces
     * only the helmet/scarf; unknown base entry/effect poses stay native. */
    if(!S.teleport) {
        int a=S.native_animation;
        int known=a<=4 || a==7 || a==8 || a==10 || a==12 || a==14 || a==15 || a==24;
        if(b->form)b->active=(uint8_t)(b->active?2:0);
        else if(!known)b->active=0;
    }
}
void mm6_proto_body(Mm6ProtoBody *b) {
    int dx,dy;
    body_of(b);
    mm6_turn_body(b);   /* [TURN] */
    mm6_wpose_swirl(b);
    if(mm6_wget_demo_shift(&dx,&dy)){b->x+=dx;b->y+=dy;}   /* a weapon-get demo over another game's look */
}
void mm6_proto_power(void) {if(!s_on)mm6_proto_set(1,s_mode,0);memset(s_players,0,sizeof s_players);for(int i=0;i<2;i++){s_players[i].selected=(uint8_t)s_start;s_players[i].native_animation=255;}mm6_view_power();}
void mm6_proto_end(void) {
    for(int seat=0;seat<(mm6_coop_enabled()?2:1);seat++)for(int slot=1;slot<=3;slot++)
        if(mm6_coop_read(seat,0x3A0+slot)!=9){s_players[seat].reflected[slot-1]=s_players[seat].pending[slot-1]=0;}
    if(mm6_coop_enabled())return;
    beam_colors();
    if(!cyc_mod_isolated()) {
        int ready=R(0x3a0)==3;   /* [PM] READY: MM9 whistles as he arrives (80041F54) */
        if(ready && !S.was_ready && mm6_proto_selected() && s_mode){PM_LOG("whistle\n");mm6_music9_sfx(SE9_BLUES);}
        S.was_ready=(uint8_t)ready;

        if(!R(0x9e) && mm6_music9_sfx_on(SE9_BLUES_CHARGE))mm6_music9_sfx_stop(SE9_BLUES_CHARGE);
    }
    if(!s_on || !S.teleport)return;
    P(0xa2,2);P(0x555,255);
    if(S.teleport==16){S.selected^=1;P(0xdc,0x24);}
    if(++S.teleport>32){S.teleport=0;P(0xa2,S.saved_inv);P(0x510,S.saved_phase);P(0x555,S.saved_timer);}
}
bool mm6_proto_set(int enabled,int mode,int start) {
    enabled=1;   /* [PM] always there in the Remix (mm6_char.c chooses who plays) */
    if(enabled && !s_loaded) {
        char why[160];
        if(!cyc_protoman_atlas_load(&s_atlas,MM6_PROTO_PNG,sizeof MM6_PROTO_PNG,MM6_PROTO_JUMP_PNG,sizeof MM6_PROTO_JUMP_PNG,why,sizeof why)) {fprintf(stderr,"[Proto Man] %s\n",why);return false;}
        s_loaded=1;
    }
    s_start=start!=0;s_mode=mode!=0;
    if(enabled && (!s_on || !cyc_ring_frame))S.selected=(uint8_t)s_start;
    if(!enabled && S.teleport){P(0xa2,S.saved_inv);P(0x510,S.saved_phase);P(0x555,S.saved_timer);S.teleport=0;}
    s_on=enabled!=0;
    static const char *const ids[]={"actor","limit","created","muzzle","damage","shield","knockback","jet","reveal"};
    for(int i=0;i<sizeof ids/sizeof *ids;i++){char id[48];snprintf(id,sizeof id,"mm6.proto.%s",ids[i]);nes_mod_set_function_hook_enabled(id,s_on);}
    mm6_controls_refresh();mm6_view_enable(s_on);return true;
}
static int get(uint8_t *out,int cap) {if(cap<sizeof s_players)return -1;for(int i=0;i<2;i++){memcpy(s_players[i].magic,"M6P2",4);s_players[i].enabled=(uint8_t)s_on;s_players[i].mode=(uint8_t)s_mode;}memcpy(out,s_players,sizeof s_players);return sizeof s_players;}
static int valid(const uint8_t *in,int len) {
    if(!len)return 1;if(!in || len!=sizeof s_players)return 0;   /* [PM] (states from before: no record) */
    ProtoState p[2];memcpy(p,in,sizeof p);
    for(int seat=0;seat<2;seat++){
        if(memcmp(p[seat].magic,"M6P2",4) || p[seat].enabled>1 || p[seat].mode>1 || p[seat].selected>1 || p[seat].teleport>32)return 0;
        for(int i=0;i<3;i++)if(p[seat].reflected[i]>1 || p[seat].pending[i]>1 || p[seat].muzzle[i]>1 || p[seat].reflection[i].right>1)return 0;
    }
    return 1;
}
static int set(const uint8_t *in,int len) {if(!valid(in,len))return 0;if(len)memcpy(s_players,in,sizeof s_players);else memset(s_players,0,sizeof s_players);return 1;}
int mm6_proto_json(char *out,int cap) {
    return snprintf(out,cap,"\"proto\":%d,\"swap\":%u,\"native_anim\":%u,\"switches\":%llu,\"limited\":%llu,\"blocks\":%llu,\"reflections\":%llu,\"damage_events\":%llu,\"last_enemy\":%u,\"last_damage\":%u",mm6_proto_selected(),S.teleport,S.native_animation,(unsigned long long)S.switches,(unsigned long long)S.limited,(unsigned long long)S.blocks,(unsigned long long)S.reflections,(unsigned long long)S.damage_events,S.last_enemy,S.last_damage);
}
void mm6_proto_register(void) {
    nes_mod_register_function_entry_plugin("mm6.proto.actor",0xe482,actor);
    nes_mod_register_function_entry_plugin("mm6.proto.limit",0xe510,limit);
    nes_mod_register_function_entry_plugin("mm6.proto.created",0x81f0,created);
    nes_mod_register_function_entry_plugin("mm6.proto.muzzle",0x8ca3,muzzle);
    nes_mod_register_function_entry_plugin("mm6.proto.damage",0x8f84,damage);
    nes_mod_register_function_entry_plugin("mm6.proto.shield",0x8f72,shield);
    nes_mod_register_function_entry_plugin("mm6.proto.knockback",0x8504,knockback);
    nes_mod_register_function_entry_plugin("mm6.proto.jet",0x933d,jet);
    nes_mod_register_function_entry_plugin("mm6.proto.reveal",0x8c6c,reveal);
    nes_mod_register_savestate_hook("mm6.proto",get,set);nes_mod_register_savestate_validator("mm6.proto",valid);
    mm6_view_register();
}
