#ifndef __WLT_IEEE80211_AP_H__
#define __WLT_IEEE80211_AP_H__

#include <stdint.h>
#include "ll.h"
#include "wlt_ieee80211.h"

struct wlt_ieee80211_ap {
    struct ll_node list;
    
    char name[WLT_IEEE80211_APNAM_SIZ];
    uint_least8_t bssid[6];
    int_least8_t antsig;
};

struct wlt_ieee80211_ap *wlt_ieee80211_ap_init(struct wlt_ieee80211_frm *frame);
void wlt_ieee80211_ap_add_tail(struct ll_node *aplist,
                               struct wlt_ieee80211_ap *ap);
int wlt_ieee80211_ap_search(struct ll_node *aplist,
                            struct wlt_ieee80211_ap *ap);
void wlt_ieee80211_printap(struct wlt_ieee80211_ap *ap);
void wlt_ieee80211_ap_destroy(void *p);

#endif
