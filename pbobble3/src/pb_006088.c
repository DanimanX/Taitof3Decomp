/* ROM 0x006088: draw/navigate a vertical text menu using Pb_005688, returning selected handler pointer in D0 (or 0). */
#include "pb_auto.h"

int Pb_006088(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w, d4w, d5w;
    uint32_t a0, a1, a2;
    uint32_t ret_d0;
    int rc;

    r->a[7] = save_sp;                              /* 0x006088 movem.l d1-d5/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[3]);
    wr32(m, save_sp + 12u, r->d[4]);
    wr32(m, save_sp + 16u, r->d[5]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    d2w = rd16(m, save_sp + 0x24u);                 /* 0x00608C move.w $24(a7), d2 */
    d3w = rd16(m, save_sp + 0x26u);                 /* 0x006090 move.w $26(a7), d3 */
    d4w = rd16(m, save_sp + 0x28u);                 /* 0x006094 move.w $28(a7), d4 */
    a0 = rd32(m, save_sp + 0x2Au);                  /* 0x006098 movea.l $2a(a7), a0 */
    a1 = rd32(m, save_sp + 0x2Eu);                  /* 0x00609C movea.l $2e(a7), a1 */

    d0w = rd16(m, a0);                              /* 0x0060A0 move.w (a0)+, d0 */
    a0 += 2u;
    d1w = rd16(m, a0);                              /* 0x0060A2 move.w (a0)+, d1 */
    a0 += 2u;
    a2 = rd32(m, a1);                               /* 0x0060A4 movea.l (a1)+, a2 */
    a1 += 4u;

    if ((rd8(m, a5 - 0x06ABu) & 0x01u) != 0u) {     /* 0x0060A6..0x0060AC btst.b #$0, -$6ab(a5) ; beq.w $60bc */
        int16_t cur = (int16_t)(rd16(m, a2) - 1u);  /* 0x0060B0 subq.w #$1, (a2) */
        if (cur < 0) {                              /* 0x0060B2..0x0060B6 cmpi.w #$0, (a2) ; bge.w $60bc */
            cur = (int16_t)(cur + (int16_t)d2w);    /* 0x0060BA add.w d2, (a2) */
        }
        wr16(m, a2, (uint16_t)cur);
    }

    if ((rd8(m, a5 - 0x06ABu) & 0x02u) != 0u) {     /* 0x0060BC..0x0060C2 btst.b #$1, -$6ab(a5) ; beq.w $60d0 */
        int16_t cur = (int16_t)(rd16(m, a2) + 1u);  /* 0x0060C6 addq.w #$1, (a2) */
        if ((int16_t)d2w <= cur) {                  /* 0x0060C8..0x0060CA cmp.w (a2), d2 ; bgt.w $60d0 */
            cur = (int16_t)(cur - (int16_t)d2w);    /* 0x0060CE sub.w d2, (a2) */
        }
        wr16(m, a2, (uint16_t)cur);
    }

    wr16(m, a0, (uint16_t)(1u + d0w));              /* 0x0060D0..0x0060D4 */
    wr16(m, a0 + 2u, (uint16_t)(rd16(m, a2) + d1w + 1u)); /* 0x0060D6..0x0060DE */

    a0 = a1;                                        /* 0x0060E2 movea.l a1, a0 */
    d0w = (uint16_t)(d0w + 1u);                     /* 0x0060E4 addq.w #$1, d0 */
    d1w = (uint16_t)(d1w + 1u);                     /* 0x0060E6 addi.w #$1, d1 */
    d5w = (uint16_t)(d1w + rd16(m, a2));            /* 0x0060EA..0x0060EC move.w d1, d5 ; add.w (a2), d5 */

    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);
    r->a[1] = a1;
    r->a[2] = a2;

    for (;;) {
        uint32_t vram;

        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->a[7] -= 8u;                              /* 0x0060EE movem.l d0-d1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);

        vram = 0x0061C000u + (uint32_t)(int32_t)(int16_t)((uint16_t)((d1w << 7) + (d0w << 1))); /* 0x0060F4..0x0060FC */
        r->d[0] = vram;
        r->d[1] = set_word(r->d[1], (uint16_t)(d1w << 7));
        push_word(m, r, d3w);                       /* 0x0060F2 move.w d3, -(a7) */
        push_long(m, r, vram);                      /* 0x006102 move.l d0, -(a7) */
        push_long(m, r, rd32(m, a0));               /* 0x006104 move.l (a0), -(a7) */
        push_long(m, r, 0x0000610Cu);               /* 0x006106 jsr $5688.l */
        if ((rc = Pb_005688(m, r)) < 0) return rc;
        r->a[7] += 10u;                             /* 0x00610C lea.l $a(a7), a7 */

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x006110 movem.l (a7)+, d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        d0w = (uint16_t)r->d[0];
        d1w = (uint16_t)r->d[1];

        if (d1w == d5w) {                           /* 0x006114..0x006116 cmp.w d1, d5 ; bne.w $6144 */
            r->a[7] -= 8u;                          /* 0x00611A movem.l d0-d1, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);

            vram = 0x0061C000u + (uint32_t)(int32_t)(int16_t)((uint16_t)((d1w << 7) + (d0w << 1))); /* 0x006120..0x006128 */
            r->d[0] = vram;
            r->d[1] = set_word(r->d[1], (uint16_t)(d1w << 7));
            push_word(m, r, d4w);                   /* 0x00611E move.w d4, -(a7) */
            push_long(m, r, vram);                  /* 0x00612E move.l d0, -(a7) */
            push_long(m, r, 0x00006168u);           /* 0x006130 move.l #$6168, -(a7) */
            push_long(m, r, 0x0000613Cu);           /* 0x006136 jsr $5688.l */
            if ((rc = Pb_005688(m, r)) < 0) return rc;
            r->a[7] += 10u;                         /* 0x00613C lea.l $a(a7), a7 */

            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x006140 movem.l (a7)+, d0-d1 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            d0w = (uint16_t)r->d[0];
            d1w = (uint16_t)r->d[1];
        }

        a0 += 8u;                                   /* 0x006144 lea.l $8(a0), a0 */
        d1w = (uint16_t)(d1w + 1u);                 /* 0x006148 addq.w #$1, d1 */
        d2w = (uint16_t)(d2w - 1u);                 /* 0x00614A subq.w #$1, d2 */
        if ((int16_t)d2w <= 0) {                    /* 0x00614C bgt.b $60ee */
            break;
        }
    }

    ret_d0 = 0u;                                    /* 0x00614E moveq #$0, d0 */
    if ((rd8(m, a5 - 0x06ABu) & 0x10u) != 0u) {     /* 0x006150..0x006156 btst.b #$4, -$6ab(a5) ; beq.w $6162 */
        int16_t idx = (int16_t)(rd16(m, a2) << 3);  /* 0x00615A..0x00615C move.w (a2), d1 ; lsl.w #$3, d1 */
        ret_d0 = rd32(m, a1 + 4u + (uint32_t)(int32_t)idx); /* 0x00615E move.l $4(a1, d1.w), d0 */
    }
    r->d[0] = ret_d0;

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x006162 movem.l (a7)+, d1-d5/a0-a2 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[3] = rd32(m, save_sp + 8u);
    r->d[4] = rd32(m, save_sp + 12u);
    r->d[5] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x006166 rts */
    return 0;
}
