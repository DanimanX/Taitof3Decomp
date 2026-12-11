/* ROM 0x05BB42: per-frame tick of an 0x418588/0x414208 object: run the
 * 0x7c scripted animation, integrate +0x18/+0x1c into +0x8/+0xc, apply the
 * AABB/hitbox and collision-layer damage to +0x36/+0x3a, then tail-jump to
 * the state handler selected by +0x62 (0x5BCB4/0x5BCFA/0x5BD78/0x5BDD4). */
#include "gl_auto.h"

int Gl_05BB42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w, w2;
    uint32_t d0, d1;

    /* 0x05BB42 subq.w #$1, $60(a4) ; 0x05BB46 bpl.b $5bb68 */
    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);
    wr16(m, a4 + 0x60u, w);
    if ((w & 0x8000u) != 0u) {
        /* Animation script at [A4+0x7c]: each entry is a signed word count
         * followed by the +0x6e value; a negative count restarts at index 5. */
        for (;;) {
            /* 0x05BB48 addq.w #$1, $72(a4) ; 0x05BB4C move.w $72(a4),d0 */
            w = (uint16_t)(rd16(m, a4 + 0x72u) + 1u);
            wr16(m, a4 + 0x72u, w);
            /* 0x05BB50 lea.l ([$7c,a4],d0.w*4),a0 (memory indirect) */
            r->a[0] = rd32(m, a4 + 0x7Cu) +
                      (uint32_t)((int32_t)(int16_t)w * 4);
            /* 0x05BB56 move.w (a0)+,$60(a4) ; 0x05BB5A bpl.b $5bb64 */
            w2 = rd16(m, r->a[0]);
            r->a[0] += 2u;
            wr16(m, a4 + 0x60u, w2);
            if ((w2 & 0x8000u) != 0u) {
                wr16(m, a4 + 0x72u, 5u);                     /* 0x05BB5C */
                continue;                                    /* 0x05BB62 bra */
            }
            wr16(m, a4 + 0x6Eu, rd16(m, r->a[0]));           /* 0x05BB64 */
            break;
        }
    }

    /* 0x05BB68 movem.l $80(a4),d0-d1 */
    d0 = rd32(m, a4 + 0x80u);
    d1 = rd32(m, a4 + 0x84u);
    d0 -= rd32(m, a4 + 0x18u);                               /* 0x05BB6E sub.l */
    d1 -= rd32(m, a4 + 0x1Cu);                               /* 0x05BB72 sub.l */
    d0 = (uint32_t)((int32_t)d0 >> 6);                       /* 0x05BB76 asr.l #6 */
    d1 = (uint32_t)((int32_t)d1 >> 6);                       /* 0x05BB78 asr.l #6 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + d0);           /* 0x05BB7A */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d1);           /* 0x05BB7E */
    /* 0x05BB82 bra.w $5bc2e (skips the inline script table 0x5bb84..0x5bc2d) */

    /* 0x05BC2E movem.l $18(a4),d0-d1 ; integrate the velocity */
    d0 = rd32(m, a4 + 0x18u);
    d1 = rd32(m, a4 + 0x1Cu);
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);           /* 0x05BC34 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);           /* 0x05BC38 */

    if (rd8(m, a4 + 0x64u) != 0u)                            /* 0x05BC3C tst.b */
        goto L_5BC88;                                        /* 0x05BC40 bne.w */
    if (rd32(m, a4 + 0x10u) != 0u)                           /* 0x05BC44 tst.l */
        goto L_5BC6C;                                        /* 0x05BC48 bne.b */

    push_long(m, r, 0x0005BC50u);                            /* 0x05BC4A jsr $25632 */
    if (Gl_025632(m, r) < 0)
        return -1;
    w = (uint16_t)r->d[1];                                   /* 0x05BC50 move.w d1,d0 */
    r->d[0] = set_word(r->d[0], w);
    if (w != 0u) {                                           /* 0x05BC52 beq.b */
        w2 = (uint16_t)(w & 0x3FFFu);                        /* 0x05BC54 andi.w */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - w2);            /* 0x05BC58 sub.w */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u)
            return -1;      /* 0x05BC5C bmi.w $5bece (needs 0x1F24/0x30880/0x308B8/0x3CDCE/0xB562A) */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                /* 0x05BC60 tst.w */
            wr16(m, a4 + 0x3Au, 1u);                         /* 0x05BC66 */
    }

  L_5BC6C:
    push_long(m, r, 0x0005BC72u);                            /* 0x05BC6C jsr $30798 */
    if (Gl_030798(m, r) < 0)
        return -1;
    w = (uint16_t)r->d[1];                                   /* 0x05BC72 beq.b */
    if (w != 0u) {
        w = (uint16_t)(rd16(m, a4 + 0x36u) - w);             /* 0x05BC74 sub.w */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u)
            return -1;      /* 0x05BC78 bmi.w $5beb2 (needs 0x308B8/0x3B198 path: not reached) */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                /* 0x05BC7C tst.w */
            wr16(m, a4 + 0x3Au, 1u);                         /* 0x05BC82 */
    }

  L_5BC88:
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));        /* 0x05BC88 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {                 /* 0x05BC8C tst.w ; bmi */
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);            /* 0x05BC92 subq.w #1 */
        wr16(m, a4 + 0x3Au, w);
        if ((w & 0x8000u) == 0u)                             /* 0x05BC96 bmi.b */
            r->d[3] = 2u;                                    /* 0x05BC98 moveq #$2,d3 */
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x62u));        /* 0x05BC9A */
    switch ((uint16_t)r->d[0]) {                             /* 0x05BC9E jmp table 0x5bca4 */
    case 0:
        return Gl_05BCB4(m, r);
    case 1:
        return Gl_05BCFA(m, r);
    case 2:
        return Gl_05BD78(m, r);
    case 3:
        return Gl_05BDD4(m, r);
    default:
        return -1;
    }
}
