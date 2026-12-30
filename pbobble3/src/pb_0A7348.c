/* ROM 0x0A7348: clear 8 score/stat slots at 0x407990..0x4079C8, load round palettes/tilemaps for mode/stage, and stamp overlay 1. */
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
    case 1u:
        if ((rc = Pb_08C6C4(m, r)) < 0) {
            return rc;
        }
        break;
    case 2u:                                        /* 0x08C6E4 (no capture reaches it yet, not counted) */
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

int Pb_0A7348(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    int rc;

    wr16(m, 0x00407990u, 0u);                       /* 0x0A7348 move.w #$0, $407990.l */
    wr16(m, 0x00407998u, 0u);                       /* 0x0A7350 move.w #$0, $407998.l */
    wr16(m, 0x004079A0u, 0u);                       /* 0x0A7358 move.w #$0, $4079a0.l */
    wr16(m, 0x004079A8u, 0u);                       /* 0x0A7360 move.w #$0, $4079a8.l */
    wr16(m, 0x004079B0u, 0u);                       /* 0x0A7368 move.w #$0, $4079b0.l */
    wr16(m, 0x004079B8u, 0u);                       /* 0x0A7370 move.w #$0, $4079b8.l */
    wr16(m, 0x004079C0u, 0u);                       /* 0x0A7378 move.w #$0, $4079c0.l */
    wr16(m, 0x004079C8u, 0u);                       /* 0x0A7380 move.w #$0, $4079c8.l */

    d0w = rd16(m, 0x0041F776u);                     /* 0x0A7388 move.w $41f776.l, d0 */
    if (rd16(m, 0x0041F76Cu) == 2u) {               /* 0x0A738E..0x0A7396 cmpi.w #$2, $41f76c.l ; bne.b $a739e */
        d0w = rd16(m, 0x0041F77Cu);                 /* 0x0A7398 move.w $41f77c.l, d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 3u);                /* 0x0A739E move.w #$3, d1 */

    push_long(m, r, 0x000A73A8u);                   /* 0x0A73A2 jsr $8cc16.l */
    if ((rc = sub_08CC16(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x000A73AEu);                   /* 0x0A73A8 jsr $8cc02.l */
    if ((rc = sub_08CC02(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x000A73B4u);                   /* 0x0A73AE jsr $8cd7c.l */
    if ((rc = Pb_08CD7C(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x000A73BAu);                   /* 0x0A73B4 jsr $8cdaa.l */
    if ((rc = Pb_08CDAA(m, r)) < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], 1u);                /* 0x0A73BA move.w #$1, d0 */
    push_long(m, r, 0x000A73C4u);                   /* 0x0A73BE jsr $8c658.l */
    if ((rc = sub_08C658(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 4u;                                  /* 0x0A73C4 rts */
    return 0;
}
