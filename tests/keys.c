#include "../RepeaterBook-demo.c"

int main(void) {
    enter();
    assert(tick(true) == APPS_STAY);
    assert(!strcmp(position, "1/3") && !strcmp(screen[0], "DEMO 1"));
    assert(!strcmp(screen[3], "OUT  146.94000 MHZ"));
    assert(!strcmp(screen[4], "IN   146.34000 MHZ"));
    assert(!strcmp(screen[8], "DEMO DATA ONLY"));
    key(KEY_ACT_MENU);
    tick(false);
    assert(paints == 1);
    assert(key(KEY_ACT_UP) == APPS_STAY);
    tick(false);
    assert(!strcmp(position, "3/3") && !strcmp(screen[5], "PL   --"));
    key(KEY_ACT_DOWN);
    tick(false);
    assert(!strcmp(position, "1/3"));
    key(KEY_ACT_DOWN);
    tick(false);
    assert(!strcmp(position, "2/3") && !strcmp(screen[6], "TSQ  D023"));
    assert(key(KEY_ACT_EXIT) == APPS_EXIT);
    leave();
    enter();
    tick(false);
    assert(!strcmp(position, "1/3"));
    puts("Display and key tests passed");
    return 0;
}
