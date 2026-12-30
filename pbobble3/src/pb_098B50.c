/* ROM 0x098B50: spawn up to 4 sprite objects via 0x08A49C/Pb_098D46 from descriptor row A5-independent table 0x098B98[*(0x41F776)] with X offsets 0x098B90[0..3]. */
#include "pb_auto.h"

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke Pb_098D46. */
static int sub_08A49C_098D46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    wr32(m, a5 + 0x2410u, fn);                      /* 0x08A49C move.l $4(a7), $2410(a5) */
    push_word(m, r, rd16(m, a5 + 0x2414u));         /* 0x08A4A2 move.w $2414(a5), -(a7) */

    r->a[7] -= 8u;                                  /* 0x08A4A6 movem.l a4/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;                         /* 0x08A4AA lea.l $a10(a5), a6 */
    r->a[4] = a5 + 0x0C10u;                         /* 0x08A4AE lea.l $c10(a5), a4 */
    wr16(m, a5 + 0x2414u, 0u);                      /* 0x08A4B2 clr.w $2414(a5) */

    for (;;) {
        if (rd32(m, r->a[6]) == 0u) {               /* 0x08A4B6..0x08A4B8 tst.l (a6) ; bne.b $8a4c6 */
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);               /* 0x08A4BA move.l $2410(a5), (a6) */
            push_long(m, r, 0x0008A4C4u);           /* 0x08A4BE jsr ([$2410, a5]) */
            if (target == 0x00098D46u) {
                if (Pb_098D46(m, r) < 0) {
                    return -1;
                }
            } else {
                return -1;                          /* (no capture reaches it yet, not counted) */
            }
            break;                                  /* 0x08A4C4 bra.b $8a4d8 */
        }
        r->a[6] += 4u;                              /* 0x08A4C6 addq.w #$4, a6 */
        r->a[4] += 0x30u;                           /* 0x08A4C8 lea.l $30(a4), a4 */
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u); /* 0x08A4CC addq.w #$1, $2414(a5) */
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x80) {                /* 0x08A4D0..0x08A4D6 cmpi.w #$80, $2414(a5) ; blt.b $8a4b6 */
            break;                                  /* (no capture reaches it yet, not counted) */
        }
    }

    r->a[4] = rd32(m, r->a[7] + 0u);                /* 0x08A4D8 movem.l (a7)+, a4/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));        /* 0x08A4DC move.w (a7)+, $2414(a5) */
    r->a[7] += 2u;
    r->a[7] += 4u;                                  /* 0x08A4E0 rts */
    return 0;
}

int Pb_098B50(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint16_t d7w;

    r->a[0] = 0x00098B98u;                          /* 0x098B50 lea.l $98b98(pc), a0 */
    r->a[1] = 0x00098B90u;                          /* 0x098B54 lea.l $98b90(pc), a1 */
    d0w = rd16(m, 0x0041F776u);                     /* 0x098B58 move.w $41f776.l, d0 */
    d0w = (uint16_t)(d0w << 4);                     /* 0x098B5E lsl.w #$4, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] += (uint32_t)(int32_t)(int16_t)d0w;     /* 0x098B60 adda.w d0, a0 */
    d7w = 0u;                                       /* 0x098B62 moveq #$0, d7 */
    r->d[7] = 0u;

    do {
        uint32_t ptr = rd32(m, r->a[0]);            /* 0x098B64 move.l (a0)+, d0 */
        r->a[0] += 4u;
        r->d[0] = ptr;
        if (ptr != 0u) {                            /* 0x098B66 beq.b $98b86 */
            uint16_t x_off;
            r->a[2] = ptr;                          /* 0x098B68 movea.l d0, a2 */
            r->d[0] = set_word(r->d[0], d7w);       /* 0x098B6A move.w d7, d0 */
            x_off = rd16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d7w * 2u); /* 0x098B6C move.w (a1, d7.w * 2), d1 */
            r->d[1] = set_word(r->d[1], x_off);
            push_long(m, r, r->a[0]);               /* 0x098B70 movem.l a0, -(a7) */
            push_long(m, r, 0x00098D46u);           /* 0x098B74 move.l #$98d46, -(a7) */
            push_long(m, r, 0x00098B80u);           /* 0x098B7A jsr $8a49c.l */
            if (sub_08A49C_098D46(m, r) < 0) {
                return -1;
            }
            r->a[7] += 4u;                          /* 0x098B80 addq.w #$4, a7 */
            r->a[0] = rd32(m, r->a[7]);             /* 0x098B82 movem.l (a7)+, a0 */
            r->a[7] += 4u;
        }
        d7w = (uint16_t)(d7w + 1u);                 /* 0x098B86 addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7w);
    } while ((int16_t)d7w < 4);                     /* 0x098B88..0x098B8C cmpi.w #$4, d7 ; blt.b $98b64 */

    r->a[7] += 4u;                                  /* 0x098B8E rts */
    return 0;
}
