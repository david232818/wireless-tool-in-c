#include <stdio.h>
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
                       void *frame)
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
