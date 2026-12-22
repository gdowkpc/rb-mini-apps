// RepeaterBook offline directory. MENU tunes the active VFO without keying PTT.
#include "app/userapp.h"
#include "radio/tones.h"
#define APP_VERSION "0.2"

typedef struct {
    const char *call, *place, *output, *input, *pl, *tsq, *shift, *error;
    uint32_t rx, tx;  // 10 Hz units, from the handheld's perspective
    uint16_t encode, decode;
} Listing;

static const Listing entries[] = {
    { "DEMO 1", "NORTH RIDGE", "OUT  146.94000 MHZ", "IN   146.34000 MHZ", "PL   100.0", "TSQ  --", "SHIFT -0.60000 MHZ", "", 14694000, 14634000, 1000, 0 },
    { "DEMO 2", "LAKE VIEW", "OUT  444.50000 MHZ", "IN   449.50000 MHZ", "PL   D023", "TSQ  D023", "SHIFT +5.00000 MHZ", "", 44450000, 44950000, 1, 1 },
    { "DEMO 3", "SOUTH HILL", "OUT  147.12000 MHZ", "IN   147.72000 MHZ", "PL   --", "TSQ  --", "SHIFT +0.60000 MHZ", "", 14712000, 14772000, 0, 0 },
};
#define COUNT (sizeof(entries) / sizeof(entries[0]))

static unsigned current;
static bool redraw;
static const char *message;

static void enter(void)
{
    current = 0;
    message = 0;
    redraw = true;
}

static void leave(void) {}

static bool valid_tone(uint16_t tone)
{
    // TONE_FromCtcss rounds nearby tones. Require an exact match.
    return tone <= 210 || (tone >= 600 && TONE_FromCtcss(tone) == tone);
}

static const char *tune(const Listing *r)
{
    if (*r->error) return r->error;
    if (!valid_tone(r->encode) || !valid_tone(r->decode)) return "CHECK TONES";
    if (RADIO_State() == RADIO_TX) return "RADIO BUSY";

    APP_OwnSide();  // end any dual-watch peek before changing the VFO
    if (!APP_TuneFreq(r->rx)) return "TUNE FAILED";
    gVfo.mod = MOD_FM;
    gVfo.wfm = false;
    gVfo.tx_freq = r->tx == r->rx ? 0 : r->tx;
    gVfo.tx_tone = r->encode;
    gVfo.rx_tone = r->decode;
    RADIO_Apply();
    return 0;
}

static AppsResult_t key(KEY_Code_t k)
{
    if (k == KEY_ACT_EXIT) return APPS_EXIT;
    if (k == KEY_ACT_MENU) {
        message = tune(&entries[current]);
        // APPS_TUNE would discard the split we just applied.
        if (!message) return APPS_EXIT;
        redraw = true;
        return APPS_STAY;
    }
    if (k == KEY_ACT_UP) current = current ? current - 1 : COUNT - 1;
    else if (k == KEY_ACT_DOWN) current = current + 1 == COUNT ? 0 : current + 1;
    else return APPS_STAY;
    message = 0;
    redraw = true;
    return APPS_STAY;
}

static AppsResult_t tick(bool full)
{
    if (full || redraw) {
        char page[12];
        const Listing *r = &entries[current];
        redraw = false;
        PutInt(Put(PutInt(page, current + 1), "/"), COUNT);
        Clear("REPEATERBOOK", page);
        Print(0, r->call, COLOR_ACCENT);
        Print(1, r->place, COLOR_TEXT);
        Print(3, r->output, COLOR_TEXT);
        Print(4, r->input, COLOR_TEXT);
        Print(5, r->pl, COLOR_TEXT);
        Print(6, r->tsq, COLOR_TEXT);
        Print(7, r->shift, COLOR_TEXT);
        Print(8, "DEMO DATA ONLY", COLOR_ACCENT);
        Print(9, message ? message : *r->error ? r->error : "MENU TUNE   EXIT BACK", COLOR_DIM);
    }
    return APPS_STAY;
}

USER_APP("REPEATERBOOK", enter, key, tick, leave, "UP/DOWN  BROWSE\nMENU     TUNE VFO\nEXIT     LEAVE");
