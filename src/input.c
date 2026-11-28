// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <signal.h>
#include "input.h"

static struct termios orig_term;
static int term_saved = 0;

static void restore_terminal(void) {
    if (term_saved)
        tcsetattr(STDIN_FILENO, TCSANOW, &orig_term);
}

static void handle_sigint(int sig) {
    (void)sig;
    restore_terminal();
    _exit(1);
}

void enable_raw_mode(void) {
    tcgetattr(STDIN_FILENO, &orig_term);     // save current settings
    term_saved = 1;
    atexit(restore_terminal);                // restore on normal exit
    signal(SIGINT, handle_sigint);           // restore on Ctrl+C

    struct termios raw = orig_term;
    raw.c_lflag &= ~(ICANON | ECHO);         // no waiting for Enter, no echo
    raw.c_cc[VMIN]  = 1;                     // read() returns after 1 character
    raw.c_cc[VTIME] = 0;                     // no timeout
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

// Waits for one keypress. Returns column 0-6 for keys 1-7, or -1 to quit (q / EOF).
int read_column(void) {
    char c;
    while (read(STDIN_FILENO, &c, 1) == 1) {
        if (c >= '1' && c <= '7') return c - '1';
        if (c == 'q') return -1;
        // any other key is ignored
    }
    return -1;
}
