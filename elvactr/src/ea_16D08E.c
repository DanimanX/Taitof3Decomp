/* ROM 0x16D08E: arm the object at A4 (timer +0x60 = 1, phase +0x56 = 2) and,
 * when its mode word +0x5C is not 2, ask 0x5986 whether the object is ahead of
 * it and toggle the +0xAD flip bit (0x58E2) when it is; mode 2 instead sets
 * the +0x5E bits 14/10, puts +0x96 = 0x62, phase 5 and sets +0xAD (0x16D0CE). */
#include "ea_auto.h"

/* 0x16D0CE: bset.b #0,$ad(a4) - set bit 0 of the byte at A4+0xAD. */
static void s_16d0ce(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) | 0x01u)); /* 0x16D0CE */
    r->a[7] += 4u;                                 /* 0x16D0D4 rts */
}

/* 0x58E2: bchg.b #0,$ad(a4) - toggle bit 0 of the byte at A4+0xAD. */
static void s_58e2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) ^ 0x01u)); /* 0x0058E2 */
    r->a[7] += 4u;                                 /* 0x0058E8 rts */
}

/* 0x5986: D0 = (0x471A(...) > $46(a4) ? 1 : 0) ^ $ac(a4). */
static void s_5986(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int gt;

    push_long(m, r, 0x00598Au);                    /* 0x005986 jsr $471a.w */
    (void)Ea_00471A(m, r);

    gt = (int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x0046u); /* 0x00598A cmp.w */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (gt ? 0xFFu : 0x00u); /* 0x00598E sgt.b d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));    /* 0x005990 andi.w #1,d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x00ACu));       /* 0x005994 move.w $ac(a4),d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] ^ (uint16_t)r->d[1])); /* 0x005998 */
    r->a[7] += 4u;                                 /* 0x00599A rts */
}

int Ea_16D08E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t f;

    wr16(m, a4 + 0x0060u, 1u);                     /* 0x16D08E move.w #1,$60(a4) */
    wr16(m, a4 + 0x0056u, 2u);                     /* 0x16D094 move.w #2,$56(a4) */

    if (rd16(m, a4 + 0x005Cu) == 2u) {             /* 0x16D09A cmpi.w #2,$5c(a4) */
        f = (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x0002u); /* 0x16D0A2 bfset {14:1} */
        wr16(m, a4 + 0x005Eu, f);
        f = (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x0020u); /* 0x16D0A8 bfset {10:1} */
        wr16(m, a4 + 0x005Eu, f);
        wr16(m, a4 + 0x0096u, 0x0062u);            /* 0x16D0AE move.w #$62,$96(a4) */
        wr16(m, a4 + 0x0056u, 5u);                 /* 0x16D0B4 move.w #5,$56(a4) */
        push_long(m, r, 0x16D0BEu);                /* 0x16D0BA bsr.w $16d0ce */
        s_16d0ce(m, r);
    } else {                                       /* 0x16D0A0 bne.b $16d0c0 */
        push_long(m, r, 0x16D0C4u);                /* 0x16D0C0 jsr $5986.w */
        s_5986(m, r);
        if ((uint16_t)r->d[0] != 0u) {             /* 0x16D0C4 tst.w d0 ; beq.b */
            push_long(m, r, 0x16D0CCu);            /* 0x16D0C8 jsr $58e2.w */
            s_58e2(m, r);
        }
    }
    r->a[7] += 4u;                                 /* 0x16D0CC rts */
    return 0;
}
