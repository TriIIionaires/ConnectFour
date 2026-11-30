// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include <unistd.h>
#include <termios.h>
#include "key_input.h"

// reads one byte, gives up after 100ms
static int read_byte_timeout(void) {
    struct termios old_term, quick;
    unsigned char c;

    tcgetattr(STDIN_FILENO, &old_term);
    quick = old_term;
    quick.c_cc[VMIN]  = 0;
    quick.c_cc[VTIME] = 1;
    tcsetattr(STDIN_FILENO, TCSANOW, &quick);

    int n = read(STDIN_FILENO, &c, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &old_term);
    return n == 1 ? c : -1;
}

int read_key(void) {
    unsigned char c;

    if (read(STDIN_FILENO, &c, 1) != 1) return KEY_Q;

    if (c == '\n' || c == '\r') return KEY_ENTER;
    if (c == ' ') return KEY_SPACE;
    if (c == 'q' || c == 'Q') return KEY_Q;
    if (c == 'a' || c == 'A') return KEY_LEFT;
    if (c == 'd' || c == 'D') return KEY_RIGHT;
    if (c == 'p' || c == 'P') return KEY_P;
    if (c == '1') return KEY_1;
    if (c == '2') return KEY_2;
    if (c == '3') return KEY_3;
    if (c == 'y' || c == 'Y') return KEY_Y;
    if (c == 'n' || c == 'N') return KEY_N;

    if (c == 27) { // escape or arrow key
        int c1 = read_byte_timeout();
        if (c1 == -1) return KEY_ESCAPE;

        if (c1 == '[' || c1 == 'O') {
            switch (read_byte_timeout()) {
                case 'A': return KEY_UP;
                case 'B': return KEY_DOWN;
                case 'C': return KEY_RIGHT;
                case 'D': return KEY_LEFT;
            }
        }
    }

    return KEY_UNKNOWN;
}
