#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <errno.h>
#include "bitmap.h"
#include "wlt_ieee80211.h"
#include "wlt.h"
#include "deps.h"

static int wlt_wdev_init(struct wireless_tool *wlt, void *info)
{
    int ret = -1;

    assert(wlt != NULL);

    if (info == NULL)
        goto out;

    wlt->w.dev.sockfd = deps_rawsockopen();
    if (wlt->w.dev.sockfd == -1)
        goto out;

    DEPS_PREPARE_INFO(wlt->w.info.name, info, WLT_W_INFO_NAME_SIZ);
    ret = 0;

out:
    wlt = NULL;
    info = NULL;
    return ret;
}

static void wlt_wdev_release(struct wireless_tool *wlt)
{
    assert(wlt != NULL);

    DEPS_CLOSE(wlt->w.dev.sockfd);
    memset(&(wlt->w), 0x00, sizeof(wlt->w));
}

static int wlt_wdev_setmode_monitor(struct wireless_tool *wlt)
{
    int ret = -1;

    assert(wlt != NULL);

    ret = deps_if_deactivate(wlt->w.dev.sockfd, wlt->w.info.name);
    if (ret == -1)
        goto out;

    ret = deps_iw_setmode_monitor(wlt->w.dev.sockfd, wlt->w.info.name);
    if (ret == -1)
        goto out;

    ret = deps_if_activate(wlt->w.dev.sockfd, wlt->w.info.name);
    if (ret == -1)
        goto out;

    ret = 0;

out:
    wlt = NULL;
    return ret;
}

static int wlt_wdev_setchann(struct wireless_tool *wlt, unsigned int chann)
{
    int ret = -1;

    assert(wlt != NULL);

    ret = deps_iw_setchann(wlt->w.dev.sockfd,
                           wlt->w.info.name,
                           WLT_IEEE80211_24_CHANN2FREQ_M(chann),
                           1);
    if (ret == -1)
        goto out;

    ret = 0;

out:
    wlt = NULL;
    return ret;
}

enum {
    WLT_IEEE80211_SAMPLE_SIZ = 75,
    WLT_IEEE80211_SAMPLE_MEMSIZ = 128
};

uint_least8_t *wlt_ieee80211_getsample_malloced(void)
{
    unsigned int i;
    uint_least8_t *sample = NULL;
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
    size_t pos = 0;

    sample = malloc(WLT_IEEE80211_SAMPLE_MEMSIZ);
    if (sample == NULL) {
        perror("malloc");
        goto out;
    }

    for (i = 0; i < WLT_IEEE80211_SAMPLE_SIZ; i++) {
        pos += bitmap_set8((int *) sample,
                           WLT_IEEE80211_SAMPLE_MEMSIZ,
                           buf[i],
                           pos);
    }

out:
    return sample;
}

static void wlt_ieee80211_deauth_attack(struct wireless_tool *wlt,
                                 uint_least8_t *bssid)
{
    int ret = -1;
    unsigned int i;
    struct wlt_ieee80211_frm *frame = NULL;
    uint_least8_t *sample = NULL;
    uint_least8_t ifaddr[6] = { 0, };

    assert(wlt != NULL);
    
    if (bssid == NULL)
        goto out;

    sample = wlt_ieee80211_getsample_malloced();
    if (sample == NULL)
        goto out;

    frame = malloc(sizeof(*frame));
    if (frame == NULL)
        goto out;

    wlt->ops->parser(sample, WLT_IEEE80211_SAMPLE_SIZ, frame);
    frame->type.mgmt.fc.ds = WLT_IEEE80211_FC_IBSS_BSS;
    frame->type.mgmt.fc.type = WLT_IEEE80211_FC_TYPE_MANAGEMENT;
    frame->type.mgmt.fc.subtype = WLT_IEEE80211_FC_SUBTYPE_DEAUTH;

    ret = deps_if_getaddr(wlt->w.dev.sockfd, wlt->w.info.name, ifaddr);
    if (ret == -1)
        goto out;

    for (i = 0; i < 6; i++) {
        frame->type.mgmt.addr1[i] = bssid[i];
        frame->type.mgmt.addr2[i] = ifaddr[i];
        frame->type.mgmt.addr3[i] = bssid[i];
        printf("%x ", ifaddr[i]);
    }
    putchar('\n');

    free(sample);
    free(frame);

out:
    bssid = NULL;
    sample = NULL;
    frame = NULL;
}

