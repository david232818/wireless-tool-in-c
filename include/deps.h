#ifndef __DEPS_H__
#define __DEPS_H__

#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <linux/if_ether.h>
#include <linux/if_packet.h>
#include <net/ethernet.h>
#include <linux/wireless.h>
#include <arpa/inet.h>

enum {
    DEPS_IFNAMSIZ = IFNAMSIZ
};

#define DEPS_CLOSE close
#define DEPS_PREPARE_INFO strncpy

int deps_rawsockopen(void);
int deps_if_deactivate(int sockfd, char *ifname);
int deps_if_activate(int sockfd, char *ifname);
int deps_if_getaddr(int sockfd, char *ifname, uint_least8_t *ifaddr);
int deps_iw_setmode_monitor(int sockfd, char *ifname);
int deps_iw_setchann(int sockfd,
                     char *ifname,
                     unsigned int chann_m,
                     unsigned int chann_e);
size_t deps_pcap(int sockfd, void *buff, size_t len);

#endif
