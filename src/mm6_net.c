/* The shared session barrier owns transport, CPU capabilities and rollback. */
#include "mm6_net.h"
#include "mm6_coop.h"
#include "mm6_proto.h"
#include "mm6_save.h"
#include "mm6_sellook.h"
#include "cyc_ring.h"
#include "cyc_core.h"
#include "cyc_video.h"
#include "cyc_session.h"
#include "cyc_host_extras.h"
#include "mod_runtime.h"
#include "cyc_widescreen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static int s_sealed,s_applying,s_width=256;
static unsigned s_cli;
enum {CLI_COOP=1u<<0,CLI_VIEW=1u<<1,CLI_ROSTER=1u<<2,CLI_PROTO=1u<<3,
      CLI_MODE=1u<<4,CLI_START=1u<<5,CLI_WEAPONS=1u<<6,CLI_WIDE=1u<<7,
      CLI_FLICKER=1u<<8,CLI_LINES=1u<<9,CLI_QA=1u<<10,CLI_WAIT=1u<<11};
int mm6_net_locked(void){return s_sealed && !s_applying;}
int mm6_net_begun(void){return s_sealed || s_applying;}
int mm6_net_simulation_width(int local){return s_sealed?s_width:local;}
int mm6_net_view_allowed(int mode){return mode>=0 && mode<=3 && (!mm6_net_locked() || (mm6_coop_independent() && mode>0));}
void mm6_net_note_option(const char *name){
    if(s_applying || s_sealed)return;
    if(!strcmp(name,"--coop"))s_cli|=CLI_COOP;
    if(!strcmp(name,"--coop-view"))s_cli|=CLI_VIEW;
    if(!strcmp(name,"--coop-roster"))s_cli|=CLI_ROSTER;
    if(!strcmp(name,"--coop-wait"))s_cli|=CLI_WAIT;
    if(!strcmp(name,"--protoman"))s_cli|=CLI_PROTO;
    if(!strcmp(name,"--proto-mode"))s_cli|=CLI_MODE;
    if(!strcmp(name,"--proto-start"))s_cli|=CLI_START;
    if(!strcmp(name,"--weapon-cycle"))s_cli|=CLI_WEAPONS;
    if(!strcmp(name,"--wide"))s_cli|=CLI_WIDE;
    if(!strcmp(name,"--no-flicker"))s_cli|=CLI_FLICKER;
    if(!strcmp(name,"--slowdown-reduction"))s_cli|=CLI_LINES;
    if(!strcmp(name,"--mm6-coop-poke"))s_cli|=CLI_QA;
}
static uint32_t s_seed,s_file[256];static int s_files;
uint32_t mm6_net_clock(void){return s_sealed?s_seed+cyc_ring_frame/60:(uint32_t)time(NULL);}
void mm6_net_file(uint32_t hash){
    for(int i=0;i<s_files;i++)if(s_file[i]==hash)return;
    if(s_files<256)s_file[s_files++]=hash;
}
#ifdef NESRECOMP_NET
#include "cyc_net.h"
#include "nes_netplay.h"
#include "nes_netplay_seat.h"
#include "nes_netplay_identity.h"
#ifdef CYC_WITH_RECOMP_UI
#include "recomp_launcher.h"
#endif
static Mm6Settings s_offline,s_offline_offer;
static int s_saved,s_offline_view,s_offline_video,s_offline_width;
static int s_offline_draw_w,s_offline_draw_h;
static unsigned s_offline_cli;
static int selected(const char *package,const char *feature){return nes_mod_feature_selected(package,feature)!=0;}
static int option_is(const char *package,const char *feature,const char *key,const char *want,const char *fallback){
    char value[32];if(!nes_mod_option_value(package,feature,key,value,sizeof value))snprintf(value,sizeof value,"%s",fallback);return !strcmp(value,want);
}
static Mm6Settings offer(void){
    /* An online match seats two players whatever the Co-op mod says (settings_apply takes nothing else), and co-op brings Proto Man's part. */
    Mm6Settings c=mm6_host_settings();c.coop=c.proto=1;if(!cyc_session_mods_enabled())return c;
    const char *proto="mega-man-6-usa.character.protoman",*coop="mega-man-6-usa.coop";
    c.independent=(s_cli&CLI_VIEW)?mm6_host_view_preference()!=0:!option_is(coop,"coop","coop-view","shared","shared");
    if(!(s_cli&CLI_ROSTER))c.roster=option_is(coop,"coop","player-one","protoman","megaman");
    if(!(s_cli&CLI_WAIT))c.wait=option_is(coop,"coop","wait-for-both","both","either");
    if(!(s_cli&CLI_MODE))c.mode=option_is(proto,"protoman","mode","protoman","protoman");
    if(!(s_cli&CLI_START))c.start=option_is(proto,"protoman","start","protoman","protoman");
    if(!(s_cli&CLI_WEAPONS))c.weapons=selected("mega-man-6-usa.enhancement.weapons","weapons");
    if(!(s_cli&CLI_WIDE))c.wide=selected(CYC_WIDESCREEN_PACKAGE,"widescreen");
    if(!(s_cli&CLI_FLICKER))c.flicker=selected("mega-man-6-usa.enhancement.noflicker","noflicker");
    if(!(s_cli&CLI_LINES))c.lines=selected("mega-man-6-usa.enhancement.slowdown","slowdown")?262:0;
    return c;
}
static int describe(Mm6Settings c,char *out,int cap){
    /* Native charge, slide and both adapters are always retained (mask7). */
    return snprintf(out,cap,"2:%d:%d:%d:%d:%d:%d:%d:%d:%d:%d:%d:7",c.coop,c.independent,c.roster,c.proto,c.mode,c.start,c.weapons,c.wide,c.flicker,c.lines,c.wait);
}
static int settings_get(char *out,int cap){return describe(mm6_host_settings(),out,cap);}
static int settings_offer(char *out,int cap){return describe(offer(),out,cap);}
static void preserve_offline(void){
    if(s_saved)return;
    s_offline=mm6_host_settings();s_offline_offer=offer();s_offline_view=mm6_host_view_preference();
    s_offline_video=cyc_video_mode();s_offline_width=cyc_video_width();s_offline_cli=s_cli;s_saved=1;
    cyc_video_drawable_size(&s_offline_draw_w,&s_offline_draw_h);
}
static int bit(int n){return n==0 || n==1;}
/* With the Co-op mod off the seat point refuses the room; the match has two players all the same, as with the mod's own settings. */
static int seats_enter(void){
    if(!cyc_session_mods_enabled() || selected("mega-man-6-usa.coop","coop"))return nes_netplay_seat_point_enter("mega-man-6-usa.coop","coop",2);
    if(!getenv("NES_NET_INPUT_PLAYER"))nes_netplay_set_input_player(0);  /* (one's own first controls: the second have no keys at first) */
    nes_netplay_require_capabilities(1);nes_netplay_require_player_count(2);
    return 1;
}
static int settings_apply(const char *value){
    int v[13];const char *cursor=value;
    if((s_cli&CLI_QA) && !getenv("MM6_NET_QA"))return 0;                  /* (QA: both get the same pokes) */
    for(int i=0;i<13;i++){
        char *end;long n=strtol(cursor,&end,10);
        if(end==cursor || n<0 || n>262 || (i<12?*end!=':':*end))return 0;
        v[i]=(int)n;cursor=end+1;
    }
    Mm6Settings c={v[1],v[2],v[3],v[4],v[5],v[6],v[7],v[8],v[9],v[10],v[11]};
    if(v[0]!=2 || v[12]!=7 || !bit(c.wait) || c.coop!=1 || c.proto!=1 || !bit(c.independent) || !bit(c.roster) || !bit(c.mode) || !bit(c.start) ||
        !bit(c.weapons) || !bit(c.wide) || !bit(c.flicker) || (c.lines!=0 && c.lines!=262) || (c.independent && s_width!=256))return 0;
    /* Co-op seats both players and picks this peer's binding row (nes_netplay_seat.h). */
    if(!seats_enter())return 0;
    preserve_offline();s_applying=1;
    int ok=mm6_host_apply_settings(c,nes_netplay_local_slot());
    /* Online catalog activation is deferred; its local view preference must
     * still survive adoption of the host's common independent camera class. */
    if(ok && c.independent && !(s_cli&CLI_VIEW) && cyc_session_mods_enabled()){
        const char *coop="mega-man-6-usa.coop";
        if(option_is(coop,"coop","coop-view","split","shared"))mm6_host_view_set(1);
        else if(option_is(coop,"coop","coop-view","p1","shared"))mm6_host_view_set(2);
        else if(option_is(coop,"coop","coop-view","p2","shared"))mm6_host_view_set(3);
    }
    if(ok){const CycHostExtras *x=cyc_host_extras();if(x && x->power_on)x->power_on(x->ctx);}
    s_applying=0;if(!ok)return 0;
    s_sealed=1;
    if(!c.independent)cyc_video_request_width(s_width);
    return cyc_extra_scanlines()==mm6_host_lines(c.lines,c.coop);
}
static void settings_restore(void){
    s_sealed=0;mm6_save_room_end();
    if(s_saved){
        s_applying=1;int restored=mm6_host_apply_settings(s_offline,0);mm6_host_view_set(s_offline_view);s_applying=0;
        s_cli=s_offline_cli;
        /* Session exit is a state boundary: restore the exact prior logical
         * canvas and selected aspect rather than retaining online Stock. */
        restored=cyc_video_restore(s_offline_video,s_offline_width,s_offline_draw_w,s_offline_draw_h) && restored;
        char expected[192],actual[192],original[192],next[192];
        describe(s_offline,expected,sizeof expected);settings_get(actual,sizeof actual);
        describe(s_offline_offer,original,sizeof original);settings_offer(next,sizeof next);
        fprintf(stderr,"MM6_NET_RESTORE applied=%d expected=%s actual=%s expected_offer=%s next_offer=%s expected_view=%d actual_view=%d expected_lines=%d actual_lines=%u expected_video=%d actual_video=%d expected_width=%d actual_width=%d cli=%u\n",
            restored,expected,actual,original,next,s_offline_view,mm6_host_view_preference(),s_offline.lines,cyc_extra_scanlines(),s_offline_video,cyc_video_mode(),s_offline_width,cyc_video_width(),s_cli);
        s_saved=0;
    }
    nes_netplay_seat_point_leave();
}
static int width_get(char *out,int cap){return snprintf(out,cap,"%d",s_sealed?s_width:(mm6_coop_independent()?256:cyc_video_width()));}
static int width_offer(char *out,int cap){Mm6Settings c=offer();int w=c.independent || !c.wide?256:cyc_video_width();if(c.wide && !c.independent && w<=256)w=426;return snprintf(out,cap,"%d",w);}
static int width_apply(const char *value){char *end;long n=strtol(value,&end,10);if(end==value || *end || n<256 || n>CYC_VIDEO_MAX_WIDTH || (n&1))return 0;preserve_offline();s_width=(int)n;return 1;}
static int timing_get(char *out,int cap){return snprintf(out,cap,"%d:%u",(int)cyc_region(),cyc_extra_scanlines());}
static int timing_offer(char *out,int cap){Mm6Settings c=offer();return snprintf(out,cap,"%d:%u",(int)cyc_region(),mm6_host_lines(c.lines,c.coop));}
static int timing_apply(const char *value){int region;unsigned lines;char tail;if(sscanf(value,"%d:%u%c",&region,&lines,&tail)!=2 || region!=(int)cyc_region() || (lines!=0 && lines!=MM6_COOP_LINES && lines!=262))return 0;preserve_offline();return cyc_set_extra_scanlines(lines);}
/* What the peers' computers may hold differently, in the boot record (nes_netplay.h): "MM6N", 1; the optional files
 * accepted (Mega Man 9's and 10's: whole stages, enemies and screens) as their number and one hash with the cartridge's
 * own, all of which must be the same; the seed of the random picks (whose title, the Endless modes' order); the host's
 * progress (mm6_save.c), which both play on: the guest's own files are neither read nor written. */
