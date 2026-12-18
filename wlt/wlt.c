#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "wlt.h"

extern struct wireless_tool_operations dummyops;
extern struct wireless_tool_operations wlt_ieee80211_ops;

struct wireless_tool *wlt_init(void *info, char *wstd)
{
    int ret = -1;
    struct wireless_tool *wlt = NULL;
    struct wireless_tool_operations *wltops = &dummyops;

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
