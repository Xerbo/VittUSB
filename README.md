# VittUSB

Run libusb applications in Termux without modification.

VittUSB uses the Termux API request a file descriptor for the USB device then hooks various libusb functions to use the file descriptor. 

## Install

Before anything ensure you have [Termux:API](https://wiki.termux.com/wiki/Termux:API) installed, then:

```sh
cc vittusb.c -std=c11 -O2 -shared -fPIC -Wall -Wextra -Wpedantic -lusb-1.0 -o ~/.vittusb.so
cat vittush.sh >> ~/.bashrc
```

## Examples

Unmodified [rtl-sdr](https://github.com/osmocom/rtl-sdr) (rtl_adsb has to be disabled as it doesn't compile):

```sh
~ $ vittusb /dev/bus/usb/001/007 rtl_test
Found 1 device(s):
  0:  Realtek, RTL2838UHIDIR, SN: 00000001

Using device 0: Generic RTL2832U OEM
Found Rafael Micro R820T tuner
Supported gain values (29): 0.0 0.9 1.4 2.7 3.7 7.7 8.7 12.5 14.4 15.7 16.6 19.7 20.7 22.9 25.4 28.0 29.7 32.8 33.8 36.4 37.2 38.6 40.2 42.1 43.4 43.9 44.5 48.0 49.6 
[R82XX] PLL not locked!
Sampling at 2048000 S/s.

...
```

Unmodified [LimeSuite](https://github.com/myriadrf/LimeSuite):

```sh
~ $ vittusb /dev/bus/usb/001/006 "LimeUtil --make"
Make device 
  Device name: LimeSDR-Mini
  Expansion name: UNSUPPORTED
  Firmware version: 6
  Hardware version: 2
  Protocol version: 1
  Gateware version: 1
  Gateware revision: 30
  Gateware target: LimeSDR-Mini
  Serial number: ________________
  Free connection... OK
```
