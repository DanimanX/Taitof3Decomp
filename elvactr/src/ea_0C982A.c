/* ROM 0x0C982A: timeout for the A5+0x1C76 phase. Once A5+0x1C76 is clear and
 * A5+0x1C02 reads 2, clamp A5+0x1C16 to 0x257 and, while A5+0x1BF4 and
 * A5+0x1C22 both last, count A5+0x1C78 up; past 0x12C it sets the A5+0x1C76
 * flag and walks the 0x41D920-count list at 0x41D924 for an object whose byte
 * (A0) is negative and whose +8 word is 3: that object's low two bits are
 * cleared and A5+0x1C14/A5+0x1C22 are cleared with A5+0x1BC2 raised. With no
 * A5+0x1BF4 or A5+0x1C22 the counter at A5+0x1C78 restarts from zero. */
#include "ea_auto.h"

/* Capture: elvactr/work/recipes/0C982A.env - four runs (deep path with the
 * clamp + list scan, counter<=0x12C, scan finding nothing, A5+0x1BF4 == 0),
 * merged with scripts/cap_concat.py. */

int Ea_0C982A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint32_t a0, a1;

    if (rd16(m, a5 + 0x1C76u) != 0u) goto l_92;    /* 0x0C982A tst.w ; bne.b */
    if (rd16(m, a5 + 0x1C02u) != 2u) goto l_92;    /* 0x0C9830 cmpi.w #$2 ; bne.b */
    if ((int16_t)rd16(m, a5 + 0x1C16u) > 0x0257)   /* 0x0C9838 cmpi.w #$257 ; ble.b */
        wr16(m, a5 + 0x1C16u, 0x0257u);            /* 0x0C9840 */
    if (rd16(m, a5 + 0x1BF4u) == 0u) goto l_94;    /* 0x0C9846 tst.w ; beq.b */
    if (rd16(m, a5 + 0x1C22u) == 0u) goto l_94;    /* 0x0C984C tst.w ; beq.b */
    /* 0x0C9852 addq.w #$1,$1c78(a5) ; 0x0C9856 cmpi.w #$12c ; ble.b */
    wr16(m, a5 + 0x1C78u, (uint16_t)(rd16(m, a5 + 0x1C78u) + 1u));
    if ((int16_t)rd16(m, a5 + 0x1C78u) <= 0x012C) goto l_92;

    wr8(m, a5 + 0x1C76u, 0xFFu);                   /* 0x0C985E st.b $1c76(a5) */
    d0 = set_word(r->d[0], rd16(m, 0x0041D920u));  /* 0x0C9862 move.w $41d920,d0 */
    r->d[0] = d0;
    a1 = 0x0041D924u;                              /* 0x0C9868 lea.l $41d924.l,a1 */
    for (;;) {
        a0 = rd32(m, a1);                          /* 0x0C986E movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;
        r->a[1] = a1;
        if ((int8_t)rd8(m, a0) < 0) {              /* 0x0C9870 tst.b (a0) ; bpl.b */
            if (rd16(m, a0 + 0x0008u) == 3u) {     /* 0x0C9874 cmpi.w #$3,$8(a0) */
                wr8(m, a0, (uint8_t)(rd8(m, a0) & 0x03u)); /* 0x0C987C andi.b #$3,(a0) */
                wr16(m, a5 + 0x1C14u, 0u);         /* 0x0C9880 clr.w $1c14(a5) */
                wr16(m, a5 + 0x1C22u, 0u);         /* 0x0C9884 clr.w $1c22(a5) */
                wr8(m, a5 + 0x1BC2u, 0xFFu);       /* 0x0C9888 st.b $1bc2(a5) */
                r->a[7] += 4u;                     /* 0x0C988C rts */
                return 0;
            }
        }
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x0C988E dbra d0,$c986e */
        r->d[0] = d0;
        if ((uint16_t)d0 == 0xFFFFu) break;
    }

l_92:
    r->a[7] += 4u;                                 /* 0x0C9892 rts */
    return 0;

l_94:
    wr16(m, a5 + 0x1C78u, 0u);                     /* 0x0C9894 clr.w $1c78(a5) */
    r->a[7] += 4u;                                 /* 0x0C9898 rts */
    return 0;
}
