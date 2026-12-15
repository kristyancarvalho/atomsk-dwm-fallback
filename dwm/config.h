#include <X11/XF86keysym.h>

static const unsigned int borderpx = 2;
static const unsigned int snap = 32;
static const int showbar = 1;
static const int topbar = 1;
static const int barheight = 24;
static const int statuspad = 10;
static const char *fonts[] = { "JetBrainsMono Nerd Font:size=10.5" };
static const char dmenufont[] = "JetBrainsMono Nerd Font:size=10.5";
static char normfg[8] = "#e0e8ee", normbg[8] = "#091015", normborder[8] = "#304653";
static char selfg[8] = "#091015", selbg[8] = "#3ba7d9", selborder[8] = "#3ba7d9";
static char occfg[8] = "#e0e8ee", occbg[8] = "#091015";
static char urgentfg[8] = "#091015", urgentbg[8] = "#e4777f";
static char accfg[8] = "#3ba7d9", accbg[8] = "#091015";
static const char *colors[][3] = {
	[SchemeNorm] = { normfg, normbg, normborder },
	[SchemeSel] = { selfg, selbg, selborder },
	[SchemeOcc] = { occfg, occbg, normborder },
	[SchemeUrg] = { urgentfg, urgentbg, urgentbg },
	[SchemeAcc] = { accfg, accbg, normborder },
};

