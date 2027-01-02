/* For tinyfiledialogs.c, which asks for a password in a terminal: there is none. */
#ifndef MM6_SWITCH_TERMIOS_H
#define MM6_SWITCH_TERMIOS_H
struct termios { unsigned c_lflag; unsigned char c_cc[20]; };
enum { VTIME = 5, VMIN = 6, ECHO = 8, ECHOE = 16, ECHOK = 32, ICANON = 2, TCSANOW = 0, TCSAFLUSH = 2 };
static inline int tcgetattr(int fd, struct termios *t) { (void)fd; (void)t; return -1; }
static inline int tcsetattr(int fd, int when, const struct termios *t) { (void)fd; (void)when; (void)t; return -1; }
#endif
