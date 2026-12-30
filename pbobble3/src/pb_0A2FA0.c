/* ROM 0x0A2FA0: initialize stage/ending graphics screen (clear sprites/VRAM, load tiles, set state 0x16, play SFX 0x1C, reset tilemap dirty flags). */
#include "pb_auto.h"

/* ROM 0x0A740A: load palette/tilemap graphics via 0x002E0E/0x0053A0/0x0058xx and clear score/temp words 0x407990..0x4079C8. */
static int sub_0A740A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x0040u);                       /* 0x0A740A move.w #$40, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x0A740E move.w #$20, -(a7) */
    push_long(m, r, 0x000863B4u);                   /* 0x0A7412 move.l #$863b4, -(a7) */
    push_long(m, r, 0x000A741Eu);                   /* 0x0A7418 jsr $2e0e.l */
    if ((rc = Pb_002E0E(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x0A741E lea.l $8(a7), a7 */

    push_word(m, r, 0x0000u);                       /* 0x0A7422 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0A7424 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0A7426 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x0A7428 move.w #$20, -(a7) */
    push_long(m, r, 0x00612000u);                   /* 0x0A742C pea.l $612000.l */
    push_long(m, r, 0x000254FCu);                   /* 0x0A7432 move.l #$254fc, -(a7) */
    push_long(m, r, 0x000A743Eu);                   /* 0x0A7438 jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) return rc;
    r->a[7] += 16u;                                 /* 0x0A743E lea.l $10(a7), a7 */

    push_long(m, r, 0x000A7448u);                   /* 0x0A7442 jsr $585c.l */
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A744Eu);                   /* 0x0A7448 jsr $5886.l */
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x000A7454u);                   /* 0x0A744E jsr $58da.l */
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;

    wr16(m, 0x00407990u, 0u);                       /* 0x0A7454..0x0A754C bra.w $a754c ; clr.w $407990.l */
    wr16(m, 0x00407998u, 0u);                       /* 0x0A7552 clr.w $407998.l */
    wr16(m, 0x004079A0u, 0u);                       /* 0x0A7558 clr.w $4079a0.l */
    wr16(m, 0x004079A8u, 0u);                       /* 0x0A755E clr.w $4079a8.l */
    wr16(m, 0x004079B0u, 0u);                       /* 0x0A7564 clr.w $4079b0.l */
    wr16(m, 0x004079B8u, 0u);                       /* 0x0A756A clr.w $4079b8.l */
    wr16(m, 0x004079C0u, 0u);                       /* 0x0A7570 clr.w $4079c0.l */
    wr16(m, 0x004079C8u, 0u);                       /* 0x0A7576 clr.w $4079c8.l */
    r->a[7] += 4u;                                  /* 0x0A757C rts */
    return 0;
}

/* ROM 0x08C84A: clear bit 6 of A5+0x2EDC and mark tilemap layers 0 and 1 (0..0xE7) dirty via Pb_08BDB8. */
static int sub_08C84A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 12u;               /* 0x08C84A movem.l d0-d1/a0, -(a7) */
    uint32_t a0 = r->a[5] + 0x2EDCu;                /* 0x08C84E lea.l $2edc(a5), a0 */
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    wr16(m, save_sp - 2u, 0x0006u);                 /* 0x08C852..0x08C856 move.w #$6, -(a7) ; move.w (a7)+, d0 */
    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~(1u << 6))); /* 0x08C858..0x08C862 bclr.b d0, (a0) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C864 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 12u;

    push_word(m, r, 0x00E7u);                       /* 0x08C868 move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08C86C move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08C870 move.w #$0, -(a7) */
    push_long(m, r, 0x0008C87Au);                   /* 0x08C874 jsr $8bdb8.l */
    if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
    r->a[7] += 6u;                                  /* 0x08C87A lea.l $6(a7), a7 */

    push_word(m, r, 0x00E7u);                       /* 0x08C87E move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08C882 move.w #$0, -(a7) */
    push_word(m, r, 0x0001u);                       /* 0x08C886 move.w #$1, -(a7) */
    push_long(m, r, 0x0008C890u);                   /* 0x08C88A jsr $8bdb8.l */
    if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
    r->a[7] += 6u;                                  /* 0x08C890 lea.l $6(a7), a7 */

    r->a[7] += 4u;                                  /* 0x08C894 rts */
    return 0;
}

int Pb_0A2FA0(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000A2FA6u);                   /* 0x0A2FA0 jsr $580c.l */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2FACu);                   /* 0x0A2FA6 jsr $a740a.l */
    if ((rc = sub_0A740A(m, r)) < 0) return rc;

    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A2FAC clr.w $41f7da.l */
    wr16(m, 0x0041F772u, 0x0016u);                  /* 0x0A2FB2 move.w #$16, $41f772.l */
    wr16(m, 0x0041F7F2u, 0u);                       /* 0x0A2FBA move.w #$0, $41f7f2.l */

    push_word(m, r, 0x001Cu);                       /* 0x0A2FC2 move.w #$1c, -(a7) */
    push_long(m, r, 0x000A2FCCu);                   /* 0x0A2FC6 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0A2FCC lea.l $2(a7), a7 */

    push_long(m, r, 0x000A2FD6u);                   /* 0x0A2FD0 jsr $8c84a.l */
    if ((rc = sub_08C84A(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2FDCu);                   /* 0x0A2FD6 jsr $8c896.l */
    if ((rc = Pb_08C896(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A2FDC rts */
    return 0;
}
