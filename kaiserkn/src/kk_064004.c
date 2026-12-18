/* ROM 0x064004: allocate palette fade task via Kk_0028AA with table 0x0A2740, D0=0x83A0001F, D1=0x10040010. */
#include "kk_auto.h"

int Kk_064004(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 12u;                                   /* 0x064004 movem.l d0-d1/a0,-(a7) */
    int rc;

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->a[0]);

    r->d[0] = 0x83A0001Fu;                                         /* 0x064008 move.l #$83a0001f,d0 */
    r->d[1] = 0x10040010u;                                         /* 0x06400E move.l #$10040010,d1 */
    r->a[0] = 0x000A2000u + 0x0740u;                               /* 0x064014..0x06401A lea.l $a2000.l,a0 ; adda.w #$740,a0 */
    push_long(m, r, 0x00064024u);                                  /* 0x06401E jsr $28aa.l */
    rc = Kk_0028AA(m, r);
    if (rc < 0) {
        return rc;
    }

    sp = r->a[7];                                                  /* 0x064024 movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;
    r->a[7] += 4u;                                                 /* 0x064028 rts */
    return 0;
}
