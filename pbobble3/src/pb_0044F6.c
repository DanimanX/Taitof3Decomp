/* ROM 0x0044F6: return 0 or -1 based on D0 bit 15 after sending EEPROM EWDS (0x100, 10 bits) via 0x00466A, returning via jmp (A0). */
#include "pb_auto.h"

/* partial 0x00466A: bit-bang D1+1 bits of D0 to 0x4079E6/0x4A0013, deassert CS, and return via jmp (A6). */
static int sub_00466A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint8_t latch = (uint8_t)(rd8(m, 0x004079E6u) | 0x10u); /* 0x00466A bset.b #$4, $4079e6.l */

    wr8(m, 0x004079E6u, latch);
    wr8(m, 0x004A0013u, latch);                     /* 0x004672 move.b $4079e6.l, $4a0013.l */

    do {                                            /* 0x00467C..0x0046C8 */
        uint8_t bit = (uint8_t)((d0 >> (d1w & 31u)) & 1u); /* 0x00467C btst.l d1, d0 */
        latch &= (uint8_t)~0x08u;                   /* 0x004680 / 0x00469C bclr.b #$3, $4079e6.l */
        if (bit != 0u) {                            /* 0x00467E bne.b $469c */
            latch |= 0x04u;                         /* 0x0046A4 bset.b #$2, $4079e6.l */
        } else {
            latch &= (uint8_t)~0x04u;               /* 0x004688 bclr.b #$2, $4079e6.l */
        }
        wr8(m, 0x004079E6u, latch);
        wr8(m, 0x004A0013u, latch);                 /* 0x004690 / 0x0046AC move.b $4079e6.l, $4a0013.l */

        latch |= 0x08u;                             /* 0x0046B6 bset.b #$3, $4079e6.l */
        wr8(m, 0x004079E6u, latch);
        wr8(m, 0x004A0013u, latch);                 /* 0x0046BE move.b $4079e6.l, $4a0013.l */

        d1w = (uint16_t)(d1w - 1u);                 /* 0x0046C8 dbra d1, $467c */
    } while (d1w != 0xFFFFu);

    r->d[1] = set_word(r->d[1], d1w);
    if ((d0 & 0x80000000u) != 0u) {                 /* 0x0046CC..0x0046CE add.l d0, d0 ; bcc.b $471e */
        /* 0x0046D0..0x00471C (no capture reaches it yet, not counted; reads 0x4A0001) */
        return -1;
    }
    d0 <<= 1;
    if ((d0 & 0x80000000u) != 0u) {                 /* 0x00471E..0x004720 add.l d0, d0 ; bcc.b $4760 */
        /* 0x004722..0x00475E (no capture reaches it yet, not counted; polls 0x4A0001) */
        return -1;
    }
    d0 <<= 1;

    latch &= (uint8_t)~0x10u;                       /* 0x004760 bclr.b #$4, $4079e6.l */
    wr8(m, 0x004079E6u, latch);
    wr8(m, 0x004A0013u, latch);                     /* 0x004768 move.b $4079e6.l, $4a0013.l */

    r->d[0] = d0;
    r->pc = r->a[6];                                /* 0x004772 jmp (a6) */
    return 0;
}

int Pb_0044F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0u;                               /* 0x0044F6 lea.l $0.w, a1 */
    int rc;

    if ((r->d[0] & 0x8000u) != 0u) {                /* 0x0044FA..0x0044FE andi.w #$8000, d0 ; beq.b $4502 */
        a1 = 0xFFFFFFFFu;                           /* 0x004500 subq.l #$1, a1 */
    }
    r->a[1] = a1;

    r->d[0] = 0x00000100u;                          /* 0x004502 move.l #$100, d0 */
    r->d[1] = 0x00000009u;                          /* 0x004508 moveq #$9, d1 */
    r->a[6] = 0x00004514u;                          /* 0x00450A lea.l $4514(pc), a6 */
    rc = sub_00466A(m, r);                          /* 0x00450E jmp $466a.l */
    if (rc < 0) {
        return rc;
    }

    r->d[0] = r->a[1];                              /* 0x004514 move.l a1, d0 */
    r->pc = r->a[0];                                /* 0x004516 jmp (a0) */
    return 0;
}
