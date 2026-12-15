#ifndef __WLT_H__
#define __WLT_H__

#include "deps.h"
#include "wlt_ieee80211.h"

enum {
    WLT_W_INFO_NAME_SIZ = DEPS_IFNAMSIZ
};

struct wireless_tool_operations;

struct wireless_tool {
    struct {
        union {
            int sockfd;
            void *handle;
        } dev;

        union {
            char name[WLT_W_INFO_NAME_SIZ];
        } info;
    } w;

    struct wireless_tool_operations *ops;
};

struct wireless_tool_operations {
    int (*wdev_init)(struct wireless_tool *, void *);
    void (*wdev_release)(struct wireless_tool *);
    int (*wdev_setmode_monitor)(struct wireless_tool *);
    int (*wdev_setchann)(struct wireless_tool *, unsigned int chann);
    int (*parser)(void *, size_t, void *);
    int (*parsed_pcap)(struct wireless_tool *, struct wlt_ieee80211_frm *);
};

struct wireless_tool *wlt_init(void *info, char *wstd);
void wlt_destroy(struct wireless_tool *wlt);

#endif
