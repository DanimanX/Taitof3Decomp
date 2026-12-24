/* ROM 0x04D22A: task body clearing 48 slots at A5+0x5798 and updating odd/even halves each frame */
#include "kk_auto.h"

int Kk_04D22A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    switch (r->pc) {
    case 0x04D23Cu: goto L_04D23C;
    case 0x0004D22Au: goto L_04D22A;
    case 0x0004D244u: goto L_04D244;
    case 0x0004D258u: goto L_04D258;
    default: return -1;
    }

L_04D22A:
    r->a[6] = r->a[5] + 0x5798u;                                /* 0x04D22A lea.l $5798(a5), a6 */
    r->d[7] = 0x2Fu;                                            /* 0x04D22E moveq #$2f, d7 */
    r->d[6] = 0xFFFFFFFFu;                                      /* 0x04D230 moveq #$ff, d6 */
    do {
        wr16(m, r->a[6], (uint16_t)r->d[6]);                    /* 0x04D232 move.w d6, (a6) */
        r->a[6] += 0x20u;                                       /* 0x04D234 lea.l $20(a6), a6 */
        d7w = (uint16_t)r->d[7];                                /* 0x04D238 dbra d7, $4d232 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(d7w - 1u);
    } while (d7w != 0u);

L_04D23C:
    push_word(m, r, 0x0001u);                                   /* 0x04D23C move.w #$1, -(a7) */
    push_long(m, r, 0x0004D244u);                               /* 0x04D240 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04D244:
    r->a[7] += 2u;                                              /* 0x04D244 addq.l #$2, a7 */
    r->d[7] = 0x17u;                                            /* 0x04D246 moveq #$17, d7 */
    r->a[6] = r->a[5] + 0x5798u;                                /* 0x04D248 lea.l $5798(a5), a6 */
    push_long(m, r, 0x0004D250u);                               /* 0x04D24C jsr $4d264(pc) */
    {
        int rc = Kk_04D264(m, r);
        if (rc != 0) return rc;
    }
    push_word(m, r, 0x0001u);                                   /* 0x04D250 move.w #$1, -(a7) */
    push_long(m, r, 0x0004D258u);                               /* 0x04D254 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04D258:
    r->a[7] += 2u;                                              /* 0x04D258 addq.l #$2, a7 */
    r->d[7] = 0x17u;                                            /* 0x04D25A moveq #$17, d7 */
    r->a[6] = r->a[5] + 0x57B8u;                                /* 0x04D25C lea.l $57b8(a5), a6 */
    push_long(m, r, 0x0004D23Cu);                               /* 0x04D260 pea.l $4d23c(pc) */
    {
        int rc = Kk_04D264(m, r);
        if (rc != 0) return rc;
    }
    goto L_04D23C;
}
