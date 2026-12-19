#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "ll.h"
#include "wlt_ieee80211.h"
#include "wlt_ieee80211_ap.h"

struct wlt_ieee80211_ap *wlt_ieee80211_ap_init(struct wlt_ieee80211_frm *frame)
{
    unsigned int i;
    void *bssid = NULL;
    struct wlt_ieee80211_ap *ap = NULL;
    bool beacon = false;

    if (frame == NULL)
        goto out;

    ap = malloc(sizeof(*ap));
    if (ap == NULL) {
        perror("malloc");
        goto out;
    }

    beacon = wlt_ieee80211_this_is_beacon(frame);
    if (!beacon)
        goto out_release;

    ap->antsig = frame->radiotap.payload.antsig;

    switch (frame->type.mac.fc.ds) {
    case WLT_IEEE80211_FC_IBSS_BSS:
        bssid = frame->type.mac.addr3;
        break;
    case WLT_IEEE80211_FC_FROM_AP:
        bssid = frame->type.mac.addr2;
        break;
    case WLT_IEEE80211_FC_TO_AP:
        bssid = frame->type.mac.addr1;
        break;
    case WLT_IEEE80211_FC_WIRELESS_BRIDGE:
        bssid = NULL;
        break;
    }

    for (i = 0; i < 6; i++)
        ap->bssid[i] = *((uint_least8_t *) bssid + i);

    switch (frame->type.mac.fc.subtype & 0xf) {
    case WLT_IEEE80211_FC_SUBTYPE_ASSOC_REQ:
        break;
    case WLT_IEEE80211_FC_SUBTYPE_BEACON:
        for (i = 0; i < WLT_IEEE80211_BEACON_TYPES_MAX; i++) {
            switch (frame->payload.beacon.tlds[i].type & 0xff) {
            case WLT_IEEE80211_BEACON_TYPE_SSID:
                strncpy(ap->name,
                        (char *) frame->payload.beacon.tlds[i].data,
                        WLT_IEEE80211_APNAM_SIZ);
                goto ssid_copied;
            default:
                break;
            }
        }
        break;
    default:
        break;
    }

ssid_copied:
    ll_node_init(&(ap->list), ap);
    goto out;

out_release:
    free(ap);
    ap = NULL;

out:
    frame = NULL;
    return ap;
}

void wlt_ieee80211_ap_add_tail(struct ll_node *aplist,
                               struct wlt_ieee80211_ap *ap)
{
    ll_node_add_tail(aplist, &(ap->list));
}

int wlt_ieee80211_ap_search(struct ll_node *aplist,
                            struct wlt_ieee80211_ap *ap)
{
    int ret = 0;

    LL_NODE_FOREACH(aplist) {
        struct wlt_ieee80211_ap *p = currp->obj;
        int i;

        for (i = 0; i < 6; i++)
            if (p->bssid[i] != ap->bssid[i])
                break;
        if (i == 6) {
            ret = !0;
            goto out;
        }
    }

out:
    aplist = NULL;
    ap = NULL;
    return ret;
}

void wlt_ieee80211_printap(struct wlt_ieee80211_ap *ap)
{
    int i;
    
    printf("%s ", ap->name);

    for (i = 0; i < 6; i++)
        printf("%02x:", ap->bssid[i]);
    putchar('\n');
}

void wlt_ieee80211_ap_destroy(void *p)
{
    struct wlt_ieee80211_ap *ap = p;

    if (p == NULL)
        return ;

    memset(ap, 0x00, sizeof(*ap));
    free(ap);
}
