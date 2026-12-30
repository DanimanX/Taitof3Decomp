/* ROM 0x0A1A68: initialize continue screen state (0x41F772 = 0xC), clear palettes/tiles via 0x0A740A, and dispatch to Pb_0A0C98 (1P) or Pb_0A1AB6. */
#include "pb_auto.h"

/* ROM 0x0A740A: load continue-screen palette/tilemap and clear sprite work slots 0x407990..0x4079C8. */
static int sPb_0A740A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x0040u);                  /* 0x0A740A move.w #$40, -(a7) */
    push_word(m, r, 0x0020u);                  /* 0x0A740E move.w #$20, -(a7) */
    push_long(m, r, 0x000863B4u);              /* 0x0A7412 move.l #$863b4, -(a7) */
    push_long(m, r, 0x000A741Eu);              /* 0x0A7418 jsr $2e0e.l */
    rc = Pb_002E0E(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 8u;                             /* 0x0A741E lea.l $8(a7), a7 */

    push_word(m, r, 0u);                       /* 0x0A7422 clr.w -(a7) */
    push_word(m, r, 0u);                       /* 0x0A7424 clr.w -(a7) */
    push_word(m, r, 0u);                       /* 0x0A7426 clr.w -(a7) */
    push_word(m, r, 0x0020u);                  /* 0x0A7428 move.w #$20, -(a7) */
    push_long(m, r, 0x00612000u);              /* 0x0A742C pea.l $612000.l */
    push_long(m, r, 0x000254FCu);              /* 0x0A7432 move.l #$254fc, -(a7) */
    push_long(m, r, 0x000A743Eu);              /* 0x0A7438 jsr $53a0.l */
    rc = Pb_0053A0(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 16u;                            /* 0x0A743E lea.l $10(a7), a7 */

    push_long(m, r, 0x000A7448u);              /* 0x0A7442 jsr $585c.l */
    rc = Pb_00585C(m, r);
    if (rc < 0) {
        return rc;
    }
    push_long(m, r, 0x000A744Eu);              /* 0x0A7448 jsr $5886.l */
    rc = Pb_005886(m, r);
    if (rc < 0) {
        return rc;
    }
    push_long(m, r, 0x000A7454u);              /* 0x0A744E jsr $58da.l */
    rc = Pb_0058DA(m, r);
    if (rc < 0) {
        return rc;
    }

    wr16(m, 0x00407990u, 0u);                  /* 0x0A7454 bra.w $a754c ; 0x0A754C clr.w $407990.l */
    wr16(m, 0x00407998u, 0u);                  /* 0x0A7552 clr.w $407998.l */
    wr16(m, 0x004079A0u, 0u);                  /* 0x0A7558 clr.w $4079a0.l */
    wr16(m, 0x004079A8u, 0u);                  /* 0x0A755E clr.w $4079a8.l */
    wr16(m, 0x004079B0u, 0u);                  /* 0x0A7564 clr.w $4079b0.l */
    wr16(m, 0x004079B8u, 0u);                  /* 0x0A756A clr.w $4079b8.l */
    wr16(m, 0x004079C0u, 0u);                  /* 0x0A7570 clr.w $4079c0.l */
    wr16(m, 0x004079C8u, 0u);                  /* 0x0A7576 clr.w $4079c8.l */
    r->a[7] += 4u;                             /* 0x0A757C rts */
    return 0;
}

int Pb_0A1A68(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    wr16(m, 0x0041F7F2u, 0x00BBu);             /* 0x0A1A68 move.w #$bb, $41f7f2.l */
    wr16(m, 0x0041F7DAu, 0u);                  /* 0x0A1A70 clr.w $41f7da.l */

    push_long(m, r, 0x000A1A7Cu);              /* 0x0A1A76 jsr $a740a.l */
    rc = sPb_0A740A(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x000A1A82u);              /* 0x0A1A7C jsr $580c.l */
    rc = Pb_00580C(m, r);
    if (rc < 0) {
        return rc;
    }

    wr16(m, 0x0041F772u, 0x000Cu);             /* 0x0A1A82 move.w #$c, $41f772.l */
    if (rd16(m, 0x0041F76Cu) == 1u) {          /* 0x0A1A8A..0x0A1A92 cmpi.w #$1, $41f76c.l ; beq.w $a0c98 */
        return Pb_0A0C98(m, r);
    }

    /* 0x0A1A96..0x0A1AB2 (no capture reaches it yet, not counted) */
    {
        uint8_t d0b = (uint8_t)(rd8(m, 0x0041F850u) + rd8(m, 0x0041F851u));
        uint16_t d0w = (uint16_t)(int16_t)(int8_t)d0b;
        uint16_t val = (uint16_t)((rd16(m, 0x0041F812u) + d0w) & 0x000Fu);

        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, 0x0041F812u, val);
        return Pb_0A1AB6(m, r);
    }
}
