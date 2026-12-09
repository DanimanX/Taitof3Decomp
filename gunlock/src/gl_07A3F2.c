/* ROM 0x07A3F2: object "mover" step: advance the path field at A4+0x64
 * (wrapped into 0..0x60000), walk the remaining distance at A4+0x36 down with
 * the speed returned by 0x25632, switch the sprite frame (A4+0x3A/+0x3B) at
 * the end of the path, then project and queue the sprite with 0x2DA84 and
 * kill the object (clr.w (A4)) when the projection leaves the screen. */
#include "gl_auto.h"

/* ROM 0x0B562A: sound-command gate; returns 0 (rts) unless it would dispatch
 * a sample, the "on" flags are negative ones at A5-0x5D1C/-0x7F5C. */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&                   /* 0x0B562A tst.b -$5d1c(a5) ; bmi */
        (rd8(m, a5 - 0x5D50u) == 0u ||                          /* 0x0B5630 tst.b -$5d50(a5) */
         rd8(m, a5 - 0x5CF7u) == 0u)) {                         /* 0x0B5636 tst.b -$5cf7(a5) */
        return 0;                                              /* 0x0B563C rts */
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0)
        return 0;                                              /* 0x0B5642 bmi $b563c / rts */

    /* 0x0B5644..0x0B5688 the DPRAM sample dispatcher (0x0B5644 no capture
     * reaches it yet, not counted) */
    return -1;
}

