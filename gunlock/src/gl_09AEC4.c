/* ROM 0x09AEC4: per-frame move + box collision for a moving object:
 * run the shared velocity integrator 0x09AF82, charge the layer hit on
 * A4+0x36, test the object's 0x2C00 x 0x1000 box against both bullet
 * lists (0x025676 / 0x025632), pick the sprite id, queue the sprite with
 * 0x02DB44 and either return or tail-call 0x030738. */
#include "gl_auto.h"

/* 0x030880: lea.l $3c(a4),a0, then fall into 0x030884 */
static void sub_030880(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;                     /* 0x030880 lea.l $3c(a4),a0 */
    push_long(m, r, 0x00030884u);
    Gl_030884(m, r);
}

/* 0x025676: jsr $256AA(pc) ; bra.w $25930 */
static void sub_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);                  /* 0x025676 jsr $256aa(pc) */
    Gl_0256AA(m, r);
    Gl_025930(m, r);                               /* 0x02567A bra.w $25930 (tail) */
}

int Gl_09AEC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d2, d4;
    uint16_t w;

    push_long(m, r, 0x09AEC8u);                    /* 0x09AEC4 jsr $9AF82(pc) */
    Gl_09AF82(m, r);

    wr8(m, a4 + 0x3Bu, 0u);                        /* 0x09AEC8 sf.b $3b(a4) */

    push_long(m, r, 0x09AED2u);                    /* 0x09AECC jsr $30798 */
    Gl_030798(m, r);

    if ((r->d[1] & 0xFFFFu) != 0u) {               /* 0x09AED2 beq.b $9aee0 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x36u, w);                    /* 0x09AED4 sub.w d1,$36(a4) */
        if ((w & 0x8000u) != 0u)                   /* 0x09AED8 bmi.w $9afc2 */
            return -1;
        wr8(m, a4 + 0x3Bu, 0xFFu);                 /* 0x09AEDC st.b $3b(a4) */
    }

    d2 = rd32(m, a4 + 0x08u);                      /* 0x09AEE0 move.l $8(a4),d2 */
    d4 = rd32(m, a4 + 0x0Cu);                      /* 0x09AEE4 move.l $c(a4),d4 */
    r->d[0] = 0x00002C00u;                         /* 0x09AEE8 move.l #$2c00,d0 */
    r->d[3] = d2;                                  /* 0x09AEEE move.l d2,d3 */
    d2 -= 0x2C00u;                                 /* 0x09AEF0 sub.l d0,d2 */
    r->d[2] = d2;
    r->d[3] += 0x2C00u;                            /* 0x09AEF2 add.l d0,d3 */
    r->d[0] = 0x00001000u;                         /* 0x09AEF4 move.l #$1000,d0 */
    r->d[5] = d4;                                  /* 0x09AEFA move.l d4,d5 */
    d4 -= 0x1000u;                                 /* 0x09AEFC sub.l d0,d4 */
    r->d[4] = d4;
    r->d[5] += 0x1000u;                            /* 0x09AEFE add.l d0,d5 */

    push_long(m, r, 0x09AF06u);                    /* 0x09AF00 jsr $25676 */
    sub_025676(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x09AF06 move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) != 0u) {               /* 0x09AF08 beq.b $9af1a */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0x3FFFu)); /* 0x09AF0A andi.w */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x36u, w);                    /* 0x09AF0E sub.w d0,$36(a4) */
        if ((w & 0x8000u) != 0u)                   /* 0x09AF12 bmi.w $9afd0 */
            return -1;
        wr8(m, a4 + 0x3Bu, 0xFFu);                 /* 0x09AF16 st.b $3b(a4) */
    }

    push_long(m, r, 0x09AF20u);                    /* 0x09AF1A jsr $25632 */
    Gl_025632(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x09AF20 move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) != 0u) {               /* 0x09AF22 beq.b $9af34 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0x3FFFu)); /* 0x09AF24 andi.w */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x36u, w);                    /* 0x09AF28 sub.w d0,$36(a4) */
        if ((w & 0x8000u) != 0u)                   /* 0x09AF2C bmi.w $9afd0 */
            return -1;
        wr8(m, a4 + 0x3Bu, 0xFFu);                 /* 0x09AF30 st.b $3b(a4) */
    }

    if (rd8(m, a4 + 0x3Au) != 0u)                  /* 0x09AF34 tst.b $3a(a4) ; bne */
        goto keep_id;
    if (rd8(m, a4 + 0x3Bu) == 0u)                  /* 0x09AF3A tst.b $3b(a4) ; beq */
        goto keep_id;
    wr8(m, a4 + 0x3Au, 0xFFu);                     /* 0x09AF40 st.b $3a(a4) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0002u;   /* 0x09AF44 move.w #$2,d3 */
    goto queued;

keep_id:
    wr8(m, a4 + 0x3Au, 0u);                        /* 0x09AF4A sf.b $3a(a4) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x09AF4E */

queued:
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09AF52 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (rd16(m, a4 + 0x64u) & 0x0007u); /* 0x09AF58/5C */
    r->a[0] = 0x000C483Au;                         /* 0x09AF60 lea.l $c483a.l,a0 */

    push_long(m, r, 0x09AF6Cu);                    /* 0x09AF66 jsr $2DB44 */
    Gl_02DB44(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x09AF6C movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    if ((int16_t)rd16(m, a4 + 0x26u) > (int16_t)0xFF38) { /* 0x09AF72 cmpi.w #$ff38,$26(a4) ; ble */
        Gl_030738(m, r);                           /* 0x09AF7C jmp $30738.l (tail) */
        return 0;
    }

    /* 0x09B01A epilogue */
    sub_030880(m, r);                              /* 0x09B01A jsr $30880 */
    wr16(m, a4, 0u);                               /* 0x09B020 clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x09B022 rts */
    return 0;
}
