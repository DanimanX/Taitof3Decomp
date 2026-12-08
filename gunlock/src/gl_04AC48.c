/* ROM 0x04AC48: turn the object's script cursor into draw parameters.  Scale
 * D1 by sin/cos of the angle D0.b (0x4B65C), add the object's world position
 * (A4+8/A4+$C), advance the animation cursor at (A4+$A0), fetch the frame
 * offset from the script table and the frame class at (A4+$A2), fold the
 * palette nibble D5 into the offset and tail-jump into the queue routine the
 * object carries at (A4+$AC) (0x29BD8 in every capture). */
#include "gl_auto.h"

/* ROM 0x009E4E / 0x009E5E: D0 = sign-extended word of the byte table TBL
 * indexed by D0.b.  The jsr's return address is pushed and popped so the stack
 * bytes below our entry SP match the ROM's. */
static void tbl_lookup(const f3mem_t *m, f3regs_t *r, uint32_t tbl, uint32_t rts_addr)
{
    push_long(m, r, rts_addr);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, tbl + (r->d[0] & 0xFFu) * 2u);
    r->a[7] += 4u;
}

/* ROM 0x04B65C: D1 = (D1.w * sin[D0.b]) >> 6, D0 = (D3.w * sin[D0.b + 0x40]) >> 6 */
static void trig_4b65c(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d2b;
    uint16_t d3w;

    push_long(m, r, 0x00047E10u);                   /* 0x047E0A jsr $4b65c.l */
    d2b = (uint8_t)(r->d[0] & 0xFFu);               /* 0x04B65C move.b d0, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
    d3w = (uint16_t)r->d[1];                        /* 0x04B65E move.w d1, d3 */
    r->d[3] = set_word(r->d[3], d3w);
    tbl_lookup(m, r, 0x00009EF6u, 0x0004B666u);      /* 0x04B660 jsr $9e4e.l */
    /* 0x04B666 muls.w d0, d1 */
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu));
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 6);    /* 0x04B668 asr.l #$6, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0xFFu); /* 0x04B66A move.b d2, d0 */
    tbl_lookup(m, r, 0x00009F76u, 0x0004B672u);      /* 0x04B66C jsr $9e5e.l */
    /* 0x04B672 muls.w d3, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[3] & 0xFFFFu));
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);    /* 0x04B674 asr.l #$6, d0 */
    r->a[7] += 4u;                                  /* 0x04B676 rts */
}

int Gl_04AC48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3;
    uint16_t w;
    uint8_t b;

    /* 0x04AC48 move.w #$80, d0 */
    r->d[0] = set_word(r->d[0], 0x0080u);
    /* 0x04AC4C moveq #$c, d1 */
    r->d[1] = 0x0000000Cu;
    /* 0x04AC4E move.b $38(a4), d5 ; 0x04AC52 addi.b #$8, d5 ; 0x04AC56 andi.b #$f0, d5 */
    b = (uint8_t)((uint8_t)(rd8(m, a4 + 0x38u) + 8u) & 0xF0u);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | b;
    /* 0x04AC5A add.b d5, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] & 0xFFu) + b);
    /* 0x04AC5C lea.l $a0(a4), a3 */
    a3 = a4 + 0xA0u;
    r->a[3] = a3;

    /* 0x04AC60 jmp $47e0a.l -> 0x047E0A jsr $4b65c.l ; 0x047E10 add.l $8(a4), d0 */
    trig_4b65c(m, r);
    r->d[0] += rd32(m, a4 + 8u);
    r->d[1] += rd32(m, a4 + 0xCu);                  /* 0x047E14 add.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                  /* 0x047E18 move.l $10(a4), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x047E1C move.w $46(a4), d3 */

    /* 0x047E32 addi.l #$100, d2 */
    r->d[2] += 0x100u;
    /* 0x047E38 movea.l $4(a3), a0 */
    r->a[0] = rd32(m, a3 + 4u);
    /* 0x047E3C addq.w #$1, (a3) ; 0x047E3E move.w (a3), d6 */
    wr16(m, a3, (uint16_t)(rd16(m, a3) + 1u));
    w = rd16(m, a3);
    r->d[6] = set_word(r->d[6], w);
    /* 0x047E40 move.w (a0, d6.w*2), d6 */
    w = rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)w * 2u);
    r->d[6] = set_word(r->d[6], w);
    /* 0x047E44 bpl.b $47e4a */
    if ((int16_t)w < 0) {
        r->d[6] = 0x00000000u;                      /* 0x047E46 moveq #$0, d6 */
        wr16(m, a3, 0u);                            /* 0x047E48 clr.w (a3) */
    }
    /* 0x047E4A swap d3 ; 0x047E4C move.w $2(a3), d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    r->d[3] = set_word(r->d[3], rd16(m, a3 + 2u));

    /* 0x047E50 jmp ([$47e56,pc,d3.w*4]): pick the frame class handler */
    switch ((int16_t)(r->d[3] & 0xFFFFu)) {
    case 0:                                         /* 0x047E6A */
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 5));
        r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 4u));
        r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x00FFu));
        r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] >> 3));
        break;
    case 1:                                         /* 0x047E76 */
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 4));
        r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 8u));
        r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x00FFu));
        r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] >> 4));
        break;
    case 2:                                         /* 0x047E82 */
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 3));
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - (uint16_t)r->d[3]));
        break;
    case 3:                                         /* 0x047E8A */
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 3));
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - (uint16_t)r->d[3]));
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[5]);
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] >> 8));
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x00F0u));
        r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x000Fu));
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        r->d[5] = set_word(r->d[5], (uint16_t)r->d[3]);
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] >> 3));
        r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - (uint16_t)r->d[3]));
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[5]));
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        break;
    default:                                        /* 0x047EAA (class 4 and up) */
        {
            uint32_t t = r->d[5];
            r->d[5] = r->d[6];
            r->d[6] = t;
        }
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[6]));
        break;
    }

    /* 0x047EAE move.w d6, d3 ; lsl/add so d3 = d6 + 2*(d6*4) = d6*9 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 2));
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3]));
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[3]));
    /* 0x047EB6 swap d3 ; andi.w #$c0 ; addi.w #$12 (the size word) */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x00C0u));
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x12u));
    /* 0x047EC0 movea.l $8(a3), a0 ; 0x047EC4 adda.w d6, a0 */
    r->a[0] = rd32(m, a3 + 8u) + (uint32_t)(int32_t)(int16_t)(r->d[6] & 0xFFFFu);
    /* 0x047EC6 movea.l $c(a3), a3 */
    r->a[3] = rd32(m, a3 + 0xCu);
    /* 0x047ECA jmp (a3) */
    if (r->a[3] == 0x00029BD8u) {
        return Gl_029BD8(m, r);
    }
    /* 0x047ECA indirect target (no capture reaches it yet, not counted) */
    return -1;
}
