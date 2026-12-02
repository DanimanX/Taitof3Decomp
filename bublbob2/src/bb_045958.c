/* ROM 0x045958: draw the hurry-up/time-out text block at 0x610910, activate sprite A6,
 * and render the countdown seconds from A5-0x4280/A5-0x4080 via 0x00606A. */
#include "bb_auto.h"

int Bb_045958(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d0w, quot, rem;
    uint32_t d0l;

    push_long(m, r, 0x00084BF4u);                                        /* 0x045958 */
    push_word(m, r, 0x011Cu);                                            /* 0x04595E */
    push_long(m, r, 0x00610910u);                                        /* 0x045962 */
    push_long(m, r, 0x04596Eu);                                          /* 0x045968 jsr 0x01B434 */
    Bb_01B434_copy(m, r);
    r->a[7] += 10u;                                                      /* 0x04596E */
    if (!(rd8(m, a6) & 0x80u)) {                                         /* 0x045972-0x045976 */
        wr8(m, a6, 0x84u);                                               /* 0x045978-0x04599A */
        wr16(m, a6 + 6u, 0u);
        wr16(m, a6 + 0x0Au, 0u);
        wr16(m, a6 + 4u, 0x1140u);
        wr8(m, a6 + 0x0Eu, 0u);
        wr16(m, a6 + 0x10u, 0u);
        wr16(m, a6 + 0x12u, 0xF800u);
    }
    if (rd16(m, a5 + 0x184u) == 0x0501u) {                               /* 0x0459A0-0x0459A6 */
        d0w = rd16(m, a5 - 0x4280u);                                     /* 0x0459A8 */
    } else if (rd16(m, a5 + 0x186u) == 0x0501u) {                        /* 0x0459AE-0x0459B4 */
        /* 0x0459B6 (no capture reaches it yet, not counted) */
        d0w = rd16(m, a5 - 0x4080u);
    } else {
        d0w = (uint16_t)r->d[0];
    }
    if (d0w & 0x8000u)                                                   /* 0x0459BA-0x0459BC */
        d0l = 0u;                                                        /* 0x0459BE */
    else
        d0l = (uint32_t)(int32_t)(int16_t)d0w;                           /* 0x0459C0 ext.l d0 */
    quot = (uint16_t)(d0l / 0x3Cu);                                      /* 0x0459C2 divu.w #$3c,d0 */
    rem = (uint16_t)(d0l % 0x3Cu);
    r->d[0] = ((uint32_t)rem << 16) | quot;
    push_word(m, r, quot);                                               /* 0x0459C6 */
    push_word(m, r, 0x0Au);                                              /* 0x0459C8 */
    push_long(m, r, 0x0459D2u);                                          /* 0x0459CC jsr 0x00606A */
    if (Bb_00606A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                       /* 0x0459D2 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                         /* 0x0459D6 swap d0 */
    if ((uint16_t)r->d[0] == 0x3Bu) {                                    /* 0x0459D8-0x0459DC */
        if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
            rd8(m, a5 - 0x326Bu) == 2u) {                                /* 0x0459DE-0x0459F0 */
            wr16(m, a5 - 0x32B4u, 0x87u);                                /* 0x045A00 */
            push_word(m, r, 0x87u);                                      /* 0x045A06 */
            push_long(m, r, 0x045A10u);                                  /* 0x045A0A jsr 0x0F42E6 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                                               /* 0x045A10 */
        }
        /* 0x0459F2 (dead check #$8b vs #$87, branches out if reached) */
    }
    r->a[7] += 4u;                                                       /* 0x045A12 rts */
    return 0;
}
