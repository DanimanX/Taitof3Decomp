/* ROM 0x0971E6: send 4-byte command 0x058B to sound DPRAM 0xC00000 via 0x096C5C when table entry A5+0x7BFF[ch*8+sub] matches entry+6. */
#include "kk_auto.h"

/* ROM 0x096C5C: copy length-prefixed command packet from A5+0x76A2 into DPRAM ring buffer (A1 + D1.w & 0x3FF). */
static int sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] + 0x76A2u;                               /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w = (uint16_t)rd8(m, a2);                           /* 0x096C60..0x096C62 moveq #$0,d0 ; move.b (a2)+,d0 */
    a2 += 1u;

    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, (uint8_t)d0w);    /* 0x096C64 move.b d0,(a1,d1.w) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x096C68 subq.w #$1,d0 */
    for (;;) {                                                     /* 0x096C6A bra.b $96c70 */
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096C70..0x096C72 addq.w #$1,d1 ; andi.w #$3ff,d1 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x096C76 dbra d0,$96c6c */
        if (d0w == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a2));  /* 0x096C6C move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }

    r->a[2] = a2;
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x096C7A rts */
    return 0;
}

int Kk_0971E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t idx, d0w;
    uint32_t a0, a1, a2;
    uint8_t val, argb;

    r->a[7] = sp - 20u;                                            /* 0x0971E6 movem.l d0-d1/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    idx = rd16(m, r->a[7] + 0x18u);                                /* 0x0971EA move.w $18(a7),d0 */
    a0 = rd32(m, a5 + 0x761Cu);                                    /* 0x0971EE movea.l $761c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4));      /* 0x0971F2 movea.l (a0,d0.w*4),a0 */
    a0 += 1u;                                                      /* 0x0971F6 adda.w #$1,a0 */

    d0w = (uint16_t)rd8(m, a0);                                    /* 0x0971FA..0x0971FC moveq #$0,d0 ; move.b (a0),d0 */
    d0w = (uint16_t)((d0w - 1u) << 3);                             /* 0x0971FE..0x097202 subi.w #$1,d0 ; asl.w #$3,d0 */
    d0w = (uint16_t)((d0w & 0xFF00u) | (uint8_t)(d0w + rd8(m, a0 + 2u))); /* 0x097204 add.b $2(a0),d0 */
    val = rd8(m, a5 + 0x7BFFu + (uint32_t)(int32_t)(int16_t)d0w);  /* 0x097208 move.b $7bff(a5,d0.w),d0 */
    if (val != 0u && val == rd8(m, a0 + 5u)) {                     /* 0x09720E..0x097214 beq.b $9723e ; cmp.b $5(a0),d0 ; bne.b $9723e */
        uint16_t d1w;
        a1 = 0x00C00000u;                                          /* 0x097216 lea.l $c00000.l,a1 */
        d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);              /* 0x09721C..0x097220 move.w $480(a1),d1 ; lsr.w #$1,d1 */
        a2 = a5 + 0x76A2u;                                         /* 0x097222 lea.l $76a2(a5),a2 */
        wr16(m, a2 + 0u, 0x058Bu);                                 /* 0x097226 move.w #$58b,(a2)+ */
        wr8(m, a2 + 2u, rd8(m, a0));                               /* 0x09722A move.b (a0),(a2)+ */
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));                          /* 0x09722C move.b $2(a0),(a2)+ */
        argb = rd8(m, r->a[7] + 0x1Bu);                            /* 0x097230 move.b $1b(a7),(a2)+ */
        wr8(m, a2 + 4u, argb);

        r->d[0] = (uint32_t)((d0w & 0xFF00u) | val);
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2 + 5u;
        push_long(m, r, 0x00097238u);                              /* 0x097234 bsr.w $96c5c */
        sKk_096C5C(m, r);

        d1w = (uint16_t)((uint16_t)r->d[1] << 1);                  /* 0x097238 add.w d1,d1 */
        wr16(m, a1 + 0x0480u, d1w);                                /* 0x09723A move.w d1,$480(a1) */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x09723E movem.l (a7)+,d0-d1/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                             /* 0x097242 rts */
    return 0;
}
