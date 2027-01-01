/* ROM 0x0AA4E8: draw character-portrait/HUD sprite entries from tables 0x0AA640/0x0AA718 indexed by 0x41F875/0x41F874 via Pb_002A70. */
#include "pb_auto.h"

/* Push sprite args, call Pb_002A70 with ret_pc, and pop the 14-byte arg frame. */
static int call_002A70(const f3mem_t *m, f3regs_t *r, uint16_t slot, uint16_t pal, uint16_t y, uint16_t x, uint32_t spr, uint32_t ret_pc)
{
    int rc;
    push_word(m, r, slot);
    push_word(m, r, pal);
    push_word(m, r, y);
    push_word(m, r, x);
    push_word(m, r, 0x0000u);
    push_long(m, r, spr);
    push_long(m, r, ret_pc);
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;
    return 0;
}

int Pb_0AA4E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t entry_pc = r->pc;
    uint32_t a2 = r->a[2];
    uint32_t d0;
    uint16_t d0w, d3w = 0u, d4w = 0u, d5w;

    /* Dead-branch mid-routine entries (0x0AA51C/0x0AA52E) for impossible negative descriptor counts. */
    switch (entry_pc) {
    case 0x000AA51Cu:
        goto L_0AA51C;
    case 0x000AA52Eu:
        goto L_0AA52E;
    default:
        break;
    }

    if (rd8(m, 0x0041F875u) != 0u) {                /* 0x0AA4E8..0x0AA4EE tst.b $41f875.l; beq.b $aa4f8 */
        a2 = 0x000AA718u;                           /* 0x0AA4F0..0x0AA4F6 lea.l $aa718.l, a2; bra.b $aa4fe */
    } else {
        a2 = 0x000AA640u;                           /* 0x0AA4F8 lea.l $aa640.l, a2 */
    }
    r->a[2] = a2;

    d0 = (uint32_t)rd8(m, 0x0041F874u);             /* 0x0AA4FE..0x0AA500 moveq #0, d0; move.b $41f874.l, d0 */
    r->d[0] = d0;
    if ((uint8_t)d0 >= 8u) {                        /* 0x0AA506..0x0AA50A cmpi.b #$8, d0; bcc.w $aa628 */
        r->a[7] = sp + 4u;                          /* 0x0AA628 rts */
        return 0;
    }

    a2 = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0AA50E movea.l (a2, d0.w * 4), a2 */
    r->a[2] = a2;

    if (rd8(m, 0x0041F873u) == 1u) {                /* 0x0AA512..0x0AA51A cmpi.b #$1, $41f873.l; bne.b $aa52e */
    L_0AA51C:
        d0w = rd16(m, r->a[2]);                     /* 0x0AA51C move.w (a2), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {                     /* 0x0AA51E bmi.w $aa628 (game never reaches negative count) */
            goto exit_0AA628;
        }
        d3w = rd16(m, a2 + 2u);                     /* 0x0AA522 move.w $2(a2), d3 */
        d4w = 0u;                                   /* 0x0AA526..0x0AA52A move.w #$0, d4; bra.w $aa574 */
    } else {
    L_0AA52E:
        d0w = rd16(m, r->a[2]);                     /* 0x0AA52E move.w (a2), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {                     /* 0x0AA530 bmi.w $aa628 (game never reaches negative count) */
            goto exit_0AA628;
        }
        d3w = rd16(m, a2 + 4u);                     /* 0x0AA534 move.w $4(a2), d3 */
        if (rd16(m, 0x0041F76Cu) == 3u) {           /* 0x0AA538..0x0AA540 cmpi.w #$3, $41f76c.l; bne.b $aa570 */
            uint16_t w772 = rd16(m, 0x0041F772u);
            if (w772 == 0x001Au || w772 == 0x000Au) { /* 0x0AA542..0x0AA554 */
                if (rd8(m, 0x0041F87Cu) == 1u) {    /* 0x0AA556..0x0AA560 cmpi.b #$1,$41f87c.l; bne.b $aa570; bra.b $aa56c */
                    d3w = rd16(m, a2 + 2u);         /* 0x0AA56C move.w $2(a2), d3 */
                }
            } else if (rd8(m, 0x0041F85Eu) == 1u) { /* 0x0AA562..0x0AA56A */
                d3w = rd16(m, a2 + 2u);             /* 0x0AA56C move.w $2(a2), d3 */
            }
        }
        d4w = 2u;                                   /* 0x0AA570 move.w #$2, d4 */
    }

    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);
    a2 += 8u;                                       /* 0x0AA574 adda.l #$8, a2 */
    r->a[2] = a2;

    for (;;) {
        uint16_t d1w, d2w;
        uint32_t a1;
        uint8_t is_p1 = (rd8(m, 0x0041F873u) == 1u) ? 1u : 0u;
        int rc;

        push_long(m, r, r->d[0]);                   /* 0x0AA57A movem.l d0, -(a7) */
        push_long(m, r, a2);                        /* 0x0AA57E movem.l a2, -(a7) */
        a2 += (uint32_t)(int32_t)(int16_t)d4w;      /* 0x0AA582 adda.w d4, a2 */
        d1w = rd16(m, a2);                          /* 0x0AA584 move.w (a2), d1 */
        a2 = rd32(m, r->a[7]);                      /* 0x0AA586 movem.l (a7)+, a2 */
        r->a[7] += 4u;

        d2w = rd16(m, a2 + 4u);                     /* 0x0AA58A move.w $4(a2), d2 */
        a1 = rd32(m, a2 + 8u);                      /* 0x0AA58E movea.l $8(a2), a1 */
        d5w = rd16(m, a2 + 6u);                     /* 0x0AA592 move.w $6(a2), d5 */

        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] = a1;
        r->d[5] = set_word(r->d[5], d5w);
        r->a[2] = a2;

        if (d5w != 0u) {                            /* 0x0AA596 beq.b $aa5da */
            if (is_p1) {                            /* 0x0AA598..0x0AA5A0 cmpi.b #1,$41f873; bne $aa5be */
                rc = call_002A70(m, r, 0x0000u, d5w, d2w, d1w, a1, 0x000AA5B8u); /* 0x0AA5A2..0x0AA5BC */
            } else {
                rc = call_002A70(m, r, 0x0001u, d5w, d2w, d1w, a1, 0x000AA5D4u); /* 0x0AA5BE..0x0AA5D8 */
            }
        } else {
            if (is_p1) {                            /* 0x0AA5DA..0x0AA5E2 cmpi.b #1,$41f873; bne $aa600 */
                rc = call_002A70(m, r, 0x0000u, d3w, d2w, d1w, a1, 0x000AA5FAu); /* 0x0AA5E4..0x0AA5FE */
            } else {
                rc = call_002A70(m, r, 0x0001u, d3w, d2w, d1w, a1, 0x000AA616u); /* 0x0AA600..0x0AA616 */
            }
        }
        if (rc < 0) {
            return rc;
        }

        a2 += 0x0Cu;                                /* 0x0AA61A adda.l #$c, a2 */
        r->a[2] = a2;
        r->d[0] = rd32(m, r->a[7]);                 /* 0x0AA620 movem.l (a7)+, d0 */
        r->a[7] += 4u;

        d0w = (uint16_t)(r->d[0] & 0xFFFFu);
        if (d0w == 0u) {                            /* 0x0AA624 dbra d0, $aa57a */
            r->d[0] = set_word(r->d[0], 0xFFFFu);
            break;
        }
        d0w--;
        r->d[0] = set_word(r->d[0], d0w);
    }

exit_0AA628:
    if (entry_pc == 0x000AA51Cu || entry_pc == 0x000AA52Eu) {
        r->pc = 0x000AA628u;                        /* 0x0AA628 rts (seg exit before rts) */
        return 0;
    }
    r->a[7] = sp + 4u;                              /* 0x0AA628 rts */
    return 0;
}
