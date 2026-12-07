/* ROM 0x0C4234: script step for the object at A2 - probe the tile at
 * (A2+8, A2+0xC) with 0x0BD546. Nothing there: set the movement vector
 * +0x10/+0x12 to (0x7641, -0x30FB), mirrored when the A2+1 facing byte is set,
 * and arm the next step 0xC426A. A hit resumes the 0xC431E / 0xC4352 script
 * continuations, which are not part of this routine (they are returned as -1). */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* 0x0BD516: map (D0,D1) to the A5+0x994 tile grid. D0 = 0xFFFF when the cell
 * bit is clear, 0 when it is set or the coordinates are off the grid. */
static void s_bd516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a0;

    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)));
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2)); /* 0x0BD51A asr.w #2 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {               /* 0x0BD51C bcc */
        r->d[0] = 0u;                                          /* 0x0BD542 moveq #0,d0 */
        r->a[7] += 4u;
        return;
    }
    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)));
    d1 = set_word(d1, (uint16_t)((int16_t)(uint16_t)d1 >> 1)); /* 0x0BD526 asr.w #1 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {               /* 0x0BD52C bcc */
        r->d[0] = 0u;
        r->a[7] += 4u;
        return;
    }
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;             /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                                /* 0x0BD530 */
    /* 0x0BD534 adda.w (a0,d1.w*2),a0: the row's signed offset is added to the BASE, not to the row slot */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 2));
    r->a[0] = a0;
    /* 0x0BD538 bftst (a0){0:1} - the MSB of the byte; sne.b/ext.w */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((EA_MAP_BIT(m, a0, d0)) ? 0xFFFFu : 0x0000u);   /* sne: 0xFF when the bit is set */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                             /* 0x0BD540 rts */
}

/* 0x0BD546: solid-tile test against the object list at 0x41B81C (count at
 * 0x41B818, bit 15 = empty). D0 = 0 clear, 1 blocked by the +0x3C box, 2
 * blocked by the +0x2C box, 0xFFFF from the grid miss. */
static void s_bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1, d2, a0, a1;
    int nz;

    push_word(m, r, (uint16_t)r->d[1]);            /* 0x0BD546 movem.w d0-d1,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x0BD54Cu);                    /* 0x0BD54A bsr.b $bd516 */
    s_bd516(m, r);
    nz = ((uint16_t)r->d[0] != 0u);                /* flags survive the restore */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, r->a[7] + 0u)); /* 0x0BD54C movem.w (a7)+ */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, r->a[7] + 2u));
    r->a[7] += 4u;
    if (nz) {                                      /* 0x0BD550 bne.b $bd59c */
        r->a[7] += 4u;
        return;
    }
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {       /* 0x0BD552 / 0x0BD558 bmi */
        r->d[0] = 0u;                              /* 0x0BD59A moveq #0,d0 */
        r->a[7] += 4u;
        return;
    }
    push_long(m, r, r->a[1]);                      /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, r->d[2]);
    d2 = set_word(r->d[2], rd16(m, 0x0041B818u));  /* 0x0BD55E */
    a1 = 0x0041B81Cu;                              /* 0x0BD564 lea.l $41b81c.l,a1 */
    r->d[2] = d2;
    for (;;) {
        d0 = (uint16_t)r->d[0];
        d1 = (uint16_t)r->d[1];
        a0 = rd32(m, a1);                          /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;
        /* 0x0BD56C cmp2.w $34(a0),d0 ; bcs.b $bd57c ; 0x0BD574 cmp2.w
         * $3c(a0),d1 ; bcc.b $bd5a6 - both boxes hit -> 1. */
        if ((int16_t)d0 >= (int16_t)rd16(m, a0 + 0x34u) &&
            (int16_t)d0 <= (int16_t)rd16(m, a0 + 0x36u) &&
            (int16_t)d1 >= (int16_t)rd16(m, a0 + 0x3Cu) &&
            (int16_t)d1 <= (int16_t)rd16(m, a0 + 0x3Eu)) {
            r->d[2] = rd32(m, r->a[7] + 0u);       /* 0x0BD5A6 movem.l (a7)+ */
            r->a[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->d[0] = 1u;                          /* 0x0BD5AA moveq #$1,d0 */
            r->a[7] += 4u;
            return;
        }
        /* 0x0BD57C tst.l $24(a0) ; beq.b $bd592 ; the +0x24/+0x2C box */
        if (rd32(m, a0 + 0x24u) != 0u &&
            (int16_t)d0 >= (int16_t)rd16(m, a0 + 0x24u) &&
            (int16_t)d0 <= (int16_t)rd16(m, a0 + 0x26u) &&
            (int16_t)d1 >= (int16_t)rd16(m, a0 + 0x2Cu) &&
            (int16_t)d1 <= (int16_t)rd16(m, a0 + 0x2Eu)) {
            /* 0x0BD59E movem.l (a7)+ ; moveq #$2,d0 */
            r->d[2] = rd32(m, r->a[7] + 0u);
            r->a[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->d[0] = 2u;
            r->a[7] += 4u;
            return;
        }
        /* 0x0BD592 dbra d2,$bd56a */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u));
        r->d[2] = d2;
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }
    r->d[2] = rd32(m, r->a[7] + 0u);               /* 0x0BD596 movem.l (a7)+ */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;                                  /* 0x0BD59A moveq #0,d0 */
    r->a[7] += 4u;                                 /* 0x0BD59C rts */
}

int Ea_0C4234(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp = r->a[7];

    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x000Cu)); /* 0x0C4234 move.w $c(a2),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x0008u)); /* 0x0C4238 move.w $8(a2),d0 */
    push_long(m, r, 0x0C4242u);                   /* 0x0C423C jsr $bd546.l */
    s_bd546(m, r);

    if ((int16_t)(uint16_t)r->d[0] > 0) {          /* 0x0C4242 bgt.w $c431e */
        r->a[7] = sp + 4u;
        return -1;                                 /* 0xC431E: not decompiled */
    }
    if ((uint16_t)r->d[0] != 0u) {                 /* 0x0C4246 bne.w $c4352 */
        r->a[7] = sp + 4u;
        return -1;                                 /* 0xC4352: not decompiled */
    }

    wr16(m, a2 + 0x0010u, 0x7641u);                /* 0x0C424A */
    wr16(m, a2 + 0x0012u, 0xCF05u);                /* 0x0C4250 */
    if (rd8(m, a2 + 0x0001u) != 0u)                /* 0x0C4256 tst.b $1(a2) */
        wr16(m, a2 + 0x0010u, (uint16_t)(0u - 0x7641u)); /* 0x0C425C neg.w $10(a2) */
    wr32(m, a2 + 0x0004u, 0x000C426Au);            /* 0x0C4260 */
    r->a[7] = sp + 4u;                             /* 0x0C4268 rts */
    return 0;
}
