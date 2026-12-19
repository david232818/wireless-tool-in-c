#ifndef __WLT_IEEE80211_H__
#define __WLT_IEEE80211_H__

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

enum {
    WLT_IEEE80211_BUFSIZ = 4096,
    WLT_IEEE80211_RADIOTAP_NOTEXTENDED_HDR_SIZ = 8,
    WLT_IEEE80211_RADIOTAP_EXTENDED_HDR_SIZ = 12,
    WLT_IEEE80211_RADIOTAP_EXTENDED_SIZ = 4,
    WLT_IEEE80211_MGMT_HDR_SIZ = 24,
    WLT_IEEE80211_BEACON_HDR_SIZ = 12,
    WLT_IEEE80211_ASSOC_REQ_HDR_SIZ = 4,
    WLT_IEEE80211_IE_HDR_SIZ = 2,
    WLT_IEEE80211_APNAM_SIZ = 32
};

enum {
    WLT_IEEE80211_RADIOTAP_TSFT_BITOFF = 0,
    WLT_IEEE80211_RADIOTAP_FLAGS_BITOFF = 1,
    WLT_IEEE80211_RADIOTAP_RATE_BITOFF,
    WLT_IEEE80211_RADIOTAP_CHANNEL_BITOFF,
    WLT_IEEE80211_RADIOTAP_FHSS_BITOFF,
    WLT_IEEE80211_RADIOTAP_ANTSIG_BITOFF,
    WLT_IEEE80211_RADIOTAP_BITOFF_MAX
};

struct wlt_ieee80211_radiotap_hdr {
    uint_least8_t ver;		/* Version */
    uint_least8_t pad;		/* Padding */
    uint_least16_t len;		/* Length */
    uint_least32_t present;
    uint_least32_t extended;
    /* uint8_t variable[]; */
};

struct wlt_ieee80211_radiotap_payload {
    uint_least64_t tsft;
    uint_least8_t flags;
    uint_least8_t rate;
    uint_least32_t channel;     /* [frequency][flags] */
    uint_least16_t fhss;         /* [hop set][hop pattern] */
    int_least8_t antsig;         /* antenna signal */

    /* User can add radiotap supported field */
};

struct wlt_ieee80211_radiotap {
    struct wlt_ieee80211_radiotap_hdr header;
    struct wlt_ieee80211_radiotap_payload payload;
};

#define WLT_IEEE80211_IS_RADIOTAP_PRESENCE_EXTENDED(present)  \
    (((present) >> 31) & 1)

#define WLT_IEEE80211_IS_RADIOTAP_ANTENNA_SIG_PRESENT(present)	\
    (((present) >> 5) & 1)

enum {
    WLT_IEEE80211_FC_TYPE_MANAGEMENT = 0x0,
    WLT_IEEE80211_FC_TYPE_CONTROL = 0x1,
    WLT_IEEE80211_FC_TYPE_DATA = 0x2,
    WLT_IEEE80211_FC_SUBTYPE_ASSOC_REQ = 0x0,
    WLT_IEEE80211_FC_SUBTYPE_BEACON = 0x8,
    WLT_IEEE80211_FC_SUBTYPE_DEAUTH = 0xc
};

enum {
    WLT_IEEE80211_FC_IBSS_BSS = 0,
    WLT_IEEE80211_FC_FROM_AP = 1,
    WLT_IEEE80211_FC_TO_AP = 2,
    WLT_IEEE80211_FC_WIRELESS_BRIDGE = 3
};

struct wlt_ieee80211_frm_ctl {
    uint_least16_t proto: 2,
	    type: 2,
	    subtype: 4,
	    ds: 2,		/* [tods][fromds] */
	    moreflag: 1,
	    retry: 1,
	    pwrmgmt: 1,
	    moredata: 1,
	    wep: 1,
	    order: 1;
};

