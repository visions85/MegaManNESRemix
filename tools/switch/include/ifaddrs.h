/* The console's one network address as a list of interfaces (src/mm6_switch.c). */
#ifndef MM6_SWITCH_IFADDRS_H
#define MM6_SWITCH_IFADDRS_H
#include <sys/socket.h>
#include <net/if.h>
#ifndef IFF_UP                                          /* (hidden from files that ask for plain POSIX) */
#define IFF_UP 0x1
#define IFF_LOOPBACK 0x8
#endif
#ifdef __cplusplus
extern "C" {
#endif
struct ifaddrs {
    struct ifaddrs *ifa_next;
    char *ifa_name;
    unsigned int ifa_flags;
    struct sockaddr *ifa_addr, *ifa_netmask, *ifa_dstaddr;
    void *ifa_data;
};
int getifaddrs(struct ifaddrs **out);
void freeifaddrs(struct ifaddrs *list);
#ifdef __cplusplus
}
#endif
#endif
