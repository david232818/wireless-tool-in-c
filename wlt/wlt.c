#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "wlt.h"

static int wdev_init(struct wireless_tool *wlt, void *info)
{
    puts("No wireless standard specified..");
    puts("This is dummy ops..");
    return -1;
}

static void wdev_release(struct wireless_tool *wlt)
{
    puts("No wireless standard specified..");
    puts("This is dummy ops..");
}

static int wdev_setmode(struct wireless_tool *wlt)
{
    puts("No wireless standard specified..");
    puts("This is dummy ops..");
    return -1;
}

static int wdev_setchann(struct wireless_tool *wlt, unsigned int chann)
{
    puts("No wireless standard specified..");
    puts("This is dummy ops..");
    return -1;
}

static int parser(void *buff, size_t octetlen, void *frame)
{
    puts("No wireless standard specified..");
    puts("This is dummy ops..");
    return -1;
}

static int parsed_pcap(struct wireless_tool *wlt,
                            struct wlt_ieee80211_frm *frm)
{
    puts("No wireless standard specified..");
    puts("This is dummy ops..");
    return -1;
}


struct wireless_tool_operations dummyops = {
    .wdev_init = wdev_init,
    .wdev_release = wdev_release,
    .wdev_setmode_monitor = wdev_setmode,
    .wdev_setchann = wdev_setchann,
    .parser = parser,
    .parsed_pcap = parsed_pcap
};

extern struct wireless_tool_operations wlt_ieee80211_ops;

struct wireless_tool *wlt_init(void *info, char *wstd)
{
    int ret;
    struct wireless_tool *wlt = NULL;
    struct wireless_tool_operations *wltops
        = (struct wireless_tool_operations *) &dummyops;

    if (info == NULL)
        goto out;

    if (strncmp(wstd, "ieee80211", strlen("ieee80211")) == 0)
        wltops = &wlt_ieee80211_ops;

    wlt = malloc(sizeof(*wlt));
    if (wlt == NULL) {
        perror("malloc");
        goto out;
    }

    wlt->ops = wltops;
    ret = wlt->ops->wdev_init(wlt, info);
    if (ret == 0)
        goto out;

/* out_release: */
    free(wlt);
    wlt = NULL;

out:
    info = NULL;
    wstd = NULL;
    return wlt;
}

void wlt_destroy(struct wireless_tool *wlt)
{
    if (wlt == NULL)
        return ;

    wlt->ops->wdev_release(wlt);
    free(wlt);
    wlt = NULL;
}
