#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <poll.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "energy_pulse_ioctl.h"

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : "/dev/energy-pulse";
    struct pollfd descriptor;
    int device = open(path, O_RDONLY | O_CLOEXEC);

    if (device < 0) {
        fprintf(stderr, "open %s: %s\n", path, strerror(errno));
        return 1;
    }

    descriptor.fd = device;
    descriptor.events = POLLIN;
    puts("Waiting for GPIO pulses; press Ctrl+C to stop.");
    for (;;) {
        uint64_t pulses = 0;
        int ready = poll(&descriptor, 1, -1);
        if (ready < 0) {
            if (errno == EINTR)
                continue;
            fprintf(stderr, "poll: %s\n", strerror(errno));
            break;
        }
        if (ioctl(device, ENERGY_PULSE_IOC_GET, &pulses) != 0) {
            fprintf(stderr, "ioctl: %s\n", strerror(errno));
            break;
        }
        printf("pulses=%" PRIu64 "\n", pulses);
        fflush(stdout);
    }

    close(device);
    return 1;
}
