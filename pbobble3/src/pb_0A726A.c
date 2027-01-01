/* ROM 0x0A726A: clear 8 score/stat slots at 0x407990..0x4079C8, load round palettes/tilemaps for mode/stage, and stamp overlay 0 or 2. */
#include "pb_auto.h"

/* ROM 0x08CC16: load palette table 0x0BA306 via Pb_08CC2A. */
static int sub_08CC16(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, r->a[0]);                       /* 0x08CC16 movem.l a0, -(a7) */
    r->a[0] = 0x000BA306u;                          /* 0x08CC1A lea.l $ba306.l, a0 */
    push_long(m, r, 0x0008CC24u);                   /* 0x08CC20 bsr.w $8cc2a */
    if ((rc = Pb_08CC2A(m, r)) < 0) {
        return rc;
    }
    r->a[0] = rd32(m, r->a[7]);                     /* 0x08CC24 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08CC28 rts */
    return 0;
}

/* ROM 0x08CC02: load palette table 0x0B9CAE via Pb_08CC2A. */
static int sub_08CC02(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, r->a[0]);                       /* 0x08CC02 movem.l a0, -(a7) */
    r->a[0] = 0x000B9CAEu;                          /* 0x08CC06 lea.l $b9cae.l, a0 */
    push_long(m, r, 0x0008CC10u);                   /* 0x08CC0C bsr.w $8cc2a */
    if ((rc = Pb_08CC2A(m, r)) < 0) {
        return rc;
    }
    r->a[0] = rd32(m, r->a[7]);                     /* 0x08CC10 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08CC14 rts */
    return 0;
}

/* ROM 0x08C658: dispatch VRAM tilemap overlay handler by D0.w & 3. */
static int sub_08C658(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0x0003u);   /* 0x08C65C andi.w #$3, d0 */
    int rc;

    push_long(m, r, r->d[0]);                       /* 0x08C658 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], idx);
    push_long(m, r, 0x0008C666u);                   /* 0x08C660 jsr ([$8c66e, pc, d0.w * 4]) */
    switch (idx) {
    case 0u:                                        /* 0x08C67E (no capture reaches it yet, not counted) */
        if ((rc = Pb_08C67E(m, r)) < 0) {
            return rc;
        }
        break;
    case 1u:                                        /* 0x08C6C4 (no capture reaches it yet, not counted) */
        if ((rc = Pb_08C6C4(m, r)) < 0) {
            return rc;
        }
        break;
    case 2u:
        if ((rc = Pb_08C6E4(m, r)) < 0) {
            return rc;
        }
        break;
    default:                                        /* 0x08C704 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                     /* 0x08C668 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08C66C rts */
    return 0;
}

