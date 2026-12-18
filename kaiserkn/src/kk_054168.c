/* ROM 0x054168: spawn task for ending/phase byte A5+0x631B via table 0x05418C and Kk_000C56 if non-zero. */
#include "kk_auto.h"

int Kk_054168(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint32_t a0;
    int rc;

    r->a[7] = sp - 12u;                                            /* 0x054168 movem.l a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    d0 = (uint32_t)rd8(m, a5 + 0x631Bu);                           /* 0x05416C..0x05416E moveq #$0,d0 ; move.b $631b(a5),d0 */
    d0 = (uint32_t)(uint16_t)(d0 << 2);                            /* 0x054172 lsl.w #$2,d0 */
    r->d[0] = d0;
    a0 = rd32(m, 0x0005418Cu + (int32_t)(int16_t)d0);              /* 0x054174 movea.l $5418c(pc,d0.w),a0 */
    r->a[0] = a0;

    if (d0 != 0u) {                                                /* 0x054178 beq.b $54186 (tests Z from lsl.w) */
        push_long(m, r, a0);                                       /* 0x05417A move.l a0,-(a7) */
        push_word(m, r, 0x0003u);                                  /* 0x05417C move.w #$3,-(a7) */
        push_long(m, r, 0x00054184u);                              /* 0x054180 jsr $c56.w */
        rc = Kk_000C56(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 6u;                                             /* 0x054184 addq.l #$6,a7 */
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                               /* 0x054186 movem.l (a7)+,a0-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                             /* 0x05418A rts */
    return 0;
}
