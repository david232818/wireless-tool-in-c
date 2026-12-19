#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "bitmap.h"
#include "ll.h"
#include "wlt_ieee80211.h"
#include "wlt_ieee80211_ap.h"
#include "wlt.h"

static void printieee80211(struct wlt_ieee80211_frm *frame)
{
    unsigned int i, j;
    void *bssid;
    
    assert(frame != NULL);

    puts("\n---[ Radiotap");
    printf("Version: %02x\n", frame->radiotap.header.ver);
    printf("Padding: %02x\n", frame->radiotap.header.pad);
    printf("Length: %04x\n", frame->radiotap.header.len);
    printf("Present: %08x\n", frame->radiotap.header.present);

    printf("Flags: %02x\n", frame->radiotap.payload.flags);
    printf("Rate: %02x\n", frame->radiotap.payload.rate);
    printf("Channel: %08x\n", frame->radiotap.payload.channel);
    printf("Antenna signal: %d\n", frame->radiotap.payload.antsig);

    puts("\n---[ IEEE 802.11");
    printf("Frame control: %04x\n",
           *((uint_least16_t *) &(frame->type.mac.fc)));

    switch (frame->type.mac.fc.type) {
    case WLT_IEEE80211_FC_TYPE_MANAGEMENT:
        printf("Duration id: %04x\n", frame->type.mgmt.durid);
        break;
    case WLT_IEEE80211_FC_TYPE_CONTROL:
        break;
    case WLT_IEEE80211_FC_TYPE_DATA:
        break;
    }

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

    /* for (i = 0; i < 6; i++) */
    /*     printf("%x ", frame->type.mac.addr1[i]); */
    /* for (i = 0; i < 6; i++) */
    /*     printf("%x ", frame->type.mac.addr2[i]); */
    /* for (i = 0; i < 6; i++) */
    /*     printf("%x ", frame->type.mac.addr3[i]); */
    printf("BSSID: ");
    for (i = 0; i < 6; i++)
        printf("%02x ", *((uint_least8_t *) bssid + i));
    putchar('\n');

    switch (frame->type.mac.fc.subtype & 0xf) {
    case WLT_IEEE80211_FC_SUBTYPE_ASSOC_REQ:
        break;
    case WLT_IEEE80211_FC_SUBTYPE_BEACON:
        puts("\n---[ Beacon");
        printf("Timestamp: %016lx\n", frame->subtype.beacon_hdr.tmstamp);
        printf("Interval: %02x\n", frame->subtype.beacon_hdr.interval);
        printf("capinfo: %04x\n", frame->subtype.beacon_hdr.capinfo);

        for (i = 0; i < WLT_IEEE80211_BEACON_TYPES_MAX; i++) {
            switch (frame->payload.beacon.tlds[i].type & 0xff) {
            case WLT_IEEE80211_BEACON_TYPE_SSID:
                printf("SSID: %s\n",
                       (char *) frame->payload.beacon.tlds[i].data);
                break;
            case WLT_IEEE80211_BEACON_TYPE_RATES:
                printf("Supported rates: ");
                for (j = 0; j < frame->payload.beacon.tlds[i].len; j++)
                    printf("%02x ", frame->payload.beacon.tlds[i].data[j]);
                putchar('\n');
                break;
            case WLT_IEEE80211_BEACON_TYPE_DS:
                printf("Channel number (DS): ");
                for (j = 0; j < frame->payload.beacon.tlds[i].len; j++)
                    printf("%02x ", frame->payload.beacon.tlds[i].data[j]);
                putchar('\n');
                break;
            case WLT_IEEE80211_BEACON_TYPE_TIM:
                printf("Traffic Indication Map: ");
                for (j = 0; j < frame->payload.beacon.tlds[i].len; j++)
                    printf("%02x ", frame->payload.beacon.tlds[i].data[j]);
                putchar('\n');
                break;
            default:
                break;
            }
        }
        break;
    default:
        break;
    }

    frame = NULL;
    bssid = NULL;
}

