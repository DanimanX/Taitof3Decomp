/* ROM 0x09AE1E: decelerate the object's vertical speed: D0 = (0xFFFFD800 -
 * A4+0x10) / 64, clamped at -0x800, stored back into A4+0x20 and added to
 * A4+0x10; then run the shared move (0x09AF82), the collision-layer test
 * (0x030798), pick the sprite id and queue the sprite record with 0x029BD8. */
#include "gl_auto.h"

/* 0x030880: lea.l $3c(a4),a0, then fall into 0x030884 */
static void sub_030880(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;                     /* 0x030880 lea.l $3c(a4),a0 */
    push_long(m, r, 0x00030884u);
    Gl_030884(m, r);
}

int Gl_09AE1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t w;

    d0 = 0xFFFFD800u - rd32(m, a4 + 0x10u);        /* 0x09AE1E/0x09AE24 */
    d0 = (uint32_t)(((int32_t)d0) >> 6);           /* 0x09AE28 asr.l #$6,d0 */
    if ((int32_t)d0 < (int32_t)0xFFFFF800u)        /* 0x09AE2A cmpi.l #$fffff800 ; bge */
        d0 = 0xFFFFF800u;                          /* 0x09AE32 clamp */
    r->d[0] = d0;
    wr32(m, a4 + 0x20u, d0);                       /* 0x09AE38 move.l d0,$20(a4) */
    d0 = rd32(m, a4 + 0x10u) + d0;                 /* 0x09AE3C add.l d0,$10(a4) */
    wr32(m, a4 + 0x10u, d0);
    r->d[0] = d0;
    if ((d0 & 0x80000000u) != 0u)                  /* 0x09AE40 bmi.w $9aeb2 */
        return -1;

    push_long(m, r, 0x09AE48u);                    /* 0x09AE44 jsr $9AF82(pc) */
    Gl_09AF82(m, r);

    push_long(m, r, 0x09AE4Eu);                    /* 0x09AE48 jsr $30798 */
    Gl_030798(m, r);

    if ((r->d[1] & 0xFFFFu) != 0u) {               /* 0x09AE4E beq.b $9ae68 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x36u, w);                    /* 0x09AE50 sub.w d1,$36(a4) */
        if ((w & 0x8000u) != 0u)                   /* 0x09AE54 bmi.w $9afc2 */
            return -1;
        if (rd8(m, a4 + 0x3Au) != 0u)              /* 0x09AE58 tst.b $3a(a4) ; bne */
            goto hit_frame;
        wr8(m, a4 + 0x3Au, 0xFFu);                 /* 0x09AE5E st.b $3a(a4) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0002u; /* 0x09AE62 move.w #$2,d3 */
    } else {
hit_frame:
        wr8(m, a4 + 0x3Au, 0u);                    /* 0x09AE68 sf.b $3a(a4) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x09AE6C */
    }

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09AE70 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (rd16(m, a4 + 0x64u) & 0x0007u); /* 0x09AE76/7A */
    r->a[0] = 0x000C483Au;                         /* 0x09AE7E lea.l $c483a.l,a0 */

    push_long(m, r, 0x09AE8Au);                    /* 0x09AE84 jsr $29BD8 */
    Gl_029BD8(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x09AE8A movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    if ((int16_t)(uint16_t)r->d[1] > (int16_t)0xFF48) { /* 0x09AE90 cmpi.w #$ff48 ; ble */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;    /* 0x09AE98 move.w #$4,d2 */
        Gl_03058A(m, r);                                /* 0x09AE9C jmp $3058a.l */
        return 0;
    }

    /* 0x09B01A epilogue */
    sub_030880(m, r);                              /* 0x09B01A jsr $30880 */
    wr16(m, a4, 0u);                               /* 0x09B020 clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x09B022 rts */
    return 0;
}
