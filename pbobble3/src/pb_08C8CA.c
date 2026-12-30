/* ROM 0x08C8CA: if bit 6 of A5+0x2EDC is set, init slot D0.w in A5+0x2E1C via 0x08C964(0x08C9B4). */
#include "pb_auto.h"

/* ROM 0x08C9B4: initialize slot A4 with velocity, direction D0.w, param D1.w, and callback 0x08C9F6. */
static int sub_08C9B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];

    wr32(m, a4 + 0x18u, 0x00040000u);               /* 0x08C9B4 move.l #$40000, $18(a4) */
    wr32(m, a4 + 0x1Cu, 0xFFFFC000u);               /* 0x08C9BC move.l #$ffffc000, $1c(a4) */
    wr16(m, a4 + 0x2Cu, d0w);                       /* 0x08C9C4 move.w d0, $2c(a4) */
    if (d0w != 0u) {                                /* 0x08C9C8 beq.b $8c9d2 */
        wr32(m, a4 + 0x18u, (uint32_t)(-(int32_t)rd32(m, a4 + 0x18u))); /* 0x08C9CA neg.l $18(a4) */
        wr32(m, a4 + 0x1Cu, (uint32_t)(-(int32_t)rd32(m, a4 + 0x1Cu))); /* 0x08C9CE neg.l $1c(a4) */
    }
    wr16(m, a4 + 0x24u, d1w);                       /* 0x08C9D2 move.w d1, $24(a4) */
    wr16(m, a4 + 0x04u, 0x00DFu);                   /* 0x08C9D6 move.w #$df, $4(a4) */
    wr16(m, a4 + 0x08u, 0x0010u);                   /* 0x08C9DC move.w #$10, $8(a4) */
    wr32(m, a4 + 0x10u, 0u);                        /* 0x08C9E2 clr.l $10(a4) */
    wr32(m, a4 + 0x14u, 0u);                        /* 0x08C9E6 clr.l $14(a4) */
    wr32(m, a4 + 0x28u, 0u);                        /* 0x08C9EA clr.l $28(a4) */
    wr32(m, a4 + 0x00u, 0x0008C9F6u);               /* 0x08C9EE move.l #$8c9f6, (a4) */
    r->a[7] += 4u;                                  /* 0x08C9F4 rts */
    return 0;
}

/* ROM 0x08C964: dispatch callback at (SP+4) on slot D7=*(SP+8) in A5+0x2E1C table. */
static int sub_08C964(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6_frame;
    uint16_t d7w;

    push_long(m, r, r->a[6]);                       /* 0x08C964 link.w a6, #$0 */
    a6_frame = r->a[7];
    r->a[6] = a6_frame;

    r->a[7] -= 52u;                                 /* 0x08C968 movem.l d0-d7/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);
    wr32(m, r->a[7] + 32u, r->a[0]);
    wr32(m, r->a[7] + 36u, r->a[1]);
    wr32(m, r->a[7] + 40u, r->a[2]);
    wr32(m, r->a[7] + 44u, r->a[3]);
    wr32(m, r->a[7] + 48u, r->a[4]);

    d7w = rd16(m, a6_frame + 0x0Cu);                /* 0x08C96C move.w $c(a6), d7 */
    r->d[7] = (uint32_t)d7w * 0x30u;                /* 0x08C970..0x08C978 lea $2e1c(a5),a4 ; mulu #$30,d7 ; lea (a4,d7.w),a4 */
    r->a[4] = r->a[5] + 0x2E1Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[7];

    if (rd32(m, a6_frame + 8u) != 0x0008C9B4u) {    /* 0x08C97C jsr ([$8, a6]) */
        return -1;
    }
    push_long(m, r, 0x0008C982u);
    if (sub_08C9B4(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08C982 movem.l (a7)+, d0-d7/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[4] = rd32(m, r->a[7] + 48u);

    r->a[7] = a6_frame;                             /* 0x08C986 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08C988 rts */
    return 0;
}

int Pb_08C8CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0;
    uint8_t bit_set;

    r->a[7] = save_sp;                              /* 0x08C8CA movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    a0 = r->a[5] + 0x2EDCu;                         /* 0x08C8CE lea.l $2edc(a5), a0 */
    push_word(m, r, 0x0006u);                       /* 0x08C8D2..0x08C8D6 move.w #$6, -(a7) ; move.w (a7)+, d0 */
    r->a[7] += 2u;
    bit_set = (rd8(m, a0) & 0x40u) != 0u;           /* 0x08C8D8..0x08C8E2 btst.l d0, (a0) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C8E4 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp;

    if (bit_set) {                                  /* 0x08C8E8 beq.b $8c8f8 */
        push_word(m, r, (uint16_t)r->d[0]);         /* 0x08C8EA move.w d0, -(a7) */
        push_long(m, r, 0x0008C9B4u);               /* 0x08C8EC move.l #$8c9b4, -(a7) */
        push_long(m, r, 0x0008C8F6u);               /* 0x08C8F2 jsr $8c964(pc) */
        if (sub_08C964(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;                              /* 0x08C8F6 addq.w #$6, a7 */
    }

    r->a[7] += 4u;                                  /* 0x08C8F8 rts */
    return 0;
}
