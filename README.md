# Wireless-tool-in-C

## Introduction
This project is writing wireless tool that can do the following in C:
 - Capture wireless frames
 - Build and send wireless frames

## Installation

Go to your working directory and clone this repository via `git clone` command.

```Bash
$ git clone https://github.com/david232818/wireless-tool-in-c.git
```

Then "wireless-tool-in-c" directory will be made in your working directory. Go to this repo directory and execute `make` command.

```Bash
$ cd wireless-tool-in-c
$ make
``` 

Above `make` command will compile the source and generate a elf file called "wltool" in bin directory. If this executable is generated, execute it with your wireless adapter name and its standard. You can get adapter name by using `dmesg` command.

```Bash
$ sudo ./bin/wltool < your wireless adapter name > < wireless standard name >
```

For example, like the following.

```Bash
$ sudo ./bin/wltool myadapter ieee80211
```

If you typed it correctly, the program will start capturing.