struct wlt_ieee80211_seq_ctl {
    uint_least16_t fragnum: 4,
	    seqnum: 12;
};

/*
 * This header structure is for generic case. But in IEEE 802.11,
 * header structure varies by frame categories.
 */
struct wlt_ieee80211_mac_frm {
    struct wlt_ieee80211_frm_ctl fc;
    uint_least16_t durid;		/* Duration / ID */
    uint_least8_t addr1[6];
    uint_least8_t addr2[6];
    uint_least8_t addr3[6];
    struct wlt_ieee80211_seq_ctl seqctl;
    uint_least8_t addr4[6];
};

struct wlt_ieee80211_mac_trailer {
    uint_least32_t fcs;
};

struct wlt_ieee80211_mgmt_frm {
    /* header */
    struct wlt_ieee80211_frm_ctl fc;
    uint_least16_t durid;
    uint_least8_t addr1[6];
    uint_least8_t addr2[6];
    uint_least8_t addr3[6];
    struct wlt_ieee80211_seq_ctl seqctl;
};

struct wlt_ieee80211_tld {
    uint_least8_t type;		/* EID */
    uint_least8_t len;		/* Length */
    uint_least8_t data[256];		/* Data */
};

enum {
    WLT_IEEE80211_BEACON_TYPE_SSID = 0x00,
    WLT_IEEE80211_BEACON_TYPE_RATES = 0x01,
    WLT_IEEE80211_BEACON_TYPE_DS = 0x03, /* channel number */
    WLT_IEEE80211_BEACON_TYPE_TIM = 0x05, /* traffic indication map */
    WLT_IEEE80211_BEACON_TYPE_RSN = 0x30, /* robust security network */
    WLT_IEEE80211_BEACON_TYPE_EXTENDED_RATES = 0x32,
    WLT_IEEE80211_BEACON_TYPES_MAX = 6,
};

struct wlt_ieee80211_beacon_hdr {
    uint_least64_t tmstamp;		/* Timestamp */
    uint_least16_t interval;		/* Beacon interval */
    uint_least16_t capinfo;		/* Capability information */
};

struct wlt_ieee80211_beacon_payload {
    struct wlt_ieee80211_tld tlds[WLT_IEEE80211_BEACON_TYPES_MAX];
};

struct wlt_ieee80211_assoc_req {
    uint_least16_t capinfo;		/* Capability information */
    uint_least16_t interval;		/* Listening interval */
};

struct wlt_ieee80211_frm {
    struct wlt_ieee80211_radiotap radiotap;
    
    union {
        struct wlt_ieee80211_mac_frm mac;
        struct wlt_ieee80211_mgmt_frm mgmt;
    } type;

    union {
        struct wlt_ieee80211_beacon_hdr beacon_hdr;
        struct wlt_ieee80211_assoc_req assoc_req;
    } subtype;

    union {
        struct wlt_ieee80211_beacon_payload beacon;
    } payload;
};

/* IEEE 802.11 2.4GHz macros */

enum {
    WLT_IEEE80211_24_BASE_FREQ = 2407,
    WLT_IEEE80211_24_FREQ_INTERVAL = 5
};

#define WLT_IEEE80211_24_FREQ2CHANN(freq)           \
    (((freq) / 100000 - WLT_IEEE80211_24_BASE_FREQ) \
     / WLT_IEEE80211_24_FREQ_INTERVAL)

#define WLT_IEEE80211_24_CHANN2FREQ_M(chann)                            \
    (((chann) * WLT_IEEE80211_24_FREQ_INTERVAL + WLT_IEEE80211_24_BASE_FREQ) \
     * 100000)

#define WLT_IEEE80211_24_HOP_CHANN(currchan) (((currchan) + 1) % 13 + 1)

bool wlt_ieee80211_this_is_beacon(struct wlt_ieee80211_frm *frame);
uint_least8_t *wlt_ieee80211_getsample_malloced(void);

#endif
