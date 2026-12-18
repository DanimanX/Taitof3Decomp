/* ROM 0x003E34: subtract camera X/Y scroll (A5+0x616A, A5+0x616E) from D2/D3 and queue sprite node via 0x003E3C. */
#include "kk_auto.h"

int Kk_003E34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w = (uint16_t)((r->d[2] & 0xFFFFu) - rd16(m, a5 + 0x616Au)); /* 0x003E34 sub.w $616a(a5),d2 */
    uint16_t d3w = (uint16_t)((r->d[3] & 0xFFFFu) - rd16(m, a5 + 0x616Eu)); /* 0x003E38 sub.w $616e(a5),d3 */

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;

    /* Fall through into 0x003E3C */
    if ((uint16_t)(r->d[0] & 0xFFFFu) >= 0x1527u) {               /* 0x003E3C cmpi.w #$1527,d0 ; 0x003E40 bcc.b $3e1e */
        return -1;                                                 /* 0x003E1E (no capture reaches it yet, not counted) */
    }
    if (rd8(m, a5 - 0x1E92u) != 0u) {                              /* 0x003E42 tst.b -$1e92(a5) ; 0x003E46 bne.b $3e32 */
        r->a[7] += 4u;                                             /* 0x003E32 (no capture reaches it yet, not counted) */
        return 0;
    }
    r->a[1] = a5 - 0x0168u;                                        /* 0x003E48 lea.l -$168(a5),a1 */
    if (r->a[1] >= 0x00410C9Cu) {                                  /* 0x003E4C cmpa.l #$410c9c,a1 ; 0x003E52 bcc.b $3e28 */
        return -1;                                                 /* 0x003E28 (no capture reaches it yet, not counted) */
    }

    push_long(m, r, 0x00003F5Au);                                  /* 0x003E54 pea.l $3f5a(pc) */
    for (;;) {
        r->a[0] = r->a[1];                                         /* 0x003E58 movea.l a1,a0 */
        r->d[1] = rd32(m, r->a[0]);                                /* 0x003E5A move.l (a0),d1 */
        if (r->d[1] == 0u) {                                       /* 0x003E5C beq.b $3e66 */
            break;
        }
        r->a[1] = r->d[1];                                         /* 0x003E5E movea.l d1,a1 */
        if ((int16_t)(r->d[4] & 0xFFFFu) > (int16_t)rd16(m, r->a[1] + 0x0Eu)) { /* 0x003E60 cmp.w $e(a1),d4 ; 0x003E64 ble.b $3e58 */
            break;
        }
    }

    r->a[1] = rd32(m, a5 - 0x0164u);                               /* 0x003E66 movea.l -$164(a5),a1 */
    wr32(m, r->a[0], r->a[1]);                                     /* 0x003E6A move.l a1,(a0) */
    wr32(m, r->a[1], r->d[1]); r->a[1] += 4u;                      /* 0x003E6C move.l d1,(a1)+ */
    wr16(m, r->a[1], (uint16_t)(r->d[2] & 0xFFFFu)); r->a[1] += 2u;/* 0x003E6E move.w d2,(a1)+ */
    wr16(m, r->a[1], (uint16_t)(r->d[3] & 0xFFFFu)); r->a[1] += 2u;/* 0x003E70 move.w d3,(a1)+ */
    wr16(m, r->a[1], (uint16_t)(r->d[5] & 0xFFFFu)); r->a[1] += 2u;/* 0x003E72 move.w d5,(a1)+ */
    wr16(m, r->a[1], (uint16_t)(r->d[0] & 0xFFFFu)); r->a[1] += 2u;/* 0x003E74 move.w d0,(a1)+ */
    wr32(m, r->a[1], r->d[4]); r->a[1] += 4u;                      /* 0x003E76 move.l d4,(a1)+ */
    wr32(m, r->a[1], rd32(m, r->a[7])); r->a[7] += 4u; r->a[1] += 4u; /* 0x003E78 move.l (a7)+,(a1)+ */
    wr32(m, a5 - 0x0164u, r->a[1]);                                /* 0x003E7A move.l a1,-$164(a5) */
    r->a[7] += 4u;                                                 /* 0x003E7E rts */
    return 0;
}
