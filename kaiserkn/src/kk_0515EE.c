/* ROM 0x0515EE: process a debug menu input, redraw the selection, and dispatch the chosen action. */
#include "kk_auto.h"

int Kk_0515EE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t selection_addr = a5 + 0x62FAu;
    uint32_t selection = rd32(m, selection_addr);
    uint16_t repeat = 0;
    int8_t direction = -1;
    int rc;

    /* 0x0515EE jumps to 0x05177A. */
    wr8(m, a5 + 0x6300u, 0xFFu);                             /* 0x05177A */
    r->a[0] = a5 + 0x138Au;                                  /* 0x051780 */
    const uint8_t previous = rd8(m, r->a[0] + 1u);
    const uint8_t current = rd8(m, r->a[0]);

    if ((previous & 1u) == 0u) {                             /* 0x051784, 0x05178A */
        direction = 0;
        wr8(m, a5 + 0x6300u, 0u);                           /* 0x0517A4 */
    } else if ((previous & 2u) == 0u) {                      /* 0x05178E, 0x051794 */
        direction = 1;
        wr8(m, a5 + 0x6300u, 1u);                           /* 0x0517BE */
    }

    /* 0x0517AA and 0x0517C4 are byte tests, so bit numbers 8 and 9 wrap. */
    if (direction >= 0 && (current & (1u << direction)) == 0u) {
        const uint8_t held = rd8(m, 0x41630Au);              /* 0x0517D8, 0x0517DE, 0x0517E2 */
        repeat = (uint16_t)(rd16(m, a5 + 0x62FEu) + 1u);     /* 0x0517E8, 0x051800 */
        if (repeat == (held == 0u ? 0x1Eu : 6u)) {          /* 0x0517EC, 0x0517F2, 0x051804, 0x05180A */
            if (held == 0u) {
                wr8(m, a5 + 0x630Au, 0xFFu);                /* 0x0517F4, 0x0517FA */
            }
            repeat = 0;                                     /* 0x05180C, 0x051812 */
        }
    }
    wr16(m, a5 + 0x62FEu, repeat);                           /* 0x051798, 0x0517B2, 0x0517CC, 0x051812 */

    /* 0x05179E jumps to the selection dispatch at 0x0515F4. */
    if (repeat != 0u || direction >= 0) {                   /* 0x0515F4–0x051608 */
        if (repeat == 0u) {
            wr32(m, a5 + 0x6302u, selection);               /* 0x051728, 0x051752 */
            if (direction == 0) {
                r->a[1] = selection;                        /* 0x05172E */
                if (rd16(m, r->a[1]) == 0u) {               /* 0x051732, 0x051734 */
                    selection = rd32(m, a5 + 0x62F6u);      /* 0x051738, 0x05173E */
                } else {
                    selection -= 0x10u;                     /* 0x051744, 0x05174C */
                }
            } else {
                selection += 0x10u;                         /* 0x051758 */
                r->a[1] = selection;                        /* 0x051760 */
                if ((int16_t)rd16(m, r->a[1]) < 0) {        /* 0x051764, 0x051766 */
                    r->a[1] = 0x4161A6u;                   /* 0x05176A */
                    selection = r->a[1];                    /* 0x051770 */
                }
            }
            wr32(m, selection_addr, selection);
        }

        r->a[1] = rd32(m, a5 + 0x6302u);                    /* 0x051624 */
        wr16(m, a5 + 0x6314u, 1u);                          /* 0x051628 */
        push_long(m, r, 0x051634u);                         /* 0x05162E */
        rc = Kk_05187A(m, r);
        if (rc < 0) {
            return rc;
        }
        wr8(m, a5 + 0x6312u, 4u);                           /* 0x051634 */
        push_long(m, r, 0x051640u);                         /* 0x05163A */
        rc = Kk_051854(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[1] = selection;                                /* 0x051640 */
        r->a[0] = 0x051978u;                                /* 0x051644 */
        push_long(m, r, 0x051650u);                         /* 0x05164A */
        rc = Kk_05187A(m, r);
        if (rc < 0) {
            return rc;
        }
        wr8(m, a5 + 0x6312u, 0x12u);                        /* 0x051650 */
        push_long(m, r, 0x05165Cu);                         /* 0x051656 */
        rc = Kk_051854(m, r);
        if (rc < 0) {
            return rc;
        }
    } else {
        wr8(m, a5 + 0x630Au, 0u);                           /* 0x051662, 0x051668 */
    }

    r->a[0] = a5 + 0x138Au;                                  /* 0x05160E, 0x05166E */
    if ((previous & 0x10u) != 0u || (current & 0x10u) == 0u) { /* 0x051672–0x051680 */
        /* 0x051614 (no capture reaches it yet, not counted). Wait for the next frame. */
        return -1;
    }

    r->a[1] = selection;                                    /* 0x051686 */
    wr8(m, a5 + 0x6312u, 0x0Eu);                            /* 0x05168A */
    push_long(m, r, 0x051696u);                             /* 0x051690 */
    rc = Kk_051854(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[0] = selection;                                    /* 0x051696 */
    const uint32_t action = rd32(m, r->a[0] + 8u);            /* 0x05169A */
    if (action == 0u) {                                     /* 0x05169E, 0x0516A2 */
        /* 0x0516AE (no capture reaches it yet, not counted). Wait for the next frame. */
        return -1;
    }

    r->d[0] = set_word(r->d[0], 1u);                         /* 0x0516B4 */
    r->a[1] = 0x4161A6u;                                    /* 0x0516B8 */
    r->a[2] = a5 + 0x138Au;                                  /* 0x0516BE, 0x0516FC */
    if ((previous & 0x20u) != 0u) {                          /* 0x051700, 0x051706 */
        /* 0x0516C4 (no capture reaches it yet, not counted). Animated erase across frames. */
        return -1;
    }

    r->a[2] = 0x4161A6u;                                    /* 0x051708 */
    do {
        wr16(m, a5 + 0x6314u, 0x19u);                        /* 0x05170E */
        push_long(m, r, 0x05171Au);                         /* 0x051714 */
        rc = Kk_051854(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[2] += 0x10u;                                   /* 0x05171A */
    } while ((int32_t)rd32(m, r->a[2]) >= 0);                /* 0x05171E–0x051722 */

    r->a[0] = action;                                       /* 0x0516A8 */
    if (action == 0x051B30u) {                               /* 0x0516AC, 0x051B30 */
        wr8(m, a5 + 0x13CBu, 0xFFu);                        /* 0x005600: Debug Start sets the debug flag. */
    } else if (action != 0x051970u) {
        /* 0x0095C2, 0x0478C8 (no capture reaches these actions yet, not counted). */
        return -1;
    }
    r->a[7] += 4u;                                          /* 0x051970 or 0x005604 */
    return 0;
}
