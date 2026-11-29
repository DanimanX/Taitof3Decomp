/* ROM 0x010274: final boot RAM test - word test of the 64 KiB Pivot RAM
 * (0x630000..0x63FFFF, 0x10000 bytes, 0x8000 words). Sets A0/A1/D0/A6 and
 * tail-jumps into the word-wide test loop at 0x0102C2: for every word it
 * writes 0xFFFF, 0xAAAA, 0x5555 and 0x0000 (0x5555 subtracted each pass, DBRA
 * D3 four times), reads each value back and hangs at 0x01032A on a mismatch,
 * with a watchdog write to 0x4A0000 before each store. Afterwards A0 =
 * 0x640000, D0 = 0, D1 = 0x..AAAB, D3 = 0xFFFF and control returns through
 * A6 (0x01028E, "jmp (a4)" of the boot chain). Pivot RAM is not part of the
 * capture image, so the exit registers are the observable result.
 */
#include "ea_auto.h"

int Ea_010274(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x00630000u;                         /* 0x010274 lea.l $630000.l,a0 */
    uint32_t a1 = 0x000103D5u;                         /* 0x01027A lea.l $103d5(pc),a1 */
    uint32_t d0 = 0x00010000u;                         /* 0x01027E move.l #$10000,d0 */
    uint32_t a6 = 0x0001028Eu;                         /* 0x010284 lea.l $1028e(pc),a6 */
    uint32_t d1 = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    uint32_t d2 = r->d[2];
    uint32_t d3 = 3u;

    /* 0x010288 jmp $102c2(pc) */

    for (;;) {                                         /* 0x0102C2 moveq #3,d3 ; move.w #$ffff,d1 */
        d3 = 3u;
        d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;
        for (;;) {                                     /* 0x0102C8 watchdog + store/verify */
            wr8(m, 0x004A0000u, 0x00u);                /* 0x0102C8 move.b #$0,$4a0000.l */
            /* 0x630000 pivot RAM is outside every array f3mem (and every
             * capture image): MAME's pivot RAM returns the word just stored,
             * so the read-back is served from the store. */
            wr16(m, a0, (uint16_t)d1);                 /* 0x0102D0 move.w d1,(a0) */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)d1;    /* 0x0102D2 move.w (a0),d2 */
            if ((uint16_t)d2 != (uint16_t)d1)          /* 0x0102D4 cmp.w d1,d2 ; 0x0102D6 beq */
                return -1;                             /* mismatch hangs at 0x01032A */
            d1 = (d1 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)d1 - 0x5555u);   /* 0x0102E4 subi.w #$5555,d1 */
            d3 = (d3 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)d3 - 1u);        /* 0x0102E8 dbra d3,$102c8 */
            if ((uint16_t)d3 != 0xFFFFu)
                continue;
            break;
        }
        a0 += 2u;                                      /* 0x0102EC addq.l #2,a0 */
        d0 -= 2u;                                      /* 0x0102EE subq.l #2,d0 */
        if (d0 == 0u)                                  /* 0x0102F0 bne.b $102c2 */
            break;
    }

    /* 0x0102F2 jmp (a6) : the boot chain continues at 0x01028E */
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
