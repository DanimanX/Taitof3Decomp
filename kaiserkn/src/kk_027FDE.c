/* ROM 0x027FDE: stream-unpack next RLE tilemap strip into 0x610050 ring buffer when camera advances past A6-0x1C. */
#include "kk_auto.h"

int Kk_027FDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d0w;
    uint32_t a0, a1, d1;

    d0w = (uint16_t)(rd16(m, a5 - 0x7EECu) + 0x00F0u);            /* 0x027FDE..0x027FE2 move.w -$7eec(a5),d0 ; addi.w #$f0,d0 */
    d0w = (uint16_t)(d0w - rd16(m, a6 - 0x1Cu));                   /* 0x027FE6 sub.w -$1c(a6),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0x0040) {                                   /* 0x027FEA..0x027FEE cmpi.w #$40,d0 ; bge.b $27ff2 */
        r->a[7] += 4u;                                             /* 0x027FF0 rts */
        return 0;
    }

    a0 = 0x00610050u;                                              /* 0x027FF2 lea.l $610050.l,a0 */
    d0w = (uint16_t)(rd16(m, a6 - 0x1Cu) + 0x0040u);               /* 0x027FF8..0x027FFC move.w -$1c(a6),d0 ; addi.w #$40,d0 */
    wr16(m, a6 - 0x1Cu, d0w);                                      /* 0x028000 move.w d0,-$1c(a6) */
    d0w = (uint16_t)(((uint16_t)(d0w + 0x0038u) & 0x01F0u) << 3);  /* 0x028004..0x02800C addi #$38 ; andi #$1f0 ; lsl #3 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 += (uint32_t)(int32_t)(int16_t)d0w;                         /* 0x02800E adda.w d0,a0 */
    r->a[0] = a0;

    a1 = rd32(m, a6 - 0x18u);                                      /* 0x028010 movea.l -$18(a6),a1 */
    r->a[1] = a1;
    d1 = rd32(m, a1);                                              /* 0x028014 move.l (a1),d1 */
    r->d[1] = d1;
    if ((int32_t)d1 >= 0) {                                        /* 0x028016 bmi.b $28032 */
        wr32(m, a6 - 0x18u, rd32(m, a6 - 0x18u) + 4u);             /* 0x028018 addi.l #$4,-$18(a6) */
        push_word(m, r, 0xC4E0u);                                  /* 0x028020 move.w #$c4e0,-(a7) */
        push_long(m, r, a0);                                       /* 0x028024 move.l a0,-(a7) */
        push_long(m, r, d1);                                       /* 0x028026 move.l d1,-(a7) */
        push_long(m, r, 0x0002802Cu);                              /* 0x028028 jsr $3fbe.w */
        if (Kk_003FBE(m, r) < 0) {
            return -1;
        }
        r->a[7] += 0x0Au;                                          /* 0x02802C adda.l #$a,a7 */
    }

    r->a[7] += 4u;                                                 /* 0x028032 rts */
    return 0;
}
