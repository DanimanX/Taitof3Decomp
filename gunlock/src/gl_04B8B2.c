/* ROM 0x04B8B2: motion/segment advance for the object at A4.
 *
 *   04B8B2 move.w $144(a4),d0 ; andi.w #$f,d0
 *   04B8BA jmp ([$4b8c0,pc,d0.w*4])     (6-entry table at 0x04B8C0)
 *
 *   case 0  -> 0x04B8D8: $160 += sign-extended $146, then either run the
 *              "move" at $18(a4) into $8/$14 or fall into the stop code.
 *   case 1/2-> 0x04B8FE: while $164(a4) is counting down, walk $146 toward
 *              $14a by 1/8 of the gap, then the same move at $18(a4), else
 *              stop.
 *   case 3..5 -> 0x04B99A / 0x04B9BC: not translated (no capture reaches them).
 *
 *   04B916 move.w $14a(a4),d0 ; sub.w $146(a4),d0 ; asr.w #$3,d0
 *   04B920 cmpi.w #$1,d0 ; bgt 0x04B934
 *   04B926 cmpi.w #$ffff,d0 ; blt 0x04B934
 *   04B92C move.w $14a(a4),$146(a4)     (gap small enough: snap)
 *   04B934 add.w d0,$146(a4)
 *   04B938 $160 += sign-extended $146 ; if $160 < $15c, scale by 0x04B638
 *   04B968 move.l d1,$160(a4) ; clr.w $140(a4)
 *   04B970 andi.w #$f0,$144(a4) ; zero -> $8/$14 = $150/$154, else move $18/$1C
 *
 * 0x04B638 and the two 16-byte table lookups it uses (0x009E4E, 0x009E5E) are
 * not declared in gl_auto.h, so they are reproduced below. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0.l = sign-extended word table[0x009EF6 + (D0.b & 0xFF)*2]. */
static int sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = (uint16_t)((uint16_t)r->d[0] & 0x00FFu); /* 0x009E52 andi.w #$ff,d0 */
    r->a[0] = 0x00009EF6u;                                /* 0x009E4E lea $9ef6(pc),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009EF6u + (uint32_t)w * 2)); /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                        /* 0x009E5C rts */
    return 0;
}

/* ROM 0x009E5E: D0.l = sign-extended word table[0x009F76 + (D0.b & 0xFF)*2]. */
static int sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = (uint16_t)((uint16_t)r->d[0] & 0x00FFu); /* 0x009E62 andi.w #$ff,d0 */
    r->a[0] = 0x00009F76u;                                /* 0x009E5E lea $9f76(pc),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009F76u + (uint32_t)w * 2)); /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                        /* 0x009E6C rts */
    return 0;
}

/* ROM 0x04B638: rotate (D0.b, D1.w) by the angle D0.b and return the scaled
 * 16.16 delta in D1.l / D0.l.  D2/D3 hold the inputs across the two lookups. */
static int sub_4B638(const f3mem_t *m, f3regs_t *r)
{
    int32_t prod;

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0x000000FFu); /* 0x04B638 move.b d0,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[1] & 0x0000FFFFu); /* 0x04B63A move.w d1,d3 */

    push_long(m, r, 0x04B642u);                     /* 0x04B63C jsr $9e4e.l */
    if (sub_9E4E(m, r) < 0) {
        return -1;
    }

    prod = (int32_t)(int16_t)(uint16_t)r->d[0] *  /* 0x04B642 muls.w d0,d1 */
           (int32_t)(int16_t)(uint16_t)r->d[1];
    r->d[1] = (uint32_t)prod;
    r->d[1] = r->d[1] << 2;                         /* 0x04B644 asl.l #$2,d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);    /* 0x04B646 swap d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x04B648 ext.l d1 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0x000000FFu); /* 0x04B64A move.b d2,d0 */

    push_long(m, r, 0x04B652u);                     /* 0x04B64C jsr $9e5e.l */
    if (sub_9E5E(m, r) < 0) {
        return -1;
    }

    prod = (int32_t)(int16_t)(uint16_t)r->d[3] *  /* 0x04B652 muls.w d3,d0 */
           (int32_t)(int16_t)(uint16_t)r->d[0];
    r->d[0] = (uint32_t)prod;
    r->d[0] = r->d[0] << 2;                         /* 0x04B654 asl.l #$2,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x04B656 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x04B658 ext.l d0 */

    r->a[7] += 4u;                                  /* 0x04B65A rts */
    return 0;
}

