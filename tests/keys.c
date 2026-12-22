#include "../RepeaterBook-demo.c"

int main(void) {
    enter();
    assert(tick(true) == APPS_STAY);
    assert(!strcmp(position, "1/3") && !strcmp(screen[0], "DEMO 1"));
    assert(!strcmp(screen[3], "OUT  146.94000 MHZ"));
    assert(!strcmp(screen[4], "IN   146.34000 MHZ"));
    assert(!strcmp(screen[7], "SHIFT -0.60000 MHZ"));
    assert(!strcmp(screen[8], "DEMO DATA ONLY"));
    assert(!strcmp(screen[9], "MENU TUNE   EXIT BACK"));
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
    assert(!strcmp(screen[7], "SHIFT +5.00000 MHZ"));
    assert(key(KEY_ACT_EXIT) == APPS_EXIT);
    leave();
    enter();
    tick(false);
    assert(!strcmp(position, "1/3"));
    assert(attempts == 0 && applied == 0);
    peeking = channel_mode = gVfo.wfm = true;
    gVfo.power = 2;
    gVfo.rx_tone = 885;
    busy = true;
    assert(key(KEY_ACT_MENU) == APPS_STAY);
    tick(false);
    assert(!strcmp(screen[9], "RADIO BUSY") && peeking && attempts == 0);
    busy = false;
    refuse = true;
    assert(key(KEY_ACT_MENU) == APPS_STAY);
    tick(false);
    assert(!strcmp(screen[9], "TUNE FAILED") && applied == 0);
    assert(channel_mode && gVfo.rx_tone == 885 && gVfo.freq == 0);

    refuse = false;
    peeking = true;
    assert(key(KEY_ACT_MENU) == APPS_EXIT);
    leave();
    assert(!channel_mode && !gVfo.wfm && gVfo.mod == MOD_FM && applied == 1);
    assert(gVfo.freq == 14694000 && gVfo.tx_freq == 14634000);
    assert(gVfo.tx_tone == 1000 && !gVfo.rx_tone && gVfo.power == 2);

    enter();
    key(KEY_ACT_DOWN);
    assert(key(KEY_ACT_MENU) == APPS_EXIT);
    leave();
    assert(gVfo.freq == 44450000 && gVfo.tx_freq == 44950000);
    assert(gVfo.tx_tone == 1 && gVfo.rx_tone == 1);
    enter();
    key(KEY_ACT_UP);
    assert(key(KEY_ACT_MENU) == APPS_EXIT);
    leave();
    assert(gVfo.freq == 14712000 && gVfo.tx_freq == 14772000);
    assert(!gVfo.tx_tone && !gVfo.rx_tone && applied == 3);

    Listing custom = entries[0];
    custom.decode = 1001;
    assert(tune(&custom) && applied == 3 && attempts == 4);
    custom.decode = 106;
    custom.error = "CHECK FREQUENCIES";
    assert(tune(&custom) && attempts == 4);
    custom.error = "";
    custom.tx = custom.rx;
    gVfo.rx_only = true;
    assert(!tune(&custom) && !gVfo.tx_freq && gVfo.rx_only);
    assert(gVfo.tx_tone == 1000 && gVfo.rx_tone == 106);
    puts("Display, selection and VFO tests passed");
    return 0;
}
