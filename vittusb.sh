function vittusb {
    LD_PRELOAD=~/.vittusb.so termux-usb -r -E -e "${*:2}" $1
}