int Gl_04B8B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t w;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0144u));  /* 0x04B8B2 move.w $144(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x000Fu)); /* 0x04B8B6 andi.w #$f,d0 */
    r->d[0] = d0;

    switch ((uint16_t)d0) {                         /* 0x04B8BA jmp ([$4b8c0,pc,d0.w*4]) */
    case 0:
        /* 0x04B8D8 (table entry 0) */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0146u); /* 0x04B8D8 move.w $146(a4),d0 ; ext.l d0 */
        wr32(m, a4 + 0x0160u, rd32(m, a4 + 0x0160u) + r->d[0]); /* 0x04B8DE add.l d0,$160(a4) */
        r->d[0] = rd32(m, a4 + 0x0160u);            /* 0x04B8E2 move.l $160(a4),d0 */
        if (r->d[0] >= rd32(m, a4 + 0x015Cu)) {     /* 0x04B8E6 cmp.l $15c(a4),d0 ; bcc.w */
            goto L_4B968;
        }
        r->d[0] = rd32(m, a4 + 0x0018u);            /* 0x04B8EE movem.l $18(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0x001Cu);
        wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + r->d[0]); /* 0x04B8F4 add.l d0,$8(a4) */
        wr32(m, a4 + 0x0014u, rd32(m, a4 + 0x0014u) + r->d[1]); /* 0x04B8F8 add.l d1,$14(a4) */
        r->a[7] += 4u;                              /* 0x04B8FC rts */
        return 0;

    case 1:
    case 2:
        /* 0x04B8FE (table entries 1 and 2) */
        r->d[0] = rd32(m, a4 + 0x0164u);            /* 0x04B8FE move.l $164(a4),d0 */
        if (r->d[0] == 0u) {                        /* 0x04B902 beq.b */
            goto L_4B916;
        }
        r->d[1] = rd32(m, a4 + 0x015Cu) - rd32(m, a4 + 0x0160u); /* 0x04B904 move.l $15c(a4),d1 ; 0x04B908 sub.l $160(a4),d1 */
        if (r->d[1] > rd32(m, a4 + 0x0164u)) {      /* 0x04B90C cmp.l $164(a4),d1 ; bhi.b */
            goto L_4B938;
        }
        wr32(m, a4 + 0x0164u, 0u);                  /* 0x04B912 clr.l $164(a4) */

L_4B916:
        w = (uint16_t)(rd16(m, a4 + 0x014Au) - rd16(m, a4 + 0x0146u)); /* 0x04B916 move.w $14a(a4),d0 ; 0x04B91A sub.w $146(a4),d0 */
        w = (uint16_t)((int16_t)w >> 3);            /* 0x04B91E asr.w #$3,d0 */
        r->d[0] = set_word(r->d[0], w);
        if ((int16_t)w > 1) {                       /* 0x04B920 cmpi.w #$1,d0 ; bgt.b */
            goto L_4B934;
        }
        if ((int16_t)w < -1) {                      /* 0x04B926 cmpi.w #$ffff,d0 ; blt.b */
            goto L_4B934;
        }
        wr16(m, a4 + 0x0146u, rd16(m, a4 + 0x014Au)); /* 0x04B92C move.w $14a(a4),$146(a4) */
        goto L_4B938;                               /* 0x04B932 bra.b */

L_4B934:
        wr16(m, a4 + 0x0146u,               /* 0x04B934 add.w d0,$146(a4) */
             (uint16_t)(rd16(m, a4 + 0x0146u) + (uint16_t)r->d[0]));

L_4B938:
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0146u); /* 0x04B938 move.w $146(a4),d0 ; ext.l d0 */
        wr32(m, a4 + 0x0160u, rd32(m, a4 + 0x0160u) + r->d[0]); /* 0x04B93E add.l d0,$160(a4) */
        r->d[0] = rd32(m, a4 + 0x0160u);            /* 0x04B942 move.l $160(a4),d0 */
        if (r->d[0] >= rd32(m, a4 + 0x015Cu)) {     /* 0x04B946 cmp.l $15c(a4),d0 ; bcc.b */
            goto L_4B968;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)rd8(m, a4 + 0x0158u)); /* 0x04B94C move.b $158(a4),d0 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0146u)); /* 0x04B950 move.w $146(a4),d1 */
        push_long(m, r, 0x04B958u);                 /* 0x04B954 jsr $4b638(pc) */
        if (sub_4B638(m, r) < 0) {
            return -1;
        }
        wr32(m, a4 + 0x0018u, r->d[0]);             /* 0x04B958 movem.l d0-d1,$18(a4) */
        wr32(m, a4 + 0x001Cu, r->d[1]);
        wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + r->d[0]); /* 0x04B95E add.l d0,$8(a4) */
        wr32(m, a4 + 0x0014u, rd32(m, a4 + 0x0014u) + r->d[1]); /* 0x04B962 add.l d1,$14(a4) */
        r->a[7] += 4u;                              /* 0x04B966 rts */
        return 0;

    default:
        /* 0x04B99A / 0x04B9BC: separate routine, not translated and no capture
         * reaches these indices. */
        return -1;
    }

L_4B968:
    wr32(m, a4 + 0x0160u, r->d[1]);                 /* 0x04B968 move.l d1,$160(a4) */
    wr16(m, a4 + 0x0140u, 0u);                      /* 0x04B96C clr.w $140(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x0144u) & 0x00F0u); /* 0x04B970 move.w $144(a4),d0 ; 0x04B974 andi.w #$f0,d0 */
    r->d[0] = set_word(r->d[0], w);
    if (w != 0u) {                                  /* 0x04B978 bne.b */
        r->d[0] = rd32(m, a4 + 0x0018u);            /* 0x04B98A movem.l $18(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0x001Cu);
    } else {
        r->d[0] = rd32(m, a4 + 0x0150u);            /* 0x04B97A movem.l $150(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0x0154u);
        wr32(m, a4 + 0x0008u, r->d[0]);             /* 0x04B980 move.l d0,$8(a4) */
        wr32(m, a4 + 0x0014u, r->d[1]);             /* 0x04B984 move.l d1,$14(a4) */
        r->a[7] += 4u;                              /* 0x04B988 rts */
        return 0;
    }
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + r->d[0]); /* 0x04B990 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0014u, rd32(m, a4 + 0x0014u) + r->d[1]); /* 0x04B994 add.l d1,$14(a4) */
    r->a[7] += 4u;                                  /* 0x04B998 rts */
    return 0;
}