bool wlt_ieee80211_this_is_beacon(struct wlt_ieee80211_frm *frame)
{
    bool this_is_beacon = false;
    
    if (frame == NULL)
        goto out;

    switch (frame->type.mac.fc.type) {
    case WLT_IEEE80211_FC_TYPE_MANAGEMENT:
        break;
    default:
        goto out;
    }

    switch (frame->type.mac.fc.subtype & 0xf) {
    case WLT_IEEE80211_FC_SUBTYPE_ASSOC_REQ:
        break;
    case WLT_IEEE80211_FC_SUBTYPE_BEACON:
        break;
    default:
        goto out;
    }

    this_is_beacon = true;

out:
    return this_is_beacon;
}

static int wlt_ieee80211_ie_parser(void *buff,
                                   size_t octetlen,
                                   size_t currbitpos,
                                   struct wlt_ieee80211_frm *frame,
                                   unsigned int elesmax)
{
    int ret = -1;
    unsigned int i;
    size_t prevpos, pos = 0;

    assert(buff != NULL);
    assert(frame != NULL);

    prevpos = pos;
    for (i = 0; i < elesmax; i++) {
        pos += bitmap_get8(buff,
                           octetlen,
                           &(frame->payload.beacon.tlds[i].type),
                           currbitpos + pos);
        pos += bitmap_get8(buff,
                           octetlen,
                           &(frame->payload.beacon.tlds[i].len),
                           currbitpos + pos);
        pos += bitmap_getn(buff,
                           octetlen,
                           (int *) &(frame->payload.beacon.tlds[i].data[0]),
                           currbitpos + pos,
                           frame->payload.beacon.tlds[i].len << 3,
                           false);
        if ((2 + frame->payload.beacon.tlds[i].len) != ((pos - prevpos) >> 3))
            goto finish;

        prevpos += pos;
    }

finish:
    /* printf("octetlen: %d\n", octetlen); */
    /* printf("pos: %d\n", (currbitpos + pos) >> 3); */
    if ((octetlen - 1) <= ((currbitpos + pos) >> 3))
        ret = 0;

    buff = NULL;
    frame = NULL;
    return ret;
}

static int wlt_ieee80211_beacon_parser(void *buff,
                                       size_t octetlen,
                                       size_t currbitpos,
                                       struct wlt_ieee80211_frm *frame)
{
    int ret = -1;
    size_t pos = 0;

    assert(buff != NULL);
    assert(frame != NULL);

    pos = bitmap_get64(buff,
                       octetlen,
                       &(frame->subtype.beacon_hdr.tmstamp),
                       currbitpos,
                       true);
    pos += bitmap_get16(buff,
                        octetlen,
                        &(frame->subtype.beacon_hdr.interval),
                        currbitpos + pos,
                        true);
    pos += bitmap_get16(buff,
                        octetlen,
                        &(frame->subtype.beacon_hdr.capinfo),
                        currbitpos + pos,
                        true);
    if (WLT_IEEE80211_BEACON_HDR_SIZ != (pos >> 3))
        goto out;

    ret = wlt_ieee80211_ie_parser(buff,
                                  octetlen,
                                  currbitpos + pos,
                                  frame,
                                  WLT_IEEE80211_BEACON_TYPES_MAX);

out:
    buff = NULL;
    frame = NULL;
    return ret;
}

static int wlt_ieee80211_mgmt_parser(void *buff,
                                     size_t octetlen,
                                     size_t currbitpos,
                                     struct wlt_ieee80211_frm *frame)
{
    int ret = -1;
    size_t pos = 0;

    assert(buff != NULL);
    assert(frame != NULL);

    pos = bitmap_get16(buff,
                       octetlen,
                       (uint_least16_t *) &(frame->type.mgmt.fc),
                       currbitpos,
                       true);
    pos += bitmap_get16(buff,
                        octetlen,
                        &(frame->type.mgmt.durid),
                        currbitpos + pos,
                        true);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr1[0]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr1[1]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr1[2]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr1[3]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr1[4]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr1[5]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr2[0]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr2[1]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr2[2]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr2[3]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr2[4]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr2[5]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr3[0]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr3[1]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr3[2]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr3[3]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr3[4]),
                       currbitpos + pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(frame->type.mgmt.addr3[5]),
                       currbitpos + pos);
    pos += bitmap_get16(buff,
                        octetlen,
                        (uint_least16_t *) &(frame->type.mgmt.seqctl),
                        currbitpos + pos,
                        true);
    if (WLT_IEEE80211_MGMT_HDR_SIZ != (pos >> 3))
        goto out;

    switch (frame->type.mgmt.fc.subtype & 0xf) {
    case WLT_IEEE80211_FC_SUBTYPE_ASSOC_REQ:
        break;
    case WLT_IEEE80211_FC_SUBTYPE_BEACON:
        ret = wlt_ieee80211_beacon_parser(buff,
                                          octetlen,
                                          currbitpos + pos,
                                          frame);
        break;
    default:
        goto out;
    }

