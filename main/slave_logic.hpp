#ifndef SLAVE_LOGIC_HPP
#define SLAVE_LOGIC_HPP

#include <stdint.h>
#include <stdbool.h>
#include <string>

struct SlaveState {
    float   ist_werte[6];
    float   soll_werte[4];
    int32_t betriebs_modi[4];
    bool    schalter[6];       // [0]=Hauptschalter, [5]=Testbetrieb
    uint8_t error_code;        // 0 = Kein Fehler
    char    status_text[64];
};

class SlaveLogic {
public:
    static void init();
    static void tick_fast();
    static void tick_100ms();
    static void tick_1s();

    static SlaveState get_state();

    static void set_main_switch(bool on);
    static void set_test_mode(bool enabled);
    static void reset_to_defaults();
    static void trigger_telegram_test();
    static void send_telegram_async(const std::string& message);

private:
    static void load_from_nvs();
    static void save_to_nvs();
};

#endif // SLAVE_LOGIC_HPP


