/* ROM 0x0A905C: animate and draw the mode-2 continue-screen center mascot sprite via sub_0AE0E8 and Pb_002A70. */
#include "pb_auto.h"

/* ROM 0x0AE0E8: advance animation timer/frame on object A0 for table entry D2.w -> A1/D2.w. */
static int sub_0AE0E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t d2w;
    uint8_t d0b, d1b;

    r->a[7] -= 8u;                                  /* 0x0AE0E8 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));     /* 0x0AE0EC bclr.b #$2, (a0) */
    a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4)); /* 0x0AE0F0..0x0AE0F6 */
    d2w = rd16(m, a1);                              /* 0x0AE0FA move.w (a1)+, d2 */
    a1 += 2u;
    if (d2w == 0xFFFFu) {                           /* 0x0AE0FC..0x0AE100 (no capture reaches it yet, not counted) */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    d0b = rd8(m, a1++);                             /* 0x0AE110 move.b (a1)+, d0 */
    if (d0b == 0u) {                                /* 0x0AE112 beq.b $ae152 */
        r->d[2] = set_word(r->d[2], 0xFFFFu);       /* 0x0AE152 move.w #$ffff, d2 */
    } else {
        d1b = rd8(m, a1++);                         /* 0x0AE114 move.b (a1)+, d1 */
        if (d1b == 0u || d1b <= rd8(m, a0 + 7u)) {  /* 0x0AE116..0x0AE11E */
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE128 clr.b $7(a0) */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u)); /* 0x0AE12C addi.b #$1, $6(a0) */
        } else {
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u)); /* 0x0AE120 addi.b #$1, $7(a0) */
        }
        if (d0b <= rd8(m, a0 + 6u)) {               /* 0x0AE132..0x0AE138 */
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE13A clr.b $7(a0) */
            wr8(m, a0 + 6u, 0u);                    /* 0x0AE13E clr.b $6(a0) */
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u)); /* 0x0AE142 bset.b #$2, (a0) */
        }
        a1 = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u); /* 0x0AE146..0x0AE14C */
    }

    r->a[1] = a1;
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE156 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0AE15A rts */
    return 0;
}

