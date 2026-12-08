/* ROM 0x03BDE0: fade/dissolve counter of an object: bump A4+0x26 up to 10 and
 * then refresh its 8 sprite slots (the shared 0x3BD44 tail of 0x3BCA2). */
#include "gl_auto.h"

/* ROM 0x3BD44 (the tail block of 0x3BCA2): walk the eight 0x1C-byte sprite
 * slots at A4+0xA0, ease each live slot's x/y/z velocity toward its target,
 * decrement the slot's depth (A3-0x10) by 0x40 and queue it at 0xC55F0
 * (0x029BD8, or 0x029D60 when it has passed the camera). A slot whose first
 * long is negative is free. */
static void sub_3BD44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = 0x000C55F0u;
    uint32_t a3 = a4 + 0xA0u;
    uint8_t bottom;

    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u)); /* 0x03BD44 addq.w #$1,$60(a4) */
    r->a[0] = a0;                                       /* 0x03BD48 lea.l $c55f0.l,a0 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x24u));   /* 0x03BD4E move.w $24(a4),d3 */
    r->a[3] = a3;                                       /* 0x03BD52 lea.l $a0(a4),a3 */
    r->d[7] = 7u;                                       /* 0x03BD56 moveq #$7,d7 */

    for (;;) {
        r->d[0] = rd32(m, a3);                          /* 0x03BD58 move.l (a3),d0 */
        if ((r->d[0] & 0x80000000u) != 0u) {            /* 0x03BD5A bpl.b $3bd66 */
            a3 += 0x1Cu;                                /* 0x03BD5C lea.l $1c(a3),a3 */
            r->a[3] = a3;
            r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));
            if ((uint16_t)r->d[7] != 0xFFFFu)           /* 0x03BD60 dbra d7,$3bd58 */
                continue;
            r->a[7] += 4u;                              /* 0x03BD64 rts */
            return;
        }

        r->a[1] = r->d[0];                              /* 0x03BD66 movea.l d0,a1 */
        bottom = rd8(m, r->a[1]);                       /* 0x03BD68 move.b (a1)+,d5 */
        r->a[1] += 1u;                                  /* (a1)+ */
        r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)(int8_t)bottom); /* 0x03BD6A ext.w d5 */
        if ((r->d[5] & 0x8000u) != 0u) {                /* 0x03BD6C bpl.b $3bd7e */
            wr32(m, a3, 0xFFFFFFFFu);                   /* 0x03BD6E move.l #$ffffffff,(a3) */
            a3 += 0x1Cu;                                /* 0x03BD74 lea.l $1c(a3),a3 */
            r->a[3] = a3;
            r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));
            if ((uint16_t)r->d[7] != 0xFFFFu)
                continue;
            r->a[7] += 4u;                              /* 0x03BD7C rts */
            return;
        }

        wr32(m, a3, r->a[1]);                           /* 0x03BD7E move.l a1,(a3)+ */
        a3 += 4u;
        r->d[0] = rd32(m, a3);                          /* 0x03BD80 move.l (a3),d0 */
        r->d[6] = (uint32_t)((int32_t)r->d[0] >> 5);    /* 0x03BD84 asr.l #$5,d6 */
        r->d[0] -= r->d[6];                             /* 0x03BD86 sub.l d6,d0 */
        wr32(m, a3, r->d[0]);                           /* 0x03BD88 move.l d0,(a3)+ */
        a3 += 4u;
        r->d[0] += rd32(m, a3);                         /* 0x03BD8A add.l (a3),d0 */
        wr32(m, a3, r->d[0]);                           /* 0x03BD8C move.l d0,(a3)+ */
        a3 += 4u;
        r->d[1] = rd32(m, a3);                          /* 0x03BD8E move.l (a3),d1 */
        r->d[6] = (uint32_t)((int32_t)r->d[1] >> 5);    /* 0x03BD90 asr.l #$5,d6 */
        r->d[1] -= r->d[6];                             /* 0x03BD92 sub.l d6,d1 */
        wr32(m, a3, r->d[1]);                           /* 0x03BD94 move.l d1,(a3)+ */
        a3 += 4u;
        r->d[1] += rd32(m, a3);                         /* 0x03BD96 add.l (a3),d1 */
        wr32(m, a3, r->d[1]);                           /* 0x03BD98 move.l d1,(a3)+ */
        a3 += 4u;
        r->d[2] = rd32(m, a3);                          /* 0x03BD9C move.l (a3),d2 */
        r->d[6] = (uint32_t)((int32_t)r->d[2] >> 5);    /* 0x03BD9E asr.l #$5,d6 */
        r->d[2] -= r->d[6];                             /* 0x03BDA0 sub.l d6,d2 */
        wr32(m, a3, r->d[2]);                           /* 0x03BDA2 move.l d2,(a3)+ */
        a3 += 4u;
        r->d[2] += rd32(m, a3);                         /* 0x03BDA4..0x03BDA6 add.l (a3),d2 */
        wr32(m, a3, r->d[2]);                           /* 0x03BDA8 move.l d2,(a3)+ */
        a3 += 4u;
        r->a[3] = a3;
        /* 0x03BDAA subi.l #$40,-$10(a3) */
        wr32(m, a3 - 0x10u, rd32(m, a3 - 0x10u) - 0x40u);
        if ((r->d[2] & 0x80000000u) != 0u) {            /* 0x03BDB2 tst.l d2 ; 0x03BDB4 bmi.b $3bdc2 */
            r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 6u));
            push_long(m, r, 0x0003BDCAu);               /* 0x03BDC4 jsr $29d60.l */
            Gl_029D60(m, r);
        } else {
            push_long(m, r, 0x0003BDBCu);               /* 0x03BDB6 jsr $29bd8.l */
            Gl_029BD8(m, r);
        }
        r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));
        if ((uint16_t)r->d[7] != 0xFFFFu)               /* 0x03BDBC/0x03BDCA dbra d7,$3bd58 */
            continue;
        r->a[7] += 4u;                                  /* 0x03BDC0/0x03BDCE rts */
        return;
    }
}

int Gl_03BDE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x03BDE0 move.w $26(a4),d0 ; addq.w #$1,d0 ; cmpi.w #$a,d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x26u));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
    if ((uint16_t)r->d[0] > 0x000Au) {                  /* 0x03BDEA bhi.b $3bdf4 */
        wr16(m, a4, 0u);                                /* 0x03BDF4 clr.w (a4) */
        r->a[7] += 4u;                                  /* 0x03BDF6 rts */
        return 0;
    }
    wr16(m, a4 + 0x26u, (uint16_t)r->d[0]);             /* 0x03BDEC move.w d0,$26(a4) */
    sub_3BD44(m, r);                                    /* 0x03BDF0 bra.w $3bd44 */
    return 0;
}
