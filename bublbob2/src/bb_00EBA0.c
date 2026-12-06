/* ROM 0x00EBA0: update the 4 animated tilemap slots at A5+0x106 (0x00D0BC)
 * Fixed (stack pass 2): h_00D11E now writes its movem.l d0-d7/a0-a4/a6 frame.
 * and run the per-frame callback A5+0x150 if non-null (0x00D11E). */
#include "bb_auto.h"

/* 0x01B4A0 (no capture reaches it yet, not counted): copy (count+1) text blocks from descriptor SP+4 via 0x01B434 */
static int h_01B4A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0];
    uint32_t a0 = rd32(m, sp + 4u);            /* 0x01B4A4 movea.l $c(a7),a0 */
    uint16_t d0 = rd16(m, a0);                 /* 0x01B4A8 move.w (a0)+,d0 */

    a0 += 2u;
    r->a[7] = sp - 8u;                         /* 0x01B4A0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7], sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    for (;;) {
        push_long(m, r, rd32(m, a0));          /* 0x01B4AA move.l (a0)+,-(a7) */
        a0 += 4u;
        push_word(m, r, rd16(m, a0));          /* 0x01B4AC move.w (a0)+,-(a7) */
        a0 += 2u;
        push_long(m, r, rd32(m, a0));          /* 0x01B4AE move.l (a0)+,-(a7) */
        a0 += 4u;
        push_long(m, r, 0x0001B4B4u);          /* 0x01B4B0 bsr.w 0x01B434 */
        Bb_01B434_copy(m, r);
        r->a[7] += 0x0Au;                      /* 0x01B4B4 lea $a(a7),a7 */
        if (d0-- == 0u)                        /* 0x01B4B8 dbra d0 */
            break;
    }
    r->d[0] = sv_d0; r->a[0] = sv_a0;          /* 0x01B4BC movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x01B4C0 rts */
    return 0;
}

/* ROM 0x00D0BC: step 4 tilemap animation slots at A5+0x106 (10 bytes each) */
static int h_00D0BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d7 = r->d[7], sv_a0 = r->a[0], sv_a1 = r->a[1];
    uint32_t a1 = r->a[5] + 0x106u;            /* 0x00D0C0 lea $106(a5),a1 */
    uint16_t d7 = 3u;                          /* 0x00D0C4 move.w #3,d7 */

    r->a[7] = sp - 16u;                        /* 0x00D0BC movem.l d0/d7/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d7);
    wr32(m, r->a[7] + 8u, sv_a0);
    wr32(m, r->a[7] + 12u, sv_a1);

    for (;;) {
        uint32_t a0 = rd32(m, a1);             /* 0x00D0C8 movea.l (a1),a0 */

        if (a0 != 0u) {                        /* 0x00D0CA cmpa.l #0,a0 ; beq */
            /* 0x00D0D2-0x00D10C (no capture reaches it yet, not counted) */
            uint16_t d0 = (uint16_t)(rd16(m, a1 + 4u) + 1u); /* 0x00D0D2-0x00D0D6 */

            wr16(m, a1 + 4u, d0);              /* 0x00D0D8 */
            if (!(((uint16_t)(d0 - rd16(m, a1 + 6u))) & 0x8000u)) { /* 0x00D0DC-0x00D0E0 bmi */
                d0 = (uint16_t)(rd16(m, a1 + 8u) + 1u); /* 0x00D0E2-0x00D0E6 */
                if (rd16(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 8u) == 0u) /* 0x00D0E8 */
                    d0 = 0u;                   /* 0x00D0EE */
                wr16(m, a1 + 8u, d0);          /* 0x00D0F2 */
                wr16(m, a1 + 6u, rd16(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 8u)); /* 0x00D0F6 */
                wr16(m, a1 + 4u, 0u);          /* 0x00D0FC */
                push_long(m, r, rd32(m, a0 + 4u + (uint32_t)(int32_t)(int16_t)d0 * 8u)); /* 0x00D102 */
                push_long(m, r, 0x0000D10Cu);  /* 0x00D106 jsr 0x1B4A0 */
                h_01B4A0(m, r);
                r->a[7] += 4u;                 /* 0x00D10C adda.w #4,a7 */
            }
        }
        a1 += 0x0Au;                           /* 0x00D110 adda.w #$a,a1 */
        if (d7-- == 0u)                        /* 0x00D114 dbra d7 */
            break;
    }

    r->d[0] = sv_d0; r->d[7] = sv_d7; r->a[0] = sv_a0; r->a[1] = sv_a1; /* 0x00D118 */
    r->a[7] = sp + 4u;                         /* 0x00D11C rts */
    return 0;
}