int Gl_07A3F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint16_t w;

    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u)); /* 0x07A3F2 addq.w #$1,$60(a4) */

    d0 = rd32(m, a4 + 0x64u) + rd32(m, a4 + 0x68u);      /* 0x07A3F6 / 0x07A3FA */
    if ((int32_t)d0 < 0) {                               /* 0x07A3FE bmi.b $7a410 */
        d0 += 0x00060000u;                               /* 0x07A410 addi.l #$60000,d0 */
    } else if (d0 >= 0x00060000u) {                      /* 0x07A400 cmpi.l ; 0x07A406 bcs */
        d0 -= 0x00060000u;                               /* 0x07A408 subi.l #$60000,d0 */
    }
    r->d[0] = d0;
    wr32(m, a4 + 0x64u, d0);                             /* 0x07A416 move.l d0,$64(a4) */
    wr8(m, a4 + 0x3Bu, 0u);                              /* 0x07A41A sf.b $3b(a4) */

    push_long(m, r, 0x0007A424u);                        /* 0x07A41E jsr $25632.l */
    if (Gl_025632(m, r) < 0)
        return -1;

    w = (uint16_t)r->d[1];                               /* 0x07A424 move.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w != 0u) {                                       /* 0x07A426 beq.b $7a438 */
        w &= 0x3FFFu;                                    /* 0x07A428 andi.w #$3fff,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        w = (uint16_t)(rd16(m, a4 + 0x36u) - w);         /* 0x07A42C sub.w d0,$36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) {                            /* 0x07A430 bmi.w $7a4b2 */
            /* path end: request a new path, then blow up the object */
            r->d[0] = 0x00000200u;                       /* 0x07A4B2 move.l #$200,d0 */
            push_long(m, r, 0x0007A4BEu);                /* 0x07A4B8 jsr $1f24.l */
            if (Gl_001F24(m, r) < 0)
                return -1;
            wr16(m, r->a[5] - 0x4732u,
                 (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 2u)); /* 0x07A4BE addq.w #$2,-$4732(a5) */

            push_word(m, r, 0x0031u);                    /* 0x07A4C2 move.w #$31,-(a7) */
            if (sGl_0B562A(m, r) < 0)                    /* 0x07A4C6 jsr $b562a.l */
                return -1;
            r->a[7] += 2u;                               /* 0x07A4CC addq.l #$2,a7 */

            if ((int8_t)rd8(m, a4 + 0x62u) >= 0) {       /* 0x07A4CE tst.b $62(a4) ; bmi $7a4e8 */
                r->a[0] = rd32(m, a4 + 0x30u);           /* 0x07A4D4 movea.l $30(a4),a0 */
                if (rd8(m, a4 + 0x43u) != 0u)            /* 0x07A4D8 tst.b $43(a4) ; bne $7a4e4 */
                    wr8(m, r->a[0] + 0x69u, 0xFFu);      /* 0x07A4E4 st.b $69(a0) */
                else
                    wr8(m, r->a[0] + 0x68u, 0xFFu);      /* 0x07A4DE st.b $68(a0) */
            }
            wr32(m, a4 + 0x40u, 0xC0000000u);            /* 0x07A4E8 move.l #$c0000000,$40(a4) */
            /* 0x07A4F0 jmp $3b4fa.l tail call (0x07A4F0 no capture reaches it
             * yet, not counted) */
            return -1;
        }
        wr8(m, a4 + 0x3Bu, 0xFFu);                       /* 0x07A434 st.b $3b(a4) */
    }

    if (rd8(m, a4 + 0x3Au) != 0u &&                      /* 0x07A438 tst.b $3a(a4) ; bne $7a454 */
        rd8(m, a4 + 0x3Bu) != 0u) {                      /* 0x07A43E tst.b $3b(a4) ; beq $7a454 */
        wr8(m, a4 + 0x3Au, 0xFFu);                       /* 0x07A444 st.b $3a(a4) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) |              /* 0x07A448 move.w $46(a4),d3 */
                  (uint16_t)(rd16(m, a4 + 0x46u) & 0x00C0u); /* 0x07A44C andi.w #$c0,d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + 2u); /* 0x07A450 addq.w #$2,d3 */
    } else {
        wr8(m, a4 + 0x3Au, 0u);                          /* 0x07A454 sf.b $3a(a4) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x07A458 move.w $46(a4),d3 */
    }

    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07A45C movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->a[0] = 0x000C2768u;                               /* 0x07A462 lea $c2768.l,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(d0 >> 16); /* 0x07A468 move.w $64(a4),d5 (high word) */

    push_long(m, r, 0x0007A472u);                        /* 0x07A46C jsr $2da84.l */
    if (Gl_02DA84(m, r) < 0)
        return -1;

    w = (uint16_t)r->d[0];                               /* 0x07A472 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x24u, w);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    if ((int8_t)rd8(m, a4 + 0x62u) >= 0) {               /* 0x07A478 tst.b $62(a4) ; bmi $7a498 */
        w = (uint16_t)(w + 0x0100u);                     /* 0x07A47E / 0x07A482 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        if (w > 0x0200u)                                 /* 0x07A486 bhi.w $7a4f6 */
            goto offscreen;
        w = (uint16_t)((uint16_t)r->d[1] + 0x00B0u);     /* 0x07A48A / 0x07A48E */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | w;
        if (w > 0x0160u)                                 /* 0x07A492 bhi.w $7a4f6 */
            goto offscreen;
    } else {
        w = (uint16_t)(w + 0x0080u);                     /* 0x07A498 / 0x07A49C */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        if (w > 0x0100u)                                 /* 0x07A4A0 bhi.w $7a4f6 */
            goto offscreen;
        w = (uint16_t)((uint16_t)r->d[1] + 0x00B0u);     /* 0x07A4A4 / 0x07A4A8 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | w;
        if (w > 0x0160u)                                 /* 0x07A4AC bhi.w $7a4f6 */
            goto offscreen;
    }

    r->a[7] = sp + 4u;                                   /* 0x07A496 / 0x07A4B0 rts */
    return 0;

offscreen:
    wr16(m, a4, 0u);                                     /* 0x07A4F6 clr.w (a4) */
    r->a[7] = sp + 4u;                                   /* 0x07A4F8 rts */
    return 0;
}
