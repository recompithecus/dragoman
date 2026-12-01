#ifndef PSX_PRESENT_SYNC_H
#define PSX_PRESENT_SYNC_H

/* Return host refreshes per guest frame. Preserve the legacy 1:1 window;
 * higher ratios use a tighter tolerance (including NTSC's 1000/1001 rate).
 * Bound the supported ratio to practical display refresh rates. */
static inline int psx_host_refresh_divisor(double guest_hz, double host_hz,
                                          int allow_divisor) {
    if (!(guest_hz > 0.0) || !(host_hz > 0.0)) return 0;
    if (host_hz >= guest_hz * 0.98 && host_hz <= guest_hz * 1.02) return 1;
    if (allow_divisor) {
        for (int divisor = 2; divisor <= 8; ++divisor) {
            const double expected = guest_hz * divisor;
            if (host_hz >= expected * 0.9989 && host_hz <= expected * 1.0011)
                return divisor;
        }
    }
    return 0;
}

/* Swap synchronization prevents tearing; the wall-clock pacer limits guest
 * speed. They need not have the same rate. A faster panel can synchronize
 * stock frames without becoming the guest's clock. A slower/unknown panel
 * cannot block every guest frame without slowing emulation.
 *
 * blocked covers interpolation's own scheduler, netplay, driver recovery,
 * and hosts whose swap blocking is unreliable. Mode 2 is the existing VRR
 * frame-generation mode, which uses immediate swaps. */
static inline int psx_present_sync_interval(int requested, int blocked,
                                           double guest_hz, double host_hz) {
    if (blocked || (requested != 1 && requested != -1))
        return 0;
    if (!(guest_hz > 0.0) || !(host_hz > 0.0))
        return 0;
    /* Same 2% tolerance as the frontend's host/guest cadence match. */
    return host_hz >= guest_hz * 0.98 ? requested : 0;
}

#endif
