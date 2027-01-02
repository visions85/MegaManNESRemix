/* mm6_switch_pads.c - the Switch's controllers, in the place of SDL's (docs/SWITCH.md).
 *
 * SDL 2 shows eight controllers there whatever is connected, all with one name, and brings up the system's controller screen when one of them
 * changes. So the game, the engine and the launcher get their SDL_GameController from here (CMakeLists.txt, --wrap): one for each controller
 * that is really there, in the console's own order, and SDL never opens one itself.
 *
 * Buttons go by their names: SDL's A is the button with the A on it, on the right. That way the launcher and the menus are worked as the
 * console's own are, and every text that names a button is right. The game's own buttons are set to match (cyc_input.c, mm6_host.c).
 * A single Joy-Con is held sideways: its buttons are named by their place, the lowest is B. */
#ifdef __SWITCH__
#include "mm6_switch.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <switch.h>
#include <SDL.h>
#include "cyc_input.h"

enum { SEATS = 4, BUTTONS = SDL_CONTROLLER_BUTTON_MAX, AXES = SDL_CONTROLLER_AXIS_MAX };
typedef struct { PadState pad; bool there; const char *name; u32 held; Sint16 axis[AXES], told[AXES]; } Seat;
static Seat s_seat[SEATS];

/* ---- what is held ------------------------------------------------------------------------------------------------------------------- */
typedef struct { u64 from; int to; } Place;
static const Place k_pad[] = {
    {HidNpadButton_A, SDL_CONTROLLER_BUTTON_A}, {HidNpadButton_B, SDL_CONTROLLER_BUTTON_B}, {HidNpadButton_X, SDL_CONTROLLER_BUTTON_X}, {HidNpadButton_Y, SDL_CONTROLLER_BUTTON_Y},
    {HidNpadButton_Minus, SDL_CONTROLLER_BUTTON_BACK}, {HidNpadButton_Plus, SDL_CONTROLLER_BUTTON_START},
    {HidNpadButton_StickL, SDL_CONTROLLER_BUTTON_LEFTSTICK}, {HidNpadButton_StickR, SDL_CONTROLLER_BUTTON_RIGHTSTICK},
    {HidNpadButton_L, SDL_CONTROLLER_BUTTON_LEFTSHOULDER}, {HidNpadButton_R, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER},
    {HidNpadButton_Up, SDL_CONTROLLER_BUTTON_DPAD_UP}, {HidNpadButton_Down, SDL_CONTROLLER_BUTTON_DPAD_DOWN},
    {HidNpadButton_Left, SDL_CONTROLLER_BUTTON_DPAD_LEFT}, {HidNpadButton_Right, SDL_CONTROLLER_BUTTON_DPAD_RIGHT}};
/* Sideways, the rail with SL and SR up. Minus or Plus is Start, the stick pressed in is Select. */
static const Place k_left[] = {
    {HidNpadButton_Down, SDL_CONTROLLER_BUTTON_A}, {HidNpadButton_Left, SDL_CONTROLLER_BUTTON_B}, {HidNpadButton_Right, SDL_CONTROLLER_BUTTON_X}, {HidNpadButton_Up, SDL_CONTROLLER_BUTTON_Y},
    {HidNpadButton_Minus, SDL_CONTROLLER_BUTTON_START}, {HidNpadButton_StickL, SDL_CONTROLLER_BUTTON_BACK},
    {HidNpadButton_LeftSL, SDL_CONTROLLER_BUTTON_LEFTSHOULDER}, {HidNpadButton_LeftSR, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER}};
static const Place k_right[] = {
    {HidNpadButton_X, SDL_CONTROLLER_BUTTON_A}, {HidNpadButton_A, SDL_CONTROLLER_BUTTON_B}, {HidNpadButton_Y, SDL_CONTROLLER_BUTTON_X}, {HidNpadButton_B, SDL_CONTROLLER_BUTTON_Y},
    {HidNpadButton_Plus, SDL_CONTROLLER_BUTTON_START}, {HidNpadButton_StickR, SDL_CONTROLLER_BUTTON_BACK},
    {HidNpadButton_RightSL, SDL_CONTROLLER_BUTTON_LEFTSHOULDER}, {HidNpadButton_RightSR, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER}};