int Pb_0A726A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode;
    int rc;

    wr16(m, 0x00407990u, 0u);                       /* 0x0A726A move.w #$0, $407990.l */
    wr16(m, 0x00407998u, 0u);                       /* 0x0A7272 move.w #$0, $407998.l */
    wr16(m, 0x004079A0u, 0u);                       /* 0x0A727A move.w #$0, $4079a0.l */
    wr16(m, 0x004079A8u, 0u);                       /* 0x0A7282 move.w #$0, $4079a8.l */
    wr16(m, 0x004079B0u, 0u);                       /* 0x0A728A move.w #$0, $4079b0.l */
    wr16(m, 0x004079B8u, 0u);                       /* 0x0A7292 move.w #$0, $4079b8.l */
    wr16(m, 0x004079C0u, 0u);                       /* 0x0A729A move.w #$0, $4079c0.l */
    wr16(m, 0x004079C8u, 0u);                       /* 0x0A72A2 move.w #$0, $4079c8.l */

    mode = rd16(m, 0x0041F76Eu);                    /* 0x0A72AA cmpi.w #$1, $41f76e.l */
    if (mode == 1u) {                               /* 0x0A72B2 bne.b $a72e2 */
        r->d[0] = set_word(r->d[0], rd16(m, 0x0041F77Eu)); /* 0x0A72B4 move.w $41f77e.l, d0 */
        r->d[1] = set_word(r->d[1], 2u);            /* 0x0A72BA move.w #$2, d1 */
        push_long(m, r, 0x000A72C4u);               /* 0x0A72BE jsr $8cc16.l */
        if ((rc = sub_08CC16(m, r)) < 0) return rc;
        push_long(m, r, 0x000A72CAu);               /* 0x0A72C4 jsr $8cc02.l */
        if ((rc = sub_08CC02(m, r)) < 0) return rc;
        push_long(m, r, 0x000A72D0u);               /* 0x0A72CA jsr $8cd7c.l */
        if ((rc = Pb_08CD7C(m, r)) < 0) return rc;
        push_long(m, r, 0x000A72D6u);               /* 0x0A72D0 jsr $8cdaa.l */
        if ((rc = Pb_08CDAA(m, r)) < 0) return rc;
        r->d[0] = set_word(r->d[0], 2u);            /* 0x0A72D6 move.w #$2, d0 */
        push_long(m, r, 0x000A72E0u);               /* 0x0A72DA jsr $8c658.l */
        if ((rc = sub_08C658(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x0A72E0 rts */
        return 0;
    }
    if (mode == 2u) {                               /* 0x0A72E2 cmpi.w #$2, $41f76e.l ; 0x0A72EA bne.b $a731a */
        r->d[0] = set_word(r->d[0], rd16(m, 0x0041F77Eu)); /* 0x0A72EC move.w $41f77e.l, d0 */
        r->d[1] = set_word(r->d[1], 1u);            /* 0x0A72F2 move.w #$1, d1 */
        push_long(m, r, 0x000A72FCu);               /* 0x0A72F6 jsr $8cc16.l */
        if ((rc = sub_08CC16(m, r)) < 0) return rc;
        push_long(m, r, 0x000A7302u);               /* 0x0A72FC jsr $8cc02.l */
        if ((rc = sub_08CC02(m, r)) < 0) return rc;
        push_long(m, r, 0x000A7308u);               /* 0x0A7302 jsr $8cd7c.l */
        if ((rc = Pb_08CD7C(m, r)) < 0) return rc;
        push_long(m, r, 0x000A730Eu);               /* 0x0A7308 jsr $8cdaa.l */
        if ((rc = Pb_08CDAA(m, r)) < 0) return rc;
        r->d[0] = set_word(r->d[0], 0u);            /* 0x0A730E move.w #$0, d0 */
        push_long(m, r, 0x000A7318u);               /* 0x0A7312 jsr $8c658.l */
        if ((rc = sub_08C658(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x0A7318 rts */
        return 0;
    }
    r->d[0] = set_word(r->d[0], rd16(m, 0x0041F77Eu)); /* 0x0A731A move.w $41f77e.l, d0 */
    r->d[1] = set_word(r->d[1], 0u);                /* 0x0A7320 move.w #$0, d1 */
    push_long(m, r, 0x000A732Au);                   /* 0x0A7324 jsr $8cc16.l */
    if ((rc = sub_08CC16(m, r)) < 0) return rc;
    push_long(m, r, 0x000A7330u);                   /* 0x0A732A jsr $8cc02.l */
    if ((rc = sub_08CC02(m, r)) < 0) return rc;
    push_long(m, r, 0x000A7336u);                   /* 0x0A7330 jsr $8cd7c.l */
    if ((rc = Pb_08CD7C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A733Cu);                   /* 0x0A7336 jsr $8cdaa.l */
    if ((rc = Pb_08CDAA(m, r)) < 0) return rc;
    r->d[0] = set_word(r->d[0], 0u);                /* 0x0A733C move.w #$0, d0 */
    push_long(m, r, 0x000A7346u);                   /* 0x0A7340 jsr $8c658.l */
    if ((rc = sub_08C658(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0A7346 rts */
    return 0;
}