static void printieee80211ap(struct wlt_ieee80211_frm *frame)
{
    unsigned int i;
    void *bssid;
    bool beacon = false;
    
    assert(frame != NULL);

    beacon = wlt_ieee80211_this_is_beacon(frame);
    if (!beacon)
        return ;

    if (frame->radiotap.payload.antsig >= 0)
        return ;

    printf("\nAntenna signal: %d\n", frame->radiotap.payload.antsig);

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

    /* for (i = 0; i < 6; i++) */
    /*     printf("%x ", frame->type.mac.addr1[i]); */
    /* for (i = 0; i < 6; i++) */
    /*     printf("%x ", frame->type.mac.addr2[i]); */
    /* for (i = 0; i < 6; i++) */
    /*     printf("%x ", frame->type.mac.addr3[i]); */
    printf("BSSID: ");
    for (i = 0; i < 6; i++)
        printf("%02x ", *((uint_least8_t *) bssid + i));
    putchar('\n');

    switch (frame->type.mac.fc.subtype & 0xf) {
    case WLT_IEEE80211_FC_SUBTYPE_ASSOC_REQ:
        break;
    case WLT_IEEE80211_FC_SUBTYPE_BEACON:
        for (i = 0; i < WLT_IEEE80211_BEACON_TYPES_MAX; i++) {
            switch (frame->payload.beacon.tlds[i].type & 0xff) {
            case WLT_IEEE80211_BEACON_TYPE_SSID:
                printf("SSID: %s\n",
                       (char *) frame->payload.beacon.tlds[i].data);
                return ;
            default:
                break;
            }
        }
        break;
    default:
        break;
    }

    frame = NULL;
    bssid = NULL;
}

static int tester(void)
{
    int i;
    struct wireless_tool *wlt;
    struct wlt_ieee80211_frm *frame;
    uint_least8_t buf[] = {
        0x00, 0x00, 0x12, 0x00,
        0x2e, 0x48, 0x00, 0x00,
        0x00, 0x02, 0x6c, 0x09,
        0xa0, 0x00, 0xc9, 0x00,
        0x00, 0x00,
        0x80, 0x00, 0x00, 0x00,
        0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0x00, 0x11,
        0x22, 0x33, 0x44, 0x55,
        0x00, 0x11, 0x22, 0x33,
        0x44, 0x55, 0x10, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x64, 0x00, 0x11, 0x04,
        0x00, 0x06, 0x4d, 0x79,
        0x57, 0x69, 0x46, 0x69,
        0x01, 0x08, 0x82, 0x84,
        0x8b, 0x96, 0x0c, 0x12,
        0x18, 0x24, 0x03, 0x01,
        0x06
    };
    uint_least8_t packet[128] = { 0, };
    size_t pos, len;

    frame = malloc(sizeof(*frame));
    if (frame == NULL)
        return -1;

    pos = 0;
    len = 128;
    for (i = 0; i < (57 + 18); i++)
        pos += bitmap_set8((int *) packet, len, buf[i], pos);

    for (i = 0; i < (57 + 18); i++)
        printf("%x ", packet[i]);
    putchar('\n');

    wlt = wlt_init("wlx588694f7cb14", "ieee80211");
    if (wlt == NULL)
        return -1;

    wlt->ops->parser(packet, 57 + 18, frame);

    wlt_destroy(wlt);
    free(frame);
    wlt = NULL;
    frame = NULL;
    return 0;
}

static int wsniffer(char *ifname, char *wstd)
{
    int ret = -1;
    int found = 0;
    struct wireless_tool *wlt = NULL;
    struct wlt_ieee80211_frm *frame = NULL;
    struct wlt_ieee80211_ap *ap = NULL;
    struct ll_node aplist;

    if (ifname == NULL || wstd == NULL)
        goto out;

    /* wlt = wlt_init("wlx588694f7cb14", "ieee80211"); */
    wlt = wlt_init(ifname, wstd);
    if (wlt == NULL)
        goto out;

    frame = malloc(sizeof(*frame));
    if (frame == NULL)
        goto out_release;

    ret = wlt->ops->wdev_setmode_monitor(wlt);
    if (ret == -1)
        goto out_release;

    LL_HEAD_NODE_INIT(&aplist);

    while (1) {
        wlt->ops->parsed_pcap(wlt, frame);
        /* printieee80211ap(frame); */
        /* printf("Antenna signal: %d\n", frm.radiotap.payload.antsig); */
        /* printieee80211(&frm); */

        ap = wlt_ieee80211_ap_init(frame);
        if (ap == NULL)
            continue;
        
        found = wlt_ieee80211_ap_search(&aplist, ap);
        if (!found) {
            wlt_ieee80211_ap_add_tail(&aplist, ap);
            wlt_ieee80211_printap(ap);
            continue;
        }

        wlt_ieee80211_ap_destroy(ap);
        ap = NULL;
    }

out_release:
    ll_node_clear(&aplist, wlt_ieee80211_ap_destroy);
    wlt_destroy(wlt);
    free(frame);

out:
    wlt = NULL;
    frame = NULL;
    ifname = NULL;
    wstd = NULL;
    return ret;
}

enum {
    PROGNAME = 0,
    IFNAME = 1,
    WSTDNAME,
    ARGSMAX
};

int main(int argc, char *argv[])
{
    int ret;

    if (argc != ARGSMAX) {
        fprintf(stderr,
                "Usage: sudo %s < wireless adapter name > < wireless standard name >\n",
                argv[PROGNAME]);
        return -1;
    }

    ret = wsniffer(argv[IFNAME], argv[WSTDNAME]);
    return ret;
}
