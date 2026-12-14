/**
 * VittUSB - run libusb applications in Termux without modification
 * Copyright (c) 2026 Xerbo
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <dlfcn.h>
#include <libusb-1.0/libusb.h>
#include <stdio.h>
#include <stdlib.h>

typedef void (*libusb_close_t)(libusb_device_handle *);

libusb_device_handle *dev_handle_ = NULL;

__attribute__((constructor)) void constructor(void) {
    // libusb_init fails without this
    libusb_set_option(NULL, LIBUSB_OPTION_NO_DEVICE_DISCOVERY);
}

ssize_t libusb_get_device_list(libusb_context *ctx, libusb_device ***list) {
    char *termux_usb_fd = getenv("TERMUX_USB_FD");
    if (termux_usb_fd == NULL) {
        fprintf(stderr, "TERMUX_USB_FD must be set\n");
        abort();
    }

    if (dev_handle_ != NULL) {
        libusb_close(dev_handle_);
    }
    if (libusb_wrap_sys_device(ctx, atoi(termux_usb_fd), &dev_handle_) == LIBUSB_SUCCESS) {
        *list = (struct libusb_device **)calloc(1, sizeof(struct libusb_device *));
        *list[0] = libusb_ref_device(libusb_get_device(dev_handle_));

        return 1;
    }

    *list = NULL;
    return 0;
}

// Returns previously opened handle
int libusb_open(libusb_device *dev, libusb_device_handle **dev_handle) {
    (void)dev;

    if (dev_handle_ != NULL) {
        *dev_handle = dev_handle_;
        return LIBUSB_SUCCESS;
    }

    return LIBUSB_ERROR_OTHER;
}

void libusb_close(libusb_device_handle *dev_handle) {
    (void)dev_handle;

    libusb_close_t impl = (libusb_close_t)dlsym(RTLD_NEXT, "libusb_close");
    impl(dev_handle_);
    dev_handle_ = NULL;
}