#define PLACES(held, map) places(held, map, SDL_arraysize(map))
static u32 places(u64 held, const Place *map, size_t n)
{
    u32 out = 0;
    for (size_t i = 0; i < n; ++i) if (held & map[i].from) out |= 1u << map[i].to;
    return out;
}
static Sint16 axis(int v) { return (Sint16)(v > 32767 ? 32767 : v < -32767 ? -32767 : v); }

/* For tests: the first controller also has the buttons held that the file MM6_SWITCH_PRESS names, such as "L+R" (an emulator's SD card is a
 * folder, so they can be pressed from outside). */
static u64 pressed(void)
{
    static const struct { const char *name; u64 bit; } k_name[] = {
        {"A", HidNpadButton_A}, {"B", HidNpadButton_B}, {"X", HidNpadButton_X}, {"Y", HidNpadButton_Y}, {"L", HidNpadButton_L}, {"R", HidNpadButton_R},
        {"ZL", HidNpadButton_ZL}, {"ZR", HidNpadButton_ZR}, {"PLUS", HidNpadButton_Plus}, {"MINUS", HidNpadButton_Minus}, {"UP", HidNpadButton_Up},
        {"DOWN", HidNpadButton_Down}, {"LEFT", HidNpadButton_Left}, {"RIGHT", HidNpadButton_Right}, {"L3", HidNpadButton_StickL}, {"R3", HidNpadButton_StickR}};
    static u64 held, last;
    const char *path = getenv("MM6_SWITCH_PRESS");
    const u64 now = armTicksToNs(armGetSystemTick());
    if (!path || now - last < 15000000) return held;
    last = now;
    FILE *f = fopen(path, "r");
    char text[100] = "";
    if (f) { if (!fgets(text, sizeof text, f)) text[0] = 0; fclose(f); }
    held = 0;
    for (char *word = strtok(text, "+ \n"); word; word = strtok(NULL, "+ \n"))
        for (size_t i = 0; i < SDL_arraysize(k_name); ++i) if (!strcmp(word, k_name[i].name)) held |= k_name[i].bit;
    return held;
}

