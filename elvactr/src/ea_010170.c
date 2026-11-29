/* ROM 0x010170: first boot RAM test - byte test of the whole 128 KiB Work
 * RAM (0x400000..0x41FFFF, 0x20000 bytes). It sets A0/A1/D0/A6 and tail-jumps
 * into the byte-wide test loop at 0x010290, which for every byte writes 0xFF,
 * 0xAA, 0x55 and 0x00 (0x55 subtracted each pass, DBRA D3 four times), reading
 * each value back and hanging at 0x010326 on a mismatch; the outer loop
 * restarts D3/D1 per byte. A watchdog write to 0x4A0000 precedes each store.
 * After the last byte A0 = 0x420000, D0 = 0, D1 = 0x..AB, D3 = 0xFFFF and the
 * loop returns through A6 (0x01018A, the next block).
 */
#include "ea_auto.h"

int Ea_010170(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x00400000u;                         /* 0x010170 lea.l $400000.l,a0 */
    uint32_t a1 = 0x00010332u;                         /* 0x010176 lea.l $10332(pc),a1 */
    uint32_t d0 = 0x00020000u;                         /* 0x01017A move.l #$20000,d0 */
    uint32_t a6 = 0x0001018Au;                         /* 0x010180 lea.l $1018a(pc),a6 */
    uint32_t d1 = (r->d[1] & 0xFFFFFF00u) | 0xFFu;
    uint32_t d2 = r->d[2];
    uint32_t d3 = 3u;

    /* 0x010184 jmp $10290(pc) */

    for (;;) {                                         /* 0x010290 moveq #3,d3 ; move.b #$ff,d1 */
        d3 = 3u;
        d1 = (d1 & 0xFFFFFF00u) | 0xFFu;
        for (;;) {                                     /* 0x010296 watchdog + store/verify */
            wr8(m, 0x004A0000u, 0x00u);                /* 0x010296 move.b #$0,$4a0000.l */
            wr8(m, a0, (uint8_t)d1);                   /* 0x01029E move.b d1,(a0) */
            d2 = (d2 & 0xFFFFFF00u) | rd8(m, a0);      /* 0x0102A0 move.b (a0),d2 */
            if ((uint8_t)d2 != (uint8_t)d1)            /* 0x0102A2 cmp.b d1,d2 ; 0x0102A4 beq */
                return -1;                             /* mismatch hangs at 0x010326 */
            d1 = (d1 & 0xFFFFFF00u) |
                 (uint8_t)((uint8_t)d1 - 0x55u);       /* 0x0102B2 subi.b #$55,d1 */
            d3 = (d3 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)d3 - 1u);        /* 0x0102B6 dbra d3,$10296 */
            if ((uint16_t)d3 != 0xFFFFu)
                continue;
            break;
        }
        a0 += 1u;                                      /* 0x0102BA addq.l #1,a0 */
        d0 -= 1u;                                      /* 0x0102BC subq.l #1,d0 */
        if (d0 == 0u)                                  /* 0x0102BE bne.b $10290 */
            break;
    }

    /* 0x0102C0 jmp (a6) : the routine continues at 0x01018A */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[6] = a6;
    r->a[7] = sp;                                      /* no rts: the chain goes on */
    return 0;
}
