/* ROM 0x0C9C70: per-player state machine tick. A4 points at the entity's
 * 16-bit state word, A3 at its data block, D7 selects player 2 (non-zero)
 * for the HUD status bytes. A negative state word takes the squash path;
 * state 0 runs the "alive" maintenance (sprite Y at A3+0xCE from the fields
 * at +0xF4/+0xEC/+0xA4, then the death-transition tests), state 1 runs the
 * countdown at A4+2 that clears the block and reports the death.
 *
 *   0C9C70  move.w (A4),D0 ; bmi 0C9D8E ; jsr ([0C9C68,PC,D0w*4]) ; rts
 *   0C9C68  table: [0]=0C9C7E (alive), [1]=0C9D2C (countdown)
 *   0C9C7E  alive: gated by A5+0x1BC4 < 0xFFA0 (timer pulled negative) */
#include "ea_auto.h"

int Ea_0C9C70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t st = rd16(m, a4);                     /* 0x0C9C70 move.w (A4),D0 */
    uint16_t w;
    int16_t sw;

    d0 = (d0 & 0xFFFF0000u) | st;

    if ((int16_t)st < 0) {                         /* 0x0C9C72 bmi -> 0C9D8E */
        wr16(m, a3 + 0x0CEu, 0x8000u);             /* 0x0C9D8E sprite hidden */
        wr16(m, a3 + 0x848u, 0u);                  /* 0x0C9D94 */
        goto done;
    }
    if (st > 1u) {                                 /* the table holds only 0/1 */
        r->d[0] = d0;
        return -1;
    }
    /* 0x0C9C76 jsr ([0C9C68,PC,D0w*4]); the return PC 0C9C7C is pushed and
     * the handler's rts pops it before this routine's own rts. */
    wr32(m, sp - 4u, 0x000C9C7Cu);
    r->a[7] = sp - 4u;

    if (st == 0u) {                                /* 0x0C9C7E alive path */
        sw = (int16_t)rd16(m, a5 + 0x1BC4u);       /* 0x0C9C7E cmpi.w #$FFA0 */
        if (sw >= (int16_t)0xFFA0) goto ret;       /* 0x0C9C84 bge -> rts */

        w = rd16(m, a3 + 0x0F4u);                  /* 0x0C9C88 */
        sw = (int16_t)rd16(m, a3 + 0x0ECu);        /* 0x0C9C8C cmp.w $EC(A3),D0 */
        if ((int16_t)w < sw) w = (uint16_t)sw;     /* 0x0C9C90 bge keeps D0 */
        w = (uint16_t)(w + rd16(m, a3 + 0x0A4u));  /* 0x0C9C96 add.w $A4(A3) */
        w = (uint16_t)(w - 0x007Au);               /* 0x0C9C9A subi.w #$7A */
        if ((int16_t)w < 0) {                      /* 0x0C9C9E bpl */
            d0 = 0u;                               /* 0x0C9CA0 moveq #0,D0 */
            w = 0u;
        } else {
            d0 = (d0 & 0xFFFF0000u) | w;
        }
        if ((int16_t)w > 0x0070) {                 /* 0x0C9CA2 cmpi.w #$70 */
            w = 0x0070u;                           /* 0x0C9CA8 move.w #$70,D0 */
            d0 = (d0 & 0xFFFF0000u) | w;
        }
        d1 = (d1 & 0xFFFF0000u) | w;               /* 0x0C9CAC move.w D0,D1 */
        w = (uint16_t)(w + w);                     /* 0x0C9CAE add.w D0,D0 */
        w = (uint16_t)(w + (uint16_t)d1);          /* 0x0C9CB0 add.w D1,D0 */
        sw = (int16_t)w;                           /* 0x0C9CB2 asr.w #1,D0 */
        w = (uint16_t)(sw >> 1);
        w = (uint16_t)(w + 0xFEEAu);               /* 0x0C9CB4 addi.w #$FEEA */
        d0 = (d0 & 0xFFFF0000u) | w;
        wr16(m, a3 + 0x0CEu, w);                   /* 0x0C9CB8 sprite Y */

        if ((int16_t)rd16(m, a5 + 0x1BACu) < 0x01B0) goto ret; /* 0x0C9CBC */
        if ((int16_t)rd16(m, a3 + 0x086u) < 0) goto ret;       /* 0x0C9CC4 */
        if ((int16_t)rd16(m, a3 + 0x002u) >= 0) goto ret;      /* 0x0C9CCA */
        if (rd32(m, a3) == 0x0001FF01u) goto ret;              /* 0x0C9CD0 */
        if ((int32_t)rd32(m, a3 + 0x09Cu) <= 0) goto ret;      /* 0x0C9CD8 */
        if ((int16_t)rd16(m, a3 + 0x066u) <= 0x007A)           /* 0x0C9CDE */
            goto death;                                        /* 0x0C9CE4 ble */
        w = (uint16_t)(rd16(m, a3 + 0x0EEu) +                /* 0x0C9CE8 */
                       rd16(m, a3 + 0x0A0u));                /* 0x0C9CEC */
        w = (uint16_t)(w - 0xFF92u);                         /* 0x0C9CF0 */
        d0 = (d0 & 0xFFFF0000u) | w;
        if (w > 4u) goto ret;                                /* 0x0C9CF4 bhi */
        {
            uint32_t p = rd32(m, a3 + 0x0AEu);               /* 0x0C9CFA tst.l */
            if ((int32_t)p <= 0) goto ret;                   /* 0x0C9CFE ble */
            d0 = rd32(m, p + 0x000Cu);                       /* 0x0C9D00 ([$AE,A3],$C) */
            d0 &= 0x00008000u;                               /* 0x0C9D08 andi.l #$8000 */
        }
        if (d0 == 0u) goto ret;                              /* 0x0C9D0E beq */
        wr16(m, a4, 1u);                                     /* 0x0C9D10 -> state 1 */
        wr16(m, a4 + 2u, 0x0088u);                           /* 0x0C9D14 */
        wr16(m, a3 + 0x82Au, 0x00B4u);                       /* 0x0C9D1A */
        wr16(m, a3 + 0x826u, 0u);                            /* 0x0C9D20 */
        wr32(m, a3 + 0x05Au, 0u);                            /* 0x0C9D24 */
        /* 0x0C9D28 bra 0C9D2C: falls into the countdown handler */
    }

    /* 0x0C9D2C countdown handler (state 1, or reached from the alive path) */
    if ((int16_t)rd16(m, a3) >= 0) goto count;     /* 0x0C9D2C tst.w (A3),bpl */
    if ((int16_t)(uint16_t)r->d[7] != 0) {         /* 0x0C9D30 tst.w D7,bne */
        wr8(m, a5 - 0x7F44u, 0xFFu);               /* 0x0C9D3E st.b -$7F44(A5) */
        wr8(m, a5 - 0x7F43u, 0x00u);               /* 0x0C9D42 sf.b -$7F43(A5) */
    } else {
        wr8(m, a5 - 0x7F48u, 0xFFu);               /* 0x0C9D34 st.b -$7F48(A5) */
        wr8(m, a5 - 0x7F47u, 0x00u);               /* 0x0C9D38 sf.b -$7F47(A5) */
    }