static void read_seat(Seat *s)
{
    padUpdate(&s->pad);
    s->held = 0;
    memset(s->axis, 0, sizeof s->axis);
    s->there = padIsConnected(&s->pad);
    if (!s->there) return;
    const u64 held = padGetButtons(&s->pad) | (s == s_seat ? pressed() : 0);
    const u32 style = padGetStyleSet(&s->pad);
    const HidAnalogStickState left = padGetStickPos(&s->pad, 0), right = padGetStickPos(&s->pad, 1);
    if (style & HidNpadStyleTag_NpadJoyLeft) {          /* (the console gives a lone Joy-Con's stick as if it were held upright) */
        s->name = "Joy-Con (L)";
        s->held = PLACES(held, k_left);
        s->axis[SDL_CONTROLLER_AXIS_LEFTX] = axis(-left.y);
        s->axis[SDL_CONTROLLER_AXIS_LEFTY] = axis(-left.x);
    } else if (style & HidNpadStyleTag_NpadJoyRight) {
        s->name = "Joy-Con (R)";
        s->held = PLACES(held, k_right);
        s->axis[SDL_CONTROLLER_AXIS_LEFTX] = axis(right.y);
        s->axis[SDL_CONTROLLER_AXIS_LEFTY] = axis(right.x);
    } else {
        s->name = style & HidNpadStyleTag_NpadFullKey ? "Pro Controller" : "Joy-Cons";
        s->held = PLACES(held, k_pad);
        s->axis[SDL_CONTROLLER_AXIS_LEFTX] = axis(left.x);
        s->axis[SDL_CONTROLLER_AXIS_LEFTY] = axis(-left.y);
        s->axis[SDL_CONTROLLER_AXIS_RIGHTX] = axis(right.x);
        s->axis[SDL_CONTROLLER_AXIS_RIGHTY] = axis(-right.y);
        s->axis[SDL_CONTROLLER_AXIS_TRIGGERLEFT] = held & HidNpadButton_ZL ? 32767 : 0;
        s->axis[SDL_CONTROLLER_AXIS_TRIGGERRIGHT] = held & HidNpadButton_ZR ? 32767 : 0;
    }
}
void mm6_switch_pads_start(void)
{
    padConfigureInput(SEATS, HidNpadStyleSet_NpadStandard);
    hidSetNpadJoyHoldType(HidNpadJoyHoldType_Horizontal);
    padInitialize(&s_seat[0].pad, HidNpadIdType_No1, HidNpadIdType_Handheld);
    for (int i = 1; i < SEATS; ++i) padInitialize(&s_seat[i].pad, (HidNpadIdType)(HidNpadIdType_No1 + i));
    for (int i = 0; i < SEATS; ++i) { s_seat[i].name = "Controller"; read_seat(&s_seat[i]); }
}
static void tell(Uint32 type, int seat, int what, int value)
{
    SDL_Event e;
    SDL_zero(e);
    e.type = type;
    if (type == SDL_CONTROLLERAXISMOTION) { e.caxis.which = seat; e.caxis.axis = (Uint8)what; e.caxis.value = (Sint16)value; }
    else if (type == SDL_CONTROLLERBUTTONDOWN || type == SDL_CONTROLLERBUTTONUP) { e.cbutton.which = seat; e.cbutton.button = (Uint8)what; e.cbutton.state = (Uint8)value; }
    else e.cdevice.which = seat;
    SDL_PushEvent(&e);
}
void mm6_switch_pads_update(void)
{
    static u64 last;
    const u64 now = armTicksToNs(armGetSystemTick());
    if (last && now - last < 1000000) return;           /* (one loop of the program asks many times) */
    last = now;
    for (int i = 0; i < SEATS; ++i) {
        Seat *s = &s_seat[i];
        const bool there = s->there;
        const char *name = s->name;
        const u32 held = s->held;
        read_seat(s);
        if (there && (!s->there || name != s->name)) tell(SDL_CONTROLLERDEVICEREMOVED, i, 0, 0);
        if (s->there && (!there || name != s->name)) tell(SDL_CONTROLLERDEVICEADDED, i, 0, 0);
        for (u32 d = held ^ s->held; d; d &= d - 1) {
            const int b = __builtin_ctz(d), down = s->held >> b & 1;
            tell(down ? SDL_CONTROLLERBUTTONDOWN : SDL_CONTROLLERBUTTONUP, i, b, down);
        }
        for (int a = 0; a < AXES; ++a) {
            const int by = s->axis[a] - s->told[a];
            if (by > -1024 && by < 1024 && (s->axis[a] || !s->told[a])) continue;
            s->told[a] = s->axis[a];
            tell(SDL_CONTROLLERAXISMOTION, i, a, s->axis[a]);
        }
    }
}

/* ---- A and B in the menus ------------------------------------------------------------------------------------------------------------ */
/* Held when a menu opens or shuts, they do nothing until they are let go: a jump is no "back", and a "yes" is no slide. */
void mm6_switch_pads_game(bool menu, const struct CycBindings *b, const struct CycInputFrame *in, struct CycInputState *st)
{
    enum { A = 1u << SDL_CONTROLLER_BUTTON_A, B = 1u << SDL_CONTROLLER_BUTTON_B };
    static bool was;
    static u32 dead[CYC_INPUT_PLAYERS];
    for (int p = 0; p < CYC_INPUT_PLAYERS; ++p) {
        const int pad = st->player_pad[p];
        const u32 held = pad >= 0 ? in->pad_buttons[pad] & (A | B) : 0;
        dead[p] = held & (menu != was ? A | B : dead[p]);
        if (pad < 0) continue;
        const u32 off = menu ? A | B : dead[p];         /* these do not do what they are set to */
#define SET_TO(v) (CYC_PAD_IS_BUTTON(v) ? 1u << ((v) - 1) : 0)
        for (int i = 0; i < 2; ++i) if (SET_TO(b->button[p][i].pad) & off) st->buttons[p] &= (uint8_t)~(0x80 >> i);
        for (int i = 0; i < CYC_GAME_BUTTONS; ++i) if (SET_TO(b->game_button[p][i].pad) & off) st->game_buttons[p] &= ~(1u << i);
        if (menu) st->buttons[p] |= (uint8_t)((held & ~dead[p] & A ? 0x80 : 0) | (held & ~dead[p] & B ? 0x40 : 0));
    }
    was = menu;
}