out:
    buff = NULL;
    frame = NULL;
    return ret;
}

static int wlt_ieee80211_mac_parser(void *buff,
                                    size_t octetlen,
                                    size_t currbitpos,
                                    struct wlt_ieee80211_frm *frame)
{
    int ret = -1;
    size_t pos = 0;
    
    assert(buff != NULL);
    assert(frame != NULL);

    pos = bitmap_get16(buff,
                       octetlen,
                       (uint_least16_t *) &(frame->type.mac.fc),
                       currbitpos,
                       true);
    if (2 != (pos >> 3))
        goto out;
    
    switch (frame->type.mac.fc.type) {
    case WLT_IEEE80211_FC_TYPE_MANAGEMENT:
        ret = wlt_ieee80211_mgmt_parser(buff,
                                        octetlen,
                                        currbitpos,
                                        frame);
        break;
    case WLT_IEEE80211_FC_TYPE_CONTROL:
        break;
    case WLT_IEEE80211_FC_TYPE_DATA:
        break;
    default:
        goto out;
    }

out:
    buff = NULL;
    frame = NULL;
    return ret;
}

static unsigned int wlt_ieee80211_radio_off(uint_least64_t present,
                                            unsigned int bitloc)
{
    unsigned int offtab[] = {
        8,	/* TSFT */
        1,	/* Flags */
        1,	/* Rate */
        2 + 2,	/* Channel: frequency + flags */
        1 + 1, /* FHSS: hop set + hop pattern */
        1,    /* Antenna signal */
        1,    /* Antenna noise */
        2,    /* Lock quality */
        2,    /* TX attenuation */
        2,    /* dB TX attenuation */
        1,    /* dBm TX power */
        1,    /* Antenna */
        1,    /* dB antenna signal */
        1,    /* dB antenna noise */
        2,    /* RX flags */
        2,    /* TX flags */
        1 + 1 + 1, /* MCS: known + flags + mcs */
        4 + 2 + 1 + 1, /*
                        * A-MPDU status:
                        *     reference number
                        *     + delimiter CRC value
                        *     + reserved
                        */
        2 + 1 + 4 + 1 + 1 + 1 + 2, /*
                                    * VHT:
                                    *     known
                                    *     + flags
                                    *     + bandwidth
                                    *     + mcs_nss[4]
                                    *     + coding
                                    *     + group_id
                                    *     + partial_aid
                                    */
        8 + 2 + 1 + 1, /*
                        * timestamp:
                        *     timestamp
                        *     + accuracy
                        *     + unit/position
                        *     + flags
                        */
        2 + 2 + 2 + 2 + 2 + 2, /*
                                * HE:
                                *    data1
                                *    + data2
                                *    + data3
                                *    + data4
                                *    + data5
                                *    + data6
                                */
        2 + 2 + 4 + 4, /*
                        * HE-MU:
                        *    flags1
                        *    + flags2
                        *    + RU_channel1[4]
                        *    + RU_channel2[4]
                        */
        2 + 2 + 1 + 1, /*
                        * HE-MU-other-user:
                        *    per_user_1
                        *    + per_user_2
                        *    + per_user_position
                        *    + per_user_known
                        */
        1,  /* 0-length-PSDU: type */
        2 + 2, /* L-SIG: data1 + data2 */
        

        /* [TODO] Add defined fields */
    };
    unsigned int off, i;
    uint_least64_t mask;

    off = 0;
    mask = 1;
    for (i = 0; i < bitloc; i++) {
        mask = (uint_least64_t) 1 << i;
        if (mask & present)
            off += offtab[i];
    }
    return off;
}

static struct wlt_ieee80211_radiotap_memoff {
    size_t memoff;
    size_t size;
} radiotap_memoffs[] = {
    { offsetof(struct wlt_ieee80211_radiotap_payload, tsft), 8 },
    { offsetof(struct wlt_ieee80211_radiotap_payload, flags), 1 },
    { offsetof(struct wlt_ieee80211_radiotap_payload, rate), 1 },
    { offsetof(struct wlt_ieee80211_radiotap_payload, channel), 4 },
    { offsetof(struct wlt_ieee80211_radiotap_payload, fhss), 2 },
    { offsetof(struct wlt_ieee80211_radiotap_payload, antsig), 1 }
};
    

