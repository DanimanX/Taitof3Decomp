/* ROM 0x094C68: draw character-select background tilemap 0x27F74 via 0x08A73E and text via Pb_0053A0, then advance step. */
#include "pb_auto.h"

/* ROM 0x08A85A: tile RLE block at A0 across (D3+1)x(D4+1) grid in tile RAM layer 0x613000 with strides D6 and palette D5. */
static int sub_08A85A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x08A85A move.w d1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A85C swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]); /* 0x08A85E move.w d3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A860 swap d0 */

    for (;;) {
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x08A862 move.w d1 <- d0 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A864 swap d0 */
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]); /* 0x08A866 move.w d3 <- d0 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A868 swap d0 */

        for (;;) {
            uint32_t save_sp = r->a[7] - 8u;
            uint16_t col, row;

            r->a[7] = save_sp;                      /* 0x08A86A movem.l d1-d2, -(a7) */
            wr32(m, save_sp + 0u, r->d[1]);
            wr32(m, save_sp + 4u, r->d[2]);

            push_word(m, r, 0u);                    /* 0x08A86E clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x08A870 clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x08A872 clr.w -(a7) */
            push_word(m, r, (uint16_t)r->d[5]);     /* 0x08A874 move.w d5, -(a7) */

            col = (uint16_t)((uint16_t)r->d[1] << 2); /* 0x08A876 asl.w #$2, d1 */
            row = (uint16_t)((uint16_t)r->d[2] << 7); /* 0x08A878 asl.w #$7, d2 */
            col = (uint16_t)(col + row);            /* 0x08A87A add.w d2, d1 */
            r->d[2] = set_word(r->d[2], row);
            r->d[1] = (uint32_t)(int32_t)(int16_t)col + 0x00613000u; /* 0x08A87C..0x08A87E */

            push_long(m, r, r->d[1]);               /* 0x08A884 move.l d1, -(a7) */
            push_long(m, r, r->a[0]);               /* 0x08A886 move.l a0, -(a7) */
            push_long(m, r, 0x0008A88Eu);           /* 0x08A888 jsr $53a0.l */
            rc = Pb_0053A0(m, r);
            if (rc < 0) {
                return rc;
            }
            r->a[7] += 16u;                         /* 0x08A88E lea.l $10(a7), a7 */

            r->d[1] = rd32(m, save_sp + 0u);        /* 0x08A892 movem.l (a7)+, d1-d2 */
            r->d[2] = rd32(m, save_sp + 4u);
            r->a[7] += 8u;

            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[6])); /* 0x08A896 add.w d6, d1 */
            if ((uint16_t)r->d[3] == 0u) {          /* 0x08A898 dbra d3, $8a86a */
                r->d[3] = set_word(r->d[3], 0xFFFFu);
                break;
            }
            r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));
        }

        r->d[6] = (r->d[6] << 16) | (r->d[6] >> 16); /* 0x08A89C swap d6 */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + r->d[6])); /* 0x08A89E add.w d6, d2 */
        r->d[6] = (r->d[6] << 16) | (r->d[6] >> 16); /* 0x08A8A0 swap d6 */
        if ((uint16_t)r->d[4] == 0u) {              /* 0x08A8A2 dbra d4, $8a862 */
            r->d[4] = set_word(r->d[4], 0xFFFFu);
            break;
        }
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));
    }

    r->a[7] += 4u;                                  /* 0x08A8A6 rts */
    return 0;
}

/* ROM 0x08A73E: dispatch RLE tile block drawer for layer index D0.w using strides from (A0). */
static int sub_08A73E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x08A73E link.w a6, #$fffe */
    uint32_t a0 = r->a[0];
    uint32_t d6;
    uint32_t target;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = a6_frame - 2u;

    d6 = (uint16_t)(rd8(m, a0 + 1u) + 1u);          /* 0x08A742..0x08A748 */
    d6 <<= 16;                                      /* 0x08A74A swap d6 */
    d6 |= (uint16_t)(rd8(m, a0) + 1u);              /* 0x08A74C..0x08A74E */
    d6 = (d6 << 16) | (d6 >> 16);                   /* 0x08A750 swap d6 */
    r->d[6] = d6;

    target = rd32(m, 0x0008A760u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u); /* 0x08A752 */
    push_long(m, r, 0x0008A758u);
    switch (target) {
    case 0x0008A770u:
        /* 0x0008A770 (no capture reaches it yet, not counted) */
        if (Pb_08A770(m, r) < 0) {
            return -1;
        }
        break;
    case 0x0008A7BEu:
        /* 0x0008A7BE (no capture reaches it yet, not counted) */
        if (Pb_08A7BE(m, r) < 0) {
            return -1;
        }
        break;
    case 0x0008A85Au:
        if (sub_08A85A(m, r) < 0) {
            return -1;
        }
        break;
    default:
        return -1;
    }

    r->a[7] = a6_frame;                             /* 0x08A75A unlk a6 */
    r->a[6] = rd32(m, a6_frame);
    r->a[7] = sp + 4u;                              /* 0x08A75C rts */
    return 0;
}

