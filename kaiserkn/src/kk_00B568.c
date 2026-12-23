/* ROM 0x00B568: animated fade-in sprite step (reads priority/offset table at 0x00B4EA, submits sprite via 0x003E3C, advances state to 0x00B590 when counter < 0). */
#include "kk_auto.h"

/* ROM 0x003E3C: insert a sprite entry into the priority-sorted linked list at A5-0x168. */
static int sKk_003E3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w = (uint16_t)r->d[0];
    uint16_t d4_w = (uint16_t)r->d[4];
    uint32_t a0, a1, d1;

    if (d0_w >= 0x1527u) {                                         /* 0x003E3C..0x003E40 */
        return -1;                                                 /* 0x003E1E (not counted: too many sprites, an endless loop of the game) */
    }
    if (rd8(m, a5 - 0x1E92u) != 0u) {                              /* 0x003E42..0x003E46 */
        /* 0x003E32 */
        r->a[7] += 4u;
        return 0;
    }

    a1 = a5 - 0x0168u;                                             /* 0x003E48 lea.l -$168(a5),a1 */
    r->a[1] = a1;
    if (a1 >= 0x00410C9Cu) {                                       /* 0x003E4C..0x003E52 */
        return -1;                                                 /* 0x003E28 (not counted: too many sprites, an endless loop of the game) */
    }

    push_long(m, r, 0x00003F5Au);                                  /* 0x003E54 pea.l $3f5a(pc) */
    for (;;) {
        a0 = a1;                                                   /* 0x003E58 movea.l a1,a0 */
        d1 = rd32(m, a0);                                          /* 0x003E5A move.l (a0),d1 */
        if (d1 == 0u) {                                            /* 0x003E5C beq.b $3e66 */
            break;
        }
        a1 = d1;                                                   /* 0x003E5E movea.l d1,a1 */
        if ((int16_t)d4_w > (int16_t)rd16(m, a1 + 0x0Eu)) {        /* 0x003E60..0x003E64 */
            break;
        }
    }

    a1 = rd32(m, a5 - 0x0164u);                                    /* 0x003E66 movea.l -$164(a5),a1 */
    wr32(m, a0, a1);                                               /* 0x003E6A move.l a1,(a0) */
    wr32(m, a1, d1);                                               /* 0x003E6C move.l d1,(a1)+ */
    a1 += 4u;
    wr16(m, a1, (uint16_t)r->d[2]);                                /* 0x003E6E move.w d2,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                                /* 0x003E70 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                                /* 0x003E72 move.w d5,(a1)+ */
    a1 += 2u;
    wr16(m, a1, d0_w);                                             /* 0x003E74 move.w d0,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->d[4]);                                          /* 0x003E76 move.l d4,(a1)+ */
    a1 += 4u;
    wr32(m, a1, rd32(m, r->a[7]));                                 /* 0x003E78 move.l (a7)+,(a1)+ */
    r->a[7] += 4u;
    a1 += 4u;
    wr32(m, a5 - 0x0164u, a1);                                     /* 0x003E7A move.l a1,-$164(a5) */

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = d1;
    r->a[7] += 4u;                                                 /* 0x003E7E rts */
    return 0;
}

int Kk_00B568(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d6_w = rd16(m, a6 + 4u);                              /* 0x00B568 move.w $4(a6),d6 */
    uint32_t d4 = rd32(m, 0x0000B4EAu + (uint32_t)((int32_t)(int16_t)d6_w * 2)); /* 0x00B56C move.l $b4ea(pc,d6.w*2),d4 */
    uint16_t d5_w = rd16(m, r->a[4] + 4u);                         /* 0x00B576 move.w $4(a4),d5 */
    uint16_t d0_w = rd16(m, r->a[3]);                              /* 0x00B57A move.w (a3),d0 */

    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6_w;
    d4 = (d4 & 0xFFFF0000u) | 0x0800u;                             /* 0x00B572 move.w #$800,d4 */
    r->d[4] = d4;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5_w;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;

    if (d0_w != 0u) {                                              /* 0x00B57C beq.b $b582 */
        int rc;
        push_long(m, r, 0x0000B582u);                              /* 0x00B57E jsr $3e3c.w */
        rc = sKk_003E3C(m, r);
        if (rc != 0) {
            return rc;
        }
    }

    d6_w = (uint16_t)(rd16(m, a6 + 4u) - 1u);                      /* 0x00B582 subq.w #$1,$4(a6) */
    wr16(m, a6 + 4u, d6_w);
    if ((int16_t)d6_w < 0) {                                       /* 0x00B586 bpl.b $b554 */
        /* 0x00B588 (not run in this copy, not counted here: validated in another file) */
        wr32(m, a6, 0x0000B590u);
    }
    r->a[7] += 4u;                                                 /* 0x00B554 / 0x00B58E rts */
    return 0;
}