static int gappih = 2, gappiv = 2, gappoh = 4, gappov = 4;
static const int smartgaps = 0;
static const unsigned int tagwidth = 34;
static const char *tags[] = { "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "\U000F0328" };
static const Rule rules[] = {
	{ "polkit-kde-authentication-agent-1", NULL, NULL, 0, 1, -1 },
	{ "Gimp", NULL, NULL, 0, 1, -1 },
};
static const float mfact = 0.55;
static const int nmaster = 1;
static const int resizehints = 0;
static const int lockfullscreen = 1;
static const int refreshrate = 60;
static const Layout layouts[] = { { "[]=", tile }, { "><>", NULL }, { "[M]", monocle } };

#define MODKEY Mod4Mask
#define CMD(...) { .v = (const char*[]){ __VA_ARGS__, NULL } }
#define CTL(...) CMD("hyprism-dwm-ctl", __VA_ARGS__)
#define WEBAPP(URL) CMD("chromium", "--app=" URL)
#define TAGKEYS(KEY,TAG) \
	{ MODKEY, KEY, view, {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask, KEY, toggleview, {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask, KEY, tag, {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY, toggletag, {.ui = 1 << TAG} },

static char dmenumon[2] = "0";
static const char *dmenucmd[] = { "hyprism-dwm-ctl", "launcher", NULL };

static const Key keys[] = {
	{ MODKEY, XK_Return, spawn, CMD("kitty") },
	{ MODKEY, XK_e, spawn, CMD("thunar") },
	{ MODKEY, XK_b, spawn, CMD("zen-browser") },
	{ MODKEY, XK_r, spawn, {.v = dmenucmd} },
	{ MODKEY, XK_k, spawn, CTL("wallpaper", "pick") },
	{ MODKEY|Mod1Mask, XK_k, spawn, CTL("wallpaper", "random") },
	{ MODKEY, XK_w, killclient, {0} },
	{ MODKEY|ShiftMask, XK_Return, zoom, {0} },
	{ MODKEY, XK_i, incnmaster, {.i = +1} },
	{ MODKEY, XK_d, incnmaster, {.i = -1} },
	{ MODKEY, XK_comma, focusmon, {.i = -1} },
	{ MODKEY, XK_period, focusmon, {.i = +1} },
	{ MODKEY|ShiftMask, XK_comma, tagmon, {.i = -1} },
	{ MODKEY|ShiftMask, XK_period, tagmon, {.i = +1} },
	{ MODKEY, XK_v, togglefloating, {0} },
	{ MODKEY, XK_f, togglebar, {0} },
	{ MODKEY|ShiftMask, XK_space, togglelayout, {0} },
	{ MODKEY, XK_l, spawn, CTL("lock") },
	{ MODKEY, XK_m, quit, {0} },
	{ MODKEY|ShiftMask, XK_l, spawn, CTL("power") },
	{ MODKEY|ShiftMask, XK_e, spawn, CTL("reload") },
	{ MODKEY|ShiftMask, XK_v, spawn, CTL("clipboard") },
	{ MODKEY|ShiftMask, XK_n, spawn, CTL("network") },
	{ ControlMask, XK_period, spawn, CTL("emoji") },
	{ MODKEY, XK_Left, focusdir, {.i = DirLeft} },
	{ MODKEY, XK_Right, focusdir, {.i = DirRight} },
	{ MODKEY, XK_Up, focusdir, {.i = DirUp} },
	{ MODKEY, XK_Down, focusdir, {.i = DirDown} },
	{ MODKEY, XK_Tab, focusstack, {.i = +1} },
	{ MODKEY|ShiftMask, XK_Tab, focusstack, {.i = -1} },
	{ MODKEY|ControlMask, XK_Left, movedir, {.i = DirLeft} },
	{ MODKEY|ControlMask, XK_Right, movedir, {.i = DirRight} },
	{ MODKEY|ControlMask, XK_Up, movedir, {.i = DirUp} },
	{ MODKEY|ControlMask, XK_Down, movedir, {.i = DirDown} },
	{ MODKEY|Mod1Mask, XK_Left, setmfact, {.f = -0.03} },
	{ MODKEY|Mod1Mask, XK_Right, setmfact, {.f = +0.03} },
	{ MODKEY, XK_minus, setmfact, {.f = -0.05} },
	{ MODKEY, XK_equal, setmfact, {.f = +0.05} },
	{ MODKEY|ControlMask, XK_minus, incgaps, {.i = -2} },
	{ MODKEY|ControlMask, XK_equal, incgaps, {.i = +2} },
	{ MODKEY|ShiftMask, XK_Up, spawn, CTL("volume", "up") },
	{ MODKEY|ShiftMask, XK_Down, spawn, CTL("volume", "down") },
	{ MODKEY|ShiftMask, XK_m, spawn, CTL("volume", "mute") },
	{ MODKEY|Mod1Mask, XK_m, spawn, CTL("volume", "mic") },
	{ 0, XF86XK_AudioRaiseVolume, spawn, CTL("volume", "up") },
	{ 0, XF86XK_AudioLowerVolume, spawn, CTL("volume", "down") },
	{ 0, XF86XK_AudioMute, spawn, CTL("volume", "mute") },
	{ 0, XF86XK_AudioMicMute, spawn, CTL("volume", "mic") },
	{ 0, XF86XK_MonBrightnessUp, spawn, CTL("brightness", "up") },
	{ 0, XF86XK_MonBrightnessDown, spawn, CTL("brightness", "down") },
	{ 0, XF86XK_AudioNext, spawn, CMD("playerctl", "next") },
	{ 0, XF86XK_AudioPrev, spawn, CMD("playerctl", "previous") },
	{ 0, XF86XK_AudioPlay, spawn, CMD("playerctl", "play-pause") },
	{ 0, XF86XK_AudioPause, spawn, CMD("playerctl", "play-pause") },
	{ MODKEY|ShiftMask, XK_s, spawn, CTL("shot", "region") },
	{ MODKEY|ShiftMask, XK_f, spawn, CTL("shot", "screen") },
	{ MODKEY|ControlMask, XK_p, spawn, CTL("color") },
	{ MODKEY|ControlMask, XK_s, spawn, CTL("night") },
	{ MODKEY|ControlMask, XK_c, spawn, WEBAPP("https://chat.openai.com") },
	{ MODKEY|ControlMask, XK_g, spawn, WEBAPP("https://github.com") },
	{ MODKEY|ControlMask, XK_y, spawn, WEBAPP("https://youtube.com") },
	{ MODKEY|ControlMask, XK_x, spawn, WEBAPP("https://x.com") },
	{ MODKEY|ControlMask, XK_r, spawn, WEBAPP("https://reddit.com") },
	{ MODKEY, XK_s, toggleview, {.ui = SCRATCHTAG} },
	{ MODKEY|ShiftMask, XK_u, tag, {.ui = SCRATCHTAG} },
	TAGKEYS(XK_1, 0) TAGKEYS(XK_2, 1) TAGKEYS(XK_3, 2) TAGKEYS(XK_4, 3) TAGKEYS(XK_5, 4)
	TAGKEYS(XK_6, 5) TAGKEYS(XK_7, 6) TAGKEYS(XK_8, 7) TAGKEYS(XK_9, 8) TAGKEYS(XK_0, 9)
};

static const Button buttons[] = {
	{ ClkLtSymbol, 0, Button1, togglelayout, {0} },
	{ ClkClientWin, MODKEY, Button1, movemouse, {0} },
	{ ClkClientWin, MODKEY, Button2, togglefloating, {0} },
	{ ClkClientWin, MODKEY, Button3, resizemouse, {0} },
	{ ClkClientWin, MODKEY, Button4, viewadj, {.i = -1} },
	{ ClkClientWin, MODKEY, Button5, viewadj, {.i = +1} },
	{ ClkRootWin, MODKEY, Button4, viewadj, {.i = -1} },
	{ ClkRootWin, MODKEY, Button5, viewadj, {.i = +1} },
	{ ClkTagBar, 0, Button1, view, {0} },
	{ ClkTagBar, 0, Button3, toggleview, {0} },
	{ ClkTagBar, 0, Button4, viewadj, {.i = -1} },
	{ ClkTagBar, 0, Button5, viewadj, {.i = +1} },
	{ ClkTagBar, MODKEY, Button1, tag, {0} },
};
