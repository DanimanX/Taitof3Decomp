/* ROM 0x0640F2: queue sprite entry for object A4 into layer list A5+0x1E06[layer] if A4+0xB4 == 0, stopping before 0x004954 data call. */
#include "pb_auto.h"

int Pb_0640F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w;
    uint32_t a1, a2, d2_addr;

    if (rd16(m, a4 + 0x00B4u) != 0u) {             /* 0x0640F2..0x0640F6 tst.w $b4(a4) ; bne.b $6416c */
        r->a[7] += 4u;                              /* 0x06416C rts */
        return 0;
    }

    d0w = rd16(m, a4 + 0x0046u);                    /* 0x0640F8 move.w $46(a4), d0 */
    d1w = rd16(m, a4 + 0x004Au);                    /* 0x0640FC move.w $4a(a4), d1 */
    d0w = (uint16_t)(d0w + rd16(m, a4 + 0x0052u));  /* 0x064100 add.w $52(a4), d0 */
    d1w = (uint16_t)(d1w + rd16(m, a4 + 0x0054u));  /* 0x064104 add.w $54(a4), d1 */
    d0w = (uint16_t)(d0w - rd16(m, a5 + 0x1CC8u));  /* 0x064108 sub.w $1cc8(a5), d0 */
    d1w = (uint16_t)(d1w - rd16(m, a5 + 0x1CCAu));  /* 0x06410C sub.w $1cca(a5), d1 */

    a1 = rd32(m, a4 + 0x0008u);                     /* 0x064110 movea.l $8(a4), a1 */
    d3w = rd16(m, a1);                              /* 0x064114 move.w (a1), d3 */
    d2w = rd16(m, a1 + 2u);                         /* 0x064116 move.w $2(a1), d2 */
    d2w = (uint16_t)(d2w + 1u);                     /* 0x06411A addq.w #$1, d2 */
    d3w = (uint16_t)(d3w + 1u);                     /* 0x06411C addq.w #$1, d3 */
    d2w = (uint16_t)(d2w << 3);                     /* 0x06411E lsl.w #$3, d2 */
    d3w = (uint16_t)(d3w << 4);                     /* 0x064120 lsl.w #$4, d3 */
    d0w = (uint16_t)(d0w - d2w);                    /* 0x064122 sub.w d2, d0 */
    d1w = (uint16_t)(d1w - d3w);                    /* 0x064124 sub.w d3, d1 */

    d2w = (uint16_t)(rd16(m, a4 + 0x004Eu) & 7u);   /* 0x064126..0x06412A move.w $4e(a4), d2 ; andi.w #$7, d2 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[1] = a1;

    a2 = a5 + 0x1DF6u + (uint32_t)(int32_t)(int16_t)d2w * 2u; /* 0x06412E..0x064132 lea.l $1df6(a5), a2 ; lea.l (a2, d2.w * 2), a2 */
    r->a[2] = a2;
    if (rd16(m, a2) != 0u) {                        /* 0x064136..0x064138 tst.w (a2) ; beq.b $64166 */
        wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));  /* 0x06413A subq.w #$1, (a2) */
        d2_addr = a5 + 0x1E06u + (uint32_t)(int32_t)(int16_t)d2w * 4u; /* 0x06413C..0x064144 lea.l $1e06(a5), a2 ; lea.l (a2, d2.w * 4), a2 ; move.l a2, d2 */
        r->d[2] = d2_addr;
        a2 = rd32(m, d2_addr);                      /* 0x064146 movea.l (a2), a2 */
        a2 -= 2u; wr16(m, a2, 0u);                  /* 0x064148 move.w #$0, -(a2) */
        a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00ACu)); /* 0x06414C move.w $ac(a4), -(a2) */
        a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x0096u)); /* 0x064150 move.w $96(a4), -(a2) */
        a2 -= 2u; wr16(m, a2, d1w);                 /* 0x064154 move.w d1, -(a2) */
        a2 -= 2u; wr16(m, a2, d0w);                 /* 0x064156 move.w d0, -(a2) */
        a2 -= 2u; wr16(m, a2, 0u);                  /* 0x064158 move.w #$0, -(a2) */
        a2 -= 2u; wr16(m, a2, 0u);                  /* 0x06415C move.w #$0, -(a2) */
        a2 -= 4u; wr32(m, a2, a1);                  /* 0x064160 move.l a1, -(a2) */
        r->a[2] = a2;
        wr32(m, d2_addr, a2);                       /* 0x064162 move.l a2, (d2.l) */
    }
    /* Capture stops at 0x064166 jsr $4954.l (data table / Line-A 0xA12A at 0x004966; F3_EXIT=064166,0803CC F3_INJECT_ABORT=1, SP stays at entry_SP). */
    return 0;
}