int Pb_094C68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[0] = 0x00027F74u;                          /* 0x094C68 lea.l $27f74.l, a0 */
    r->d[0] = 3u;                                   /* 0x094C6E moveq #$3, d0 */
    r->d[1] = 0u;                                   /* 0x094C70 moveq #$0, d1 */
    r->d[2] = 0u;                                   /* 0x094C72 moveq #$0, d2 */
    r->d[3] = 0x0Fu;                                /* 0x094C74 moveq #$f, d3 */
    r->d[4] = 0x0Fu;                                /* 0x094C76 moveq #$f, d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0020u;    /* 0x094C78 move.w #$20, d5 */
    push_long(m, r, 0x00094C82u);                   /* 0x094C7C jsr $8a73e.l */
    if (sub_08A73E(m, r) < 0) {
        return -1;
    }

    if (rd16(m, 0x001FFFFEu) == 1u) {               /* 0x094C82..0x094C8A cmpi.w #$1, $1ffffe.l ; bne.b $94cac */
        /* 0x094C8C..0x094CA8 (no capture reaches it yet, not counted) */
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0x01A2u);
        push_long(m, r, 0x00612004u);
        push_long(m, r, 0x00027F7Cu);
        push_long(m, r, 0x00094CA8u);
        if (Pb_0053A0(m, r) < 0) {
            return -1;
        }
        r->a[7] += 16u;
    }

    if (rd16(m, a5 + 0x302Cu) == 3u) {              /* 0x094CAC..0x094CB2 cmpi.w #$3, $302c(a5) ; bne.b $94cf6 */
        push_word(m, r, 0u);                        /* 0x094CB4 */
        push_word(m, r, 0u);                        /* 0x094CB6 */
        push_word(m, r, 0u);                        /* 0x094CB8 */
        push_word(m, r, 0x0023u);                   /* 0x094CBA */
        push_long(m, r, 0x00611100u);               /* 0x094CBE */
        push_long(m, r, 0x00027FB8u);               /* 0x094CC4 */
        push_long(m, r, 0x00094CD0u);               /* 0x094CCA jsr $53a0.l */
        if (Pb_0053A0(m, r) < 0) {
            return -1;
        }
        r->a[7] += 16u;                             /* 0x094CD0 lea.l $10(a7), a7 */

        push_word(m, r, 0u);                        /* 0x094CD4 */
        push_word(m, r, 0u);                        /* 0x094CD6 */
        push_word(m, r, 0u);                        /* 0x094CD8 */
        push_word(m, r, 0x0023u);                   /* 0x094CDA */
        push_long(m, r, 0x00611128u);               /* 0x094CDE */
        push_long(m, r, 0x00027FB8u);               /* 0x094CE4 */
        push_long(m, r, 0x00094CF0u);               /* 0x094CEA jsr $53a0.l */
        if (Pb_0053A0(m, r) < 0) {
            return -1;
        }
        r->a[7] += 16u;                             /* 0x094CF0 lea.l $10(a7), a7 */
    } else {
        push_word(m, r, 0u);                        /* 0x094CF6 */
        push_word(m, r, 0u);                        /* 0x094CF8 */
        push_word(m, r, 0u);                        /* 0x094CFA */
        push_word(m, r, 0x0023u);                   /* 0x094CFC */
        push_long(m, r, 0x00611114u);               /* 0x094D00 */
        push_long(m, r, 0x00027FB8u);               /* 0x094D06 */
        push_long(m, r, 0x00094D12u);               /* 0x094D0C jsr $53a0.l */
        if (Pb_0053A0(m, r) < 0) {
            return -1;
        }
        r->a[7] += 16u;                             /* 0x094D12 lea.l $10(a7), a7 */
    }

    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x094D16 addq.w #$1, -$3f8(a5) */
    r->a[7] += 4u;                                  /* 0x094D1A rts */
    return 0;
}
