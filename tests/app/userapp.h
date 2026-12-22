#include <stdbool.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
typedef enum { KEY_ACT_EXIT, KEY_ACT_UP, KEY_ACT_DOWN, KEY_ACT_MENU } KEY_Code_t;
typedef enum { APPS_EXIT, APPS_STAY } AppsResult_t;
enum { COLOR_TEXT, COLOR_ACCENT, COLOR_DIM };
#define USER_APP(name, enter, key, tick, leave, help) typedef int app_test_marker

static char screen[10][22], position[12];
static int paints;
static void Clear(const char *title, const char *index) {
    assert(!strcmp(title, "REPEATERBOOK"));
    assert(strlen(index) < sizeof(position));
    memcpy(position, index, strlen(index)+1);
    memset(screen, 0, sizeof(screen));
    paints++;
}
static void Print(int row, const char *text, int color) {
    (void)color;
    assert(row >= 0 && row < 10 && strlen(text) <= 21);
    memcpy(screen[row], text, strlen(text)+1);
}
static char *Put(char *out, const char *s) {
    memcpy(out, s, strlen(s)+1);
    return out + strlen(s);
}
static char *PutInt(char *out, int i) {
    char buf[12];
    snprintf(buf, sizeof(buf), "%d", i);
    return Put(out, buf);
}