int Pb_0A905C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x0041F560u;
    uint32_t a2 = 0x000A912Au;
    uint16_t d0w, d1w, d2w, d3w, d4w;
    int rc;

    if (rd16(m, 0x0041F76Cu) != 2u) {               /* 0x0A905C..0x0A9064 cmpi.w #$2, $41f76c.l ; bne.w $a9128 */
        r->a[7] = sp + 4u;                          /* 0x0A9128 rts */
        return 0;
    }

    r->a[7] = sp - 12u;                             /* 0x0A9068 movem.l a0-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    r->a[0] = a0;                                   /* 0x0A906C lea.l $41f560.l, a0 */
    r->a[2] = a2;                                   /* 0x0A9072 lea.l $a912a.l, a2 */

    for (;;) {
        if (rd16(m, 0x0041F772u) >= 8u) {           /* 0x0A9078..0x0A9080 cmpi.w #$8, $41f772.l ; bcs.b $a90b0 */
            wr8(m, a0 + 8u, 0u);                    /* 0x0A9082 clr.b $8(a0) */
            d2w = 0x0134u;                          /* 0x0A9086 move.w #$134, d2 */
            r->d[2] = set_word(r->d[2], d2w);
            push_long(m, r, 0x000A9090u);           /* 0x0A908A jsr $ae0e8.l */
            if ((rc = sub_0AE0E8(m, r)) < 0) return rc;
            d0w = 0x0090u;                          /* 0x0A9090 move.w #$90, d0 */
            d1w = 0x00B8u;                          /* 0x0A9094 move.w #$b8, d1 */
            d3w = ((rd8(m, 0x0041F83Cu) & 0x10u) != 0u) ? 0u : 1u; /* 0x0A9098..0x0A90AC */
            d2w = (uint16_t)r->d[2];
            break;
        }

        r->d[3] = (uint32_t)rd8(m, a0 + 8u);        /* 0x0A90B0..0x0A90B2 moveq #$0, d3 ; move.b $8(a0), d3 */
        d3w = (uint16_t)r->d[3];
        d2w = rd16(m, a2 + (uint32_t)((int32_t)(int16_t)d3w * 4)); /* 0x0A90B6 move.w (a2, d3.w * 4), d2 */
        r->d[2] = set_word(r->d[2], d2w);
        if (d2w == 0x00FFu) {                       /* 0x0A90BA..0x0A90BE cmpi.w #$ff, d2 ; bne.b $a90ce */
            wr8(m, a0 + 8u, 0u);                    /* 0x0A90C0 clr.b $8(a0) */
            wr8(m, a0 + 6u, 0u);                    /* 0x0A90C4 clr.b $6(a0) */
            wr8(m, a0 + 7u, 0u);                    /* 0x0A90C8 clr.b $7(a0) */
            continue;                               /* 0x0A90CC bra.b $a9078 */
        }

        d2w = (uint16_t)(d2w + 0x012Eu);            /* 0x0A90CE addi.w #$12e, d2 */
        r->d[2] = set_word(r->d[2], d2w);
        r->a[7] -= 8u;                              /* 0x0A90D2 movem.l d3/a2, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[3]);
        wr32(m, r->a[7] + 4u, r->a[2]);
        push_long(m, r, 0x000A90DCu);               /* 0x0A90D6 jsr $ae0e8.l */
        if ((rc = sub_0AE0E8(m, r)) < 0) return rc;
        r->d[3] = rd32(m, r->a[7] + 0u);            /* 0x0A90DC movem.l (a7)+, d3/a2 */
        r->a[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        d3w = (uint16_t)r->d[3];
        d2w = (uint16_t)r->d[2];

        if ((rd8(m, a0) & 0x04u) != 0u) {           /* 0x0A90E0..0x0A90E4 btst.b #$2, (a0) ; beq.b $a90f4 */
            wr8(m, a0 + 8u, (uint8_t)(rd8(m, a0 + 8u) + 1u)); /* 0x0A90E6 */
            wr8(m, a0 + 6u, 0u);                    /* 0x0A90EC */
            wr8(m, a0 + 7u, 0u);                    /* 0x0A90F0 */
        }

        d4w = rd16(m, a2 + (uint32_t)((int32_t)(int16_t)d3w * 4)); /* 0x0A90F4 move.w (a2, d3.w * 4), d4 */
        r->d[4] = set_word(r->d[4], d4w);
        d0w = 0x0090u;                              /* 0x0A90F8 move.w #$90, d0 */
        d1w = 0x00B8u;                              /* 0x0A90FC move.w #$b8, d1 */
        if (d4w == 7u) {                            /* 0x0A9100..0x0A9104 */
            d1w = (uint16_t)(d1w - 8u);             /* 0x0A9106 subq.w #$8, d1 */
        }
        d3w = rd16(m, a2 + 2u + (uint32_t)((int32_t)(int16_t)d3w * 4)); /* 0x0A9108 move.w $2(a2, d3.w * 4), d3 */
        break;
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    push_word(m, r, d3w);                           /* 0x0A910C */
    push_word(m, r, d2w);                           /* 0x0A910E */
    push_word(m, r, d1w);                           /* 0x0A9110 */
    push_word(m, r, d0w);                           /* 0x0A9112 */
    push_word(m, r, 0x0000u);                       /* 0x0A9114 */
    push_long(m, r, r->a[1]);                       /* 0x0A9118 */
    push_long(m, r, 0x000A9120u);                   /* 0x0A911A jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x0A9120 lea.l $e(a7), a7 */

    r->a[0] = rd32(m, sp - 12u);                    /* 0x0A9124 movem.l (a7)+, a0-a2 */
    r->a[1] = rd32(m, sp - 8u);
    r->a[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                              /* 0x0A9128 rts */
    return 0;
}
