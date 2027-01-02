/* libnx's own, with what other systems' netinet/in.h brings along. */
#ifndef MM6_SWITCH_NETINET_IN_H
#define MM6_SWITCH_NETINET_IN_H
#include <sys/types.h>
#include <sys/time.h>
#include <sys/socket.h>
#include_next <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#ifdef __cplusplus
extern "C"
#endif
int usleep(useconds_t);                                 /* (hidden from files that ask for plain POSIX) */
#endif