static size_t
wlt_ieee80211_radiotap_parser(void *buff,
                              size_t octetlen,
                              struct wlt_ieee80211_radiotap *radiotap)
{
    struct wlt_ieee80211_radiotap_memoff *memoffp = radiotap_memoffs;
    uint_least64_t present = 0;
    size_t bitoff;
    size_t pos = 0;

    assert(buff != NULL);
    assert(radiotap != NULL);

    if (octetlen < WLT_IEEE80211_RADIOTAP_NOTEXTENDED_HDR_SIZ)
        goto out;

    pos = bitmap_get8(buff, octetlen, &(radiotap->header.ver), pos);
    pos += bitmap_get8(buff,
                       octetlen,
                       &(radiotap->header.pad),
                       pos);
    pos += bitmap_get16(buff,
                        octetlen,
                        &(radiotap->header.len),
                        pos,
                        true);
    pos += bitmap_get32(buff,
                        octetlen,
                        &(radiotap->header.present),
                        pos,
                        true);
    if ((radiotap->header.len > octetlen)
        ||
        (radiotap->header.len < WLT_IEEE80211_RADIOTAP_NOTEXTENDED_HDR_SIZ)) {
        pos = 0;
        goto out;
    }

    present = radiotap->header.present;
    if (WLT_IEEE80211_IS_RADIOTAP_PRESENCE_EXTENDED(present)) {
        pos += bitmap_get32(buff,
                            octetlen,
                            &(radiotap->header.extended),
                            pos,
                            true);
        present |= (uint_least64_t) radiotap->header.extended << 32;
        pos += 32;
    }

    for (bitoff = 0; bitoff < WLT_IEEE80211_RADIOTAP_BITOFF_MAX; bitoff++) {
        /* What if length field is correct but present is 0x0fffffff? */
        
        if (present & ((uint_least64_t) 1 << bitoff)) {
            /* printf("pos: %d\n", pos); */
            /* printf("memoff: %d\n", memoffp[bitoff].memoff); */
            /* printf("size: %d\n", memoffp[bitoff].size); */
            void *field = (char *) &(radiotap->payload)
                + memoffp[bitoff].memoff;
            pos += bitmap_getn(buff,
                               octetlen,
                               field,
                               pos,
                               memoffp[bitoff].size << 3,
                               false);
        }
    }

    pos = radiotap->header.len << 3;
    
out:
    buff = NULL;
    radiotap = NULL;
    return pos;
}

#if DEBUG
static void printieee80211(struct wlt_ieee80211_frm *frame)
{
    unsigned int i, j;
    void *type, *bssid;
    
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
}
#endif

static int wlt_ieee80211_parser(void *buff,
                                size_t octetlen,
                                void *frame)
{
    int ret = -1;
    struct wlt_ieee80211_frm *ieee80211_frame = frame;
    size_t pos = 0;

    if (buff == NULL || frame == NULL)
        goto out;

    pos = wlt_ieee80211_radiotap_parser(buff,
                                        octetlen,
                                        &(ieee80211_frame->radiotap));
    if (pos == 0)
        goto out;

    ret = wlt_ieee80211_mac_parser(buff,
                                   octetlen,
                                   pos,
                                   ieee80211_frame);
    /* if (ret == -1) */
    /*     goto out; */
    
    /* printieee80211(frame); */

out:
    buff = NULL;
    frame = NULL;
    ieee80211_frame = NULL;
    return ret;
}

static int wlt_ieee80211_parsed_pcap(struct wireless_tool *wlt,
                                     void *frame)
{
    unsigned char buff[WLT_IEEE80211_BUFSIZ];
    int ret = -1;
    struct wlt_ieee80211_frm *ieee80211_frame = frame;
    size_t bytes, octetlen;

    assert(wlt != NULL);

    memset(ieee80211_frame, 0x00, sizeof(*ieee80211_frame));
    memset(buff, 0x00, WLT_IEEE80211_BUFSIZ);

    bytes = deps_pcap(wlt->w.dev.sockfd, buff, WLT_IEEE80211_BUFSIZ);
    octetlen = ((bytes * CHAR_BIT) >> 3);
    ret = wlt_ieee80211_parser(buff, octetlen, ieee80211_frame);
    wlt = NULL;
    frame = NULL;
    return ret;
}

const struct wireless_tool_operations wlt_ieee80211_ops = {
    .wdev_init = wlt_wdev_init,
    .wdev_release = wlt_wdev_release,
    .wdev_setmode_monitor = wlt_wdev_setmode_monitor,
    .wdev_setchann = wlt_wdev_setchann,
    .parser = wlt_ieee80211_parser,
    .parsed_pcap = wlt_ieee80211_parsed_pcap
};
