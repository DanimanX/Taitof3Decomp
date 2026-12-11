/* ROM 0x00E800: last step of the 0x00E772 scanline/span writer: advance D6 and
 * run the 0x0E78C span loop (which may branch back into the 0x0E772 entry
 * block), then clear the two header words of the sprite list at A5-0x5CA4. */
#include "gl_auto.h"

/* divs.w: 32-bit dividend / 16-bit divisor -> quotient in the low word,
 * remainder in the high word; the register is left unchanged on overflow. */
static int divs_w32(uint32_t *reg, int16_t divisor)
{
    int32_t num = (int32_t)*reg;
    int32_t q, rem;

    if (divisor == 0)
        return -1;
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767)
        return -1;
    rem = num % (int32_t)divisor;
    *reg = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
    return 0;
}

int Gl_00E800(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx;

    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));          /* 0x00E800 addq.w #$1,d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));          /* 0x00E802 dbra d7,$e78c */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_E78C;
    goto L_E816;

L_E80A:
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));          /* 0x00E80A addq.w #$1,d6 */
    r->a[4] += 2u;                                                  /* 0x00E80C addq.l #$2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));          /* 0x00E80E dbra d7,$e78c */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_E78C;
    goto L_E816;

L_E78C:
    r->d[1] = rd32(m, r->a[4]);                                     /* 0x00E78C move.l (a4)+,d1 */
    r->a[4] += 4u;
    r->d[1] -= r->a[1];                                             /* 0x00E78E sub.l a1,d1 */
    {
        int16_t divisor = (int16_t)rd16(m, r->a[4]);                /* 0x00E790 divs.w (a4)+,d1 */
        r->a[4] += 2u;
        if (divs_w32(&r->d[1], divisor) < 0)                        /* 0x00E792 bvs.b $e788 */
            goto L_E788;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));     /* 0x00E794 add.w d4,d1 */
    if ((uint16_t)r->d[1] >= (uint16_t)r->d[5])                     /* 0x00E796 cmp.w d5,d1 ; 0x00E798 bcc.b $e772 */
        goto L_E772;
    if ((uint16_t)r->d[1] == (uint16_t)r->d[3])                     /* 0x00E79A cmp.w d3,d1 ; 0x00E79C beq.b $e80a */
        goto L_E80A;
    if ((int16_t)r->d[1] < (int16_t)r->d[3])                        /* 0x00E79E blt.b $e7ce */
        goto L_E7CE;

L_E7A0:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4]));                  /* 0x00E7A0 move.w (a4)+,d2 */
    r->a[4] += 2u;
    r->d[0] = (uint16_t)(r->d[6] - r->d[3]);                        /* 0x00E7A2 move.w d6,d0 ; 0x00E7A4 sub.w d3,d0 */

L_E7A6:
    idx = (uint32_t)((int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 2);
    wr8(m, r->a[2] + 0x4000u + idx, (uint8_t)r->d[2]);              /* 0x00E7A6 move.b d2,$4000(a2,d3.w*2) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x01FFu));     /* 0x00E7AC andi.w #$1ff,d0 */
    wr16(m, r->a[2] + idx, (uint16_t)r->d[0]);                      /* 0x00E7B0 move.w d0,(a2,d3.w*2) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));          /* 0x00E7B4 subq.w #$1,d0 */
    wr16(m, r->a[2] + 0x6000u + idx,
         rd16(m, r->a[3] + (uint32_t)((int32_t)(int16_t)(r->d[2] & 0xFFFFu) * 2))); /* 0x00E7B6 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 1u));          /* 0x00E7BE addq.w #$1,d3 */
    if ((uint16_t)r->d[3] != (uint16_t)r->d[1])                     /* 0x00E7C0 cmp.w d1,d3 ; 0x00E7C2 bne.b $e7a6 */
        goto L_E7A6;
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));          /* 0x00E7C4 addq.w #$1,d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));          /* 0x00E7C6 dbra d7,$e78c */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_E78C;
    goto L_E816;

L_E7CE:
    r->d[3] = (uint16_t)r->d[1];                                    /* 0x00E7CE move.w d1,d3 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));          /* 0x00E7D0 addq.w #$1,d6 */
    r->a[4] += 2u;                                                  /* 0x00E7D2 addq.l #$2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));          /* 0x00E7D4 dbra d7,$e78c */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_E78C;
    goto L_E816;

/* 0x00E7DC..0x00E806 is the backward-fill twin of 0x00E7A0..0x00E7C6. No
 * branch taken from 0x00E800 (nor any other branch in this block) reaches it;
 * it is left out. */

L_E772:
    if ((int16_t)r->d[1] <= (int16_t)r->d[4])                       /* 0x00E772 cmp.w d4,d1 ; 0x00E774 ble.b $e782 */
        goto L_E782;
    r->d[1] = set_word(r->d[1], 0x00E0u);                           /* 0x00E776 move.w #$e0,d1 */
    if ((uint16_t)r->d[1] != (uint16_t)r->d[3])                     /* 0x00E77A cmp.w d3,d1 ; 0x00E77C bne.b $e79e */
        goto L_E79E;
L_E788:
    goto L_E816;                                                    /* 0x00E77E / 0x00E788 bra.w $e816 */

L_E782:
    r->d[1] = 0xFFFFFFFFu;                                          /* 0x00E782 moveq #$ff,d1 */
    if ((uint16_t)r->d[1] != (uint16_t)r->d[3])                     /* 0x00E784 cmp.w d3,d1 ; 0x00E786 bne.b $e79e */
        goto L_E79E;
    goto L_E816;

L_E79E:
    if ((int16_t)r->d[1] < (int16_t)r->d[3])                        /* 0x00E79E blt.b $e7ce */
        goto L_E7CE;
    goto L_E7A0;

L_E816:
    r->a[0] = rd32(m, 0x408000u - 0x5CA4u);                         /* 0x00E816 movea.l -$5ca4(a5),a0 */
    wr16(m, r->a[0] - 2u, 0u);                                      /* 0x00E81A clr.w -$2(a0) */
    wr16(m, r->a[0] + 0x01C0u, 0u);                                 /* 0x00E81E clr.w $1c0(a0) */
    r->a[7] += 4u;                                                  /* 0x00E822 rts */
    return 0;
}