/* ROM 0x04AB12: per-frame raster/line-scroll update dispatched via A5+0x1A8 */
static int h_04AB12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4, a0;
    uint16_t idx = rd16(m, a5 + 0x1A8u);       /* 0x04AB12 move.w $1a8(a5),d0 */
    uint16_t d0, d7;
    uint32_t v;

    if (idx != 1u) {                           /* 0x04AB16 jmp ([$4ab1c,pc,d0.w*4]) */
        /* 0x04AB24 (no capture reaches it yet, not counted; uses Line-A 0xA038) */
        return -1;
    }
    a4 = a5 + 0x2288u;                         /* 0x04AB54 lea $2288(a5),a4 */
    d0 = (uint16_t)(rd16(m, a4 + 0x0Eu) << 6); /* 0x04AB58-0x04AB5C */
    v = rd32(m, a4 + 0x0Eu) + 0x2000u;         /* 0x04AB5E addi.l #$2000,$e(a4) */
    wr32(m, a4 + 0x0Eu, v);
    a0 = rd32(m, a4 + 0x12u);                  /* 0x04AB6A movea.l $12(a4),a0 */
    for (d7 = 0x37u; ; d7--) {                 /* 0x04AB66-0x04AB70 dbra d7 */
        wr16(m, a0, d0);
        a0 += 2u;
        if (d7 == 0u)
            break;
    }
    r->a[7] += 4u;                             /* 0x04AB74 rts */
    return 0;
}

/* ROM 0x00D11E: call the indirect handler A5+0x150 if non-null */
static int h_00D11E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv[14];
    uint32_t a4 = rd32(m, r->a[5] + 0x150u);   /* 0x00D122 movea.l $150(a5),a4 */
    int i;

    for (i = 0; i < 8; i++)
        sv[i] = r->d[i];
    sv[8] = r->a[0]; sv[9] = r->a[1]; sv[10] = r->a[2];
    sv[11] = r->a[3]; sv[12] = r->a[4]; sv[13] = r->a[6];
    r->a[7] = sp - 56u;                        /* 0x00D11E movem.l */
    /* Whalefix: actually write the movem.l d0-d7/a0-a4/a6 frame (ascending). */
    for (i = 0; i < 14; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);

    if (a4 != 0u) {                            /* 0x00D126-0x00D12C */
        if (a4 == 0x0004AB12u) {
            r->a[4] = a4;
            push_long(m, r, 0x0000D130u);      /* 0x00D12E jsr (a4) */
            if (h_04AB12(m, r) < 0)
                return -1;
        } else {
            return -1;
        }
    }

    for (i = 0; i < 8; i++)                    /* 0x00D130 movem.l (a7)+ */
        r->d[i] = sv[i];
    r->a[0] = sv[8]; r->a[1] = sv[9]; r->a[2] = sv[10];
    r->a[3] = sv[11]; r->a[4] = sv[12]; r->a[6] = sv[13];
    r->a[7] = sp + 4u;                         /* 0x00D134 rts */
    return 0;
}

int Bb_00EBA0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000EBA4u);              /* 0x00EBA0 bsr.w 0x00D0BC */
    h_00D0BC(m, r);
    push_long(m, r, 0x0000EBA8u);              /* 0x00EBA4 bsr.w 0x00D11E */
    if (h_00D11E(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x00EBA8 rts */
    return 0;
}
