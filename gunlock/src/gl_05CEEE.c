/* ROM 0x05CEEE: if the timer at $36(a4) matches the word at the pointer $3c(a4),
 * or one of the 18 16-byte records at A4+0x60 is in use, queue the sprite pass
 * 0x5CF2E with D0 = ($10(a4) >> 8) + 0x100 via 0x02941E; else clear the object
 * word (a4) and return. */
#include "gl_auto.h"

int Gl_05CEEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[4] + 0x3Cu);                /* 0x05CEEE movea.l $3c(a4), a0 */
    uint16_t d0 = rd16(m, r->a[4] + 0x36u);                 /* 0x05CEF2 move.w $36(a4), d0 */
    uint16_t d1;
    int found = 0;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == rd16(m, a0)) {                                /* 0x05CEF6 cmp.w (a0), d0 ; bne */
        found = 1;
    } else {
        wr32(m, r->a[4] + 0x04u, 0x0005CF18u);              /* 0x05CF10 move.l #$5cf18, $4(a4) */
        a0 = r->a[4] + 0x60u;                               /* 0x05CF18 lea.l $60(a4), a0 */
        d1 = 0x0011u;                                       /* 0x05CF1C moveq #$11, d1 */
        do {                                                /* 0x05CF1E..0x05CF26 */
            if (rd8(m, a0) != 0u) { found = 1; break; }     /* 0x05CF1E tst.b (a0) / bne */
            a0 += 0x10u;                                    /* 0x05CF22 lea.l $10(a0), a0 */
        } while (--d1 != 0xFFFFu);                          /* 0x05CF26 dbra d1, $5cf1e */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if (!found) {                                       /* 0x05CF2A clr.w (a4) ; rts */
            wr16(m, r->a[4], 0u);
            r->a[0] = a0;
            r->a[7] += 4u;
            return 0;
        }
    }
    (void)found;

    r->d[0] = (uint32_t)((int32_t)rd32(m, r->a[4] + 0x10u) >> 8); /* 0x05CEFC..0x05CF00 move.l $10(a4),d0 ; asr.l #8,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x0100u); /* 0x05CF02 addi.w #$100, d0 */
    r->a[0] = 0x0005CF2Eu;                                  /* 0x05CF06 lea.l $5cf2e(pc), a0 */
    return Gl_02941E(m, r);                                 /* 0x05CF0A jmp $2941e.l */
}
