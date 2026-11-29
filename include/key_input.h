#ifndef KEY_INPUT_H
#define KEY_INPUT_H

// key codes
enum Key {
    KEY_UNKNOWN,
    KEY_ENTER,
    KEY_ESCAPE,
    KEY_SPACE,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_UP,
    KEY_DOWN,
    KEY_QUIT,
    KEY_POWER,
    KEY_1,
    KEY_2,
    KEY_3
};

// waits for a keypress and returns its key code
int read_key(void);

#endif