enum {GAME_DATA_HEAD=17};
static void put32(uint8_t *p,uint32_t v){for(int i=0;i<4;i++)p[i]=(uint8_t)(v>>(8*i));}
static uint32_t get32(const uint8_t *p){return p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static void files(uint8_t out[8]){
    mm6_sellook9_files();mm6_sellook10_files();                      /* (else read when their page is first shown) */
    uint32_t h=mm6_host_cart_hash();
    for(int i=0;i<s_files;i++){uint32_t v=s_file[i]^s_file[i]>>15;v*=0x2C1B3C6Du;v^=v>>12;v*=0x297A2D39u;h+=v^v>>15;}   /* (in any order) */
    put32(out,(uint32_t)s_files);put32(out+4,h);
}
static int game_data_get(uint8_t *out,int cap){
    if(cap<GAME_DATA_HEAD)return -1;
    memcpy(out,"MM6N\1",5);files(out+5);put32(out+13,(uint32_t)time(NULL));
    int n=mm6_save_room_get(out+GAME_DATA_HEAD,cap-GAME_DATA_HEAD);
    return n<0?-1:GAME_DATA_HEAD+n;
}
static int game_data_set(const uint8_t *in,int len,char *why,int cap){
    uint8_t mine[8];
    if(len<GAME_DATA_HEAD || memcmp(in,"MM6N\1",5)){snprintf(why,(size_t)cap,"The other player has another version of the game.");return 0;}
    files(mine);
    if(memcmp(mine,in+5,8)){
        snprintf(why,(size_t)cap,"%s Mega Man 9/10 files than the host's: both need the same.",
            get32(mine)<get32(in+5)?"Fewer":get32(mine)>get32(in+5)?"More":"Other");
        return 0;
    }
    s_seed=get32(in+13);
    if(!mm6_save_room_set(in+GAME_DATA_HEAD,len-GAME_DATA_HEAD,nes_netplay_local_slot()==0)){snprintf(why,(size_t)cap,"The host's saves cannot be read.");return 0;}
    mm6_host_power_again();                                          /* (the title picks its game from the seed) */
    mm6_save_settings_load();                                        /* (the host's weapon order, after the reset) */
    return 1;
}
/* The Proto Man sheet needs no key of its own: the engine's "mods" key covers
 * the package's content. */
NES_MOD_CONSTRUCTOR(register_mm6_net){
    nes_runner_register_session_keys();
    nes_netplay_set_game_data(game_data_get,game_data_set);
    nes_netplay_session_register("timing",timing_get,timing_apply,settings_restore);nes_netplay_session_set_offer("timing",timing_offer);
    nes_netplay_session_register("vw",width_get,width_apply,settings_restore);nes_netplay_session_set_offer("vw",width_offer);
    nes_netplay_session_register("mm6",settings_get,settings_apply,settings_restore);nes_netplay_session_set_offer("mm6",settings_offer);
}
#endif
