#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include "deps.h"

int deps_rawsockopen(void)
{
    int sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sockfd == -1)
        fprintf(stderr, "socket: %s\n", strerror(errno));
    return sockfd;
}

int deps_if_deactivate(int sockfd, char *ifname)
{
    int ret = -1;
    struct ifreq ifr;

    if (ifname == NULL)
        goto out;

    strncpy(ifr.ifr_name, ifname, DEPS_IFNAMSIZ);
    ifr.ifr_flags |= ((short) ~0) & ~IFF_UP;
    ret = ioctl(sockfd, SIOCSIFFLAGS, &ifr);
    if (ret == -1) {
        fprintf(stderr, "ioctl: %s\n", strerror(errno));
        goto out;
    }

out:
    ifname = NULL;
    return ret;
}

int deps_if_activate(int sockfd, char *ifname)
{
    int ret = -1;
    struct ifreq ifr;

    if (ifname == NULL)
        goto out;

    strncpy(ifr.ifr_name, ifname, DEPS_IFNAMSIZ);
    ifr.ifr_flags |= ((short) ~0) & IFF_UP;
    ret = ioctl(sockfd, SIOCSIFFLAGS, &ifr);
    if (ret == -1) {
        fprintf(stderr, "ioctl: %s\n", strerror(errno));
        goto out;
    }

out:
    ifname = NULL;
    return ret;
}

int deps_if_getaddr(int sockfd, char *ifname, uint_least8_t *ifaddr)
{
    void *addrp;
    int ret = -1;
    unsigned int i, addrlen;
    struct ifreq ifr;

    memset(&ifr, 0x00, sizeof(ifr));
    strncpy(ifr.ifr_name, ifname, DEPS_IFNAMSIZ);
    ret = ioctl(sockfd, SIOCGIFADDR, &ifr);
    if (ret == -1) {
        perror("ioctl");
        goto out;
    }

    if (ifr.ifr_addr.sa_family == AF_INET) {
        addrlen = 4;
        addrp = ifr.ifr_addr.sa_data;
        addrp = &(((struct sockaddr_in *) addrp)->sin_addr.s_addr);
    } else {
        addrlen = 6;
        addrp = ifr.ifr_addr.sa_data;
        addrp = &(((struct sockaddr_in6 *) addrp)->sin6_addr.s6_addr);
    }

    for (i = 0; i < addrlen; i++)
        ifaddr[i] = *((uint_least8_t *) addrp + i);

out:
    ifname = NULL;
    ifaddr = NULL;
    return ret;
}

int deps_iw_setmode_monitor(int sockfd, char *ifname)
{
    int ret = -1;
    struct iwreq iwr;

    if (ifname == NULL)
        goto out;

    strncpy(iwr.ifr_ifrn.ifrn_name, ifname, DEPS_IFNAMSIZ);
    iwr.u.mode = IW_MODE_MONITOR;
    ret = ioctl(sockfd, SIOCSIWMODE, &iwr);
    if (ret == -1) {
        fprintf(stderr, "ioctl: %s\n", strerror(errno));
        goto out;
    }

out:
    ifname = NULL;
    return ret;
}

int deps_iw_setchann(int sockfd,
                     char *ifname,
                     unsigned int chann_m,
                     unsigned int chann_e)
{
    int ret = -1;
    struct iwreq iwr;

    strncpy(iwr.ifr_ifrn.ifrn_name, ifname, DEPS_IFNAMSIZ);
    iwr.u.freq.m = chann_m;
    iwr.u.freq.e = 1;
    ret = ioctl(sockfd, SIOCSIWFREQ, &iwr);
    if (ret == -1) {
        fprintf(stderr, "ioctl: %s\n", strerror(errno));
        goto out;
    }

    ret = 0;

out:
    ifname = NULL;
    return ret;
}

size_t deps_pcap(int sockfd, void *buff, size_t len)
{
    ssize_t ret = read(sockfd, buff, len);
    if (ret == -1) {
        fprintf(stderr, "read: %s\n", strerror(errno));
        ret = 0;
    }

    buff = NULL;
    return (size_t) ret;
}
