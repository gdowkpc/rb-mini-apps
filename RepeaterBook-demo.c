// RepeaterBook offline directory. No tuning, transmission or memory operations.
#include "app/userapp.h"
#define APP_VERSION "0.1"

typedef struct {
    const char *call, *place, *output, *input, *pl, *tsq;
} Listing;

static const Listing entries[] = {
    { "DEMO 1", "NORTH RIDGE", "OUT  146.94000 MHZ", "IN   146.34000 MHZ", "PL   100.0", "TSQ  --" },
    { "DEMO 2", "LAKE VIEW", "OUT  444.50000 MHZ", "IN   449.50000 MHZ", "PL   D023", "TSQ  D023" },
    { "DEMO 3", "SOUTH HILL", "OUT  147.12000 MHZ", "IN   147.72000 MHZ", "PL   --", "TSQ  --" },
};
#define COUNT (sizeof(entries) / sizeof(entries[0]))

static unsigned current;
static bool redraw;

static void enter(void)
{
    current = 0;
    redraw = true;
}

static void leave(void) {}

static AppsResult_t key(KEY_Code_t k)
{
    if (k == KEY_ACT_EXIT) return APPS_EXIT;
    if (k == KEY_ACT_UP) current = current ? current - 1 : COUNT - 1;
    else if (k == KEY_ACT_DOWN) current = current + 1 == COUNT ? 0 : current + 1;
    else return APPS_STAY;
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
        Print(8, "DEMO DATA ONLY", COLOR_ACCENT);
        Print(9, "UP/DN BROWSE   EXIT", COLOR_DIM);
    }
    return APPS_STAY;
}

USER_APP("REPEATERBOOK", enter, key, tick, leave, "UP/DOWN  BROWSE\nEXIT     LEAVE\nDISPLAY ONLY");