/* ---- SDL's names for it ------------------------------------------------------------------------------------------------------------- */
/* A seat is its own SDL_GameController and SDL_Joystick, its number the index and the instance. Anything else is SDL's (a test's virtual one). */
static Seat *seat_of(const void *handle) { const char *p = handle, *a = (const char *)s_seat; return p >= a && p < a + sizeof s_seat ? (Seat *)handle : NULL; }
static Seat *seat_at(int i) { return i >= 0 && i < SEATS && s_seat[i].there ? &s_seat[i] : NULL; }
static SDL_JoystickGUID guid_of(const Seat *s)          /* each its own, so that a player keeps the controller picked in the launcher */
{
    SDL_JoystickGUID g;
    memset(&g, 0, sizeof g);
    memcpy(g.data, "Switch pad", 10);
    g.data[15] = (Uint8)(s - s_seat + 1);
    return g;
}
/* Everything that asks SDL for events reads the controllers first. SDL tells of its own eight at the start: those are not ours. */
static bool not_ours(const SDL_Event *e) { return e && (e->type == SDL_JOYDEVICEADDED || (e->type == SDL_CONTROLLERDEVICEADDED && !seat_at(e->cdevice.which))); }
int __real_SDL_PollEvent(SDL_Event *e);
int __wrap_SDL_PollEvent(SDL_Event *e)
{
    int got;
    mm6_switch_pads_update();
    while ((got = __real_SDL_PollEvent(e)) && not_ours(e)) {}
    return got;
}
int __real_SDL_WaitEventTimeout(SDL_Event *e, int ms);
int __wrap_SDL_WaitEventTimeout(SDL_Event *e, int ms)
{
    mm6_switch_pads_update();
    return __real_SDL_WaitEventTimeout(e, ms) && (!not_ours(e) || __wrap_SDL_PollEvent(e));
}
void __real_SDL_PumpEvents(void);
void __wrap_SDL_PumpEvents(void) { mm6_switch_pads_update(); __real_SDL_PumpEvents(); }
int __wrap_SDL_NumJoysticks(void)
{
    int n = 0;
    for (int i = 0; i < SEATS; ++i) if (s_seat[i].there) n = i + 1;
    return n;
}
SDL_bool __wrap_SDL_IsGameController(int i) { return seat_at(i) ? SDL_TRUE : SDL_FALSE; }
SDL_GameController *__wrap_SDL_GameControllerOpen(int i) { return (SDL_GameController *)seat_at(i); }
SDL_Joystick *__real_SDL_JoystickOpen(int i);
SDL_Joystick *__wrap_SDL_JoystickOpen(int i) { return i < SEATS ? (SDL_Joystick *)seat_at(i) : __real_SDL_JoystickOpen(i); }
void __wrap_SDL_GameControllerClose(SDL_GameController *c) { (void)c; }
void __real_SDL_JoystickClose(SDL_Joystick *j);
void __wrap_SDL_JoystickClose(SDL_Joystick *j) { if (!seat_of(j)) __real_SDL_JoystickClose(j); }
SDL_GameController *__wrap_SDL_GameControllerFromInstanceID(SDL_JoystickID i) { return (SDL_GameController *)seat_at(i); }
SDL_Joystick *__wrap_SDL_GameControllerGetJoystick(SDL_GameController *c) { return (SDL_Joystick *)c; }
Uint8 __wrap_SDL_GameControllerGetButton(SDL_GameController *c, SDL_GameControllerButton b)
{
    const Seat *s = seat_of(c);
    return s && b >= 0 && b < BUTTONS ? (Uint8)(s->held >> b & 1) : 0;
}
Sint16 __wrap_SDL_GameControllerGetAxis(SDL_GameController *c, SDL_GameControllerAxis a)
{
    const Seat *s = seat_of(c);
    return s && a >= 0 && a < AXES ? s->axis[a] : 0;
}
const char *__wrap_SDL_GameControllerName(SDL_GameController *c) { const Seat *s = seat_of(c); return s ? s->name : NULL; }
const char *__wrap_SDL_GameControllerNameForIndex(int i) { const Seat *s = seat_at(i); return s ? s->name : NULL; }
const char *__wrap_SDL_JoystickNameForIndex(int i) { const Seat *s = seat_at(i); return s ? s->name : NULL; }
const char *__wrap_SDL_GameControllerPath(SDL_GameController *c) { (void)c; return NULL; }
SDL_GameControllerType __wrap_SDL_GameControllerGetType(SDL_GameController *c) { (void)c; return SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO; }
SDL_GameControllerType __wrap_SDL_GameControllerTypeForIndex(int i) { (void)i; return SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO; }
char *__wrap_SDL_GameControllerMapping(SDL_GameController *c) { (void)c; return NULL; }
char *__wrap_SDL_GameControllerMappingForDeviceIndex(int i) { (void)i; return NULL; }
SDL_bool __wrap_SDL_GameControllerHasSensor(SDL_GameController *c, SDL_SensorType t) { (void)c; (void)t; return SDL_FALSE; }
int __wrap_SDL_GameControllerSetSensorEnabled(SDL_GameController *c, SDL_SensorType t, SDL_bool on) { (void)c; (void)t; (void)on; return -1; }
int __wrap_SDL_GameControllerGetSensorData(SDL_GameController *c, SDL_SensorType t, float *v, int n) { (void)c; (void)t; (void)v; (void)n; return -1; }
SDL_JoystickID __real_SDL_JoystickInstanceID(SDL_Joystick *j);
SDL_JoystickID __wrap_SDL_JoystickInstanceID(SDL_Joystick *j) { const Seat *s = seat_of(j); return s ? (SDL_JoystickID)(s - s_seat) : __real_SDL_JoystickInstanceID(j); }
SDL_JoystickID __wrap_SDL_JoystickGetDeviceInstanceID(int i) { return seat_at(i) ? i : -1; }
SDL_JoystickGUID __real_SDL_JoystickGetGUID(SDL_Joystick *j);
SDL_JoystickGUID __wrap_SDL_JoystickGetGUID(SDL_Joystick *j) { const Seat *s = seat_of(j); return s ? guid_of(s) : __real_SDL_JoystickGetGUID(j); }
SDL_JoystickGUID __wrap_SDL_JoystickGetDeviceGUID(int i) { static const SDL_JoystickGUID no; const Seat *s = seat_at(i); return s ? guid_of(s) : no; }
int __wrap_SDL_JoystickNumAxes(SDL_Joystick *j) { return seat_of(j) ? AXES : 0; }
int __wrap_SDL_JoystickNumButtons(SDL_Joystick *j) { return seat_of(j) ? BUTTONS : 0; }
int __wrap_SDL_JoystickNumHats(SDL_Joystick *j) { (void)j; return 0; }
Sint16 __wrap_SDL_JoystickGetAxis(SDL_Joystick *j, int a) { return __wrap_SDL_GameControllerGetAxis((SDL_GameController *)j, (SDL_GameControllerAxis)a); }
Uint8 __wrap_SDL_JoystickGetButton(SDL_Joystick *j, int b) { return __wrap_SDL_GameControllerGetButton((SDL_GameController *)j, (SDL_GameControllerButton)b); }
#endif