count:
    w = (uint16_t)(rd16(m, a4 + 2u) - 1u);         /* 0x0C9D46 subq.w #1,$2(A4) */
    wr16(m, a4 + 2u, w);
    if ((int16_t)w < 0) goto death;                /* 0x0C9D4A bmi */
    if ((int16_t)w >= 0x0018) {                    /* 0x0C9D4C cmpi.w #$18 */
        wr16(m, a3 + 0x0A4u, (uint16_t)(rd16(m, a3 + 0x0A4u) - 1u)); /* 0C9D54 */
        wr16(m, a3 + 0x0A6u, 0u);                  /* 0x0C9D58 clr.w $A6(A3) */
    }
    wr32(m, a3 + 0x0A0u, rd32(m, a3 + 0x0A0u) - 0x00018000u); /* 0x0C9D5C */
    wr32(m, a3 + 0x0C2u, 0u);                      /* 0x0C9D64 */
    wr32(m, a3 + 0x0C6u, 0u);                      /* 0x0C9D68 */
    wr32(m, a3 + 0x048u, 0u);                      /* 0x0C9D6C */
    wr32(m, a3 + 0x04Au, 0u);                      /* 0x0C9D70 */
    wr16(m, a3 + 0x826u, 0u);                      /* 0x0C9D74 */
    wr32(m, a3 + 0x05Au, 0u);                      /* 0x0C9D78 */
    wr16(m, a3 + 0x0CEu, 0x8000u);                 /* 0x0C9D7C */
    wr8(m, a3 + 0x848u, 0xFFu);                    /* 0x0C9D82 st.b $848(A3) */
    wr8(m, a5 + 0x1C70u, 0xFFu);                   /* 0x0C9D86 st.b $1C70(A5) */
    goto ret;                                      /* 0x0C9D8A rts */

death:                                             /* 0x0C9D8C st.b (A4) */
    wr8(m, a4, 0xFFu);                             /* marks the state negative */
    wr16(m, a3 + 0x0CEu, 0x8000u);                 /* 0x0C9D8E */
    wr16(m, a3 + 0x848u, 0u);                      /* 0x0C9D94 */
ret:
    r->a[7] = sp;                                  /* handler rts pops 0C9C7C */
done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                             /* 0x0C9C7C rts */
    return 0;
}
