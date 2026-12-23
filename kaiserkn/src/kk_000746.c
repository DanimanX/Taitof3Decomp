/* ROM 0x000746: per-frame hardware/system tick (update scroll via Kk_0007E0, coin/input service at 0x0013F8, queued tasks via Kk_002C34, and poke watchdog). */
#include "kk_auto.h"

/* ROM 0x0019AC: sample JAMMA coin/service ports 0x4A0001/0x4A0002 into A5-0x1E7C and debounce switches via Kk_001A22. */
static int helper_0019AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)(rd8(m, 0x004A0001u) & 0xF0u);     /* 0x0019AC..0x0019B8 move.b $4a0001.l, d0 ; andi.w #$f0, d0 */
    uint16_t d1w = (uint16_t)(rd8(m, 0x004A0002u) & 0x0Fu);     /* 0x0019B2..0x0019BC move.b $4a0002.l, d1 ; andi.w #$f, d1 */
    uint8_t d3b;
    int rc;

    d0w |= d1w;                                                    /* 0x0019C0 or.w d1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = rd16(m, a5 - 0x1E7Cu);                                   /* 0x0019C2 move.w -$1e7c(a5), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a5 - 0x1E7Cu, d0w);                                    /* 0x0019C6 move.w d0, -$1e7c(a5) */

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | 4u;                        /* 0x0019CA move.b #$4, d3 */
    r->a[0] = a5 - 0x1E76u;                                        /* 0x0019CE lea.l -$1e76(a5), a0 */
    push_long(m, r, 0x000019D6u);                                  /* 0x0019D2 bsr.w $1a22 */
    rc = Kk_001A22(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | 5u;                        /* 0x0019D6 move.b #$5, d3 */
    r->a[0] = a5 - 0x1E74u;                                        /* 0x0019DA lea.l -$1e74(a5), a0 */
    push_long(m, r, 0x000019E2u);                                  /* 0x0019DE bsr.w $1a22 */
    rc = Kk_001A22(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | 1u;                        /* 0x0019E2 move.b #$1, d3 */
    r->a[0] = a5 - 0x1E6Eu;                                        /* 0x0019E6 lea.l -$1e6e(a5), a0 */
    push_long(m, r, 0x000019EEu);                                  /* 0x0019EA bsr.w $1a22 */
    rc = Kk_001A22(m, r);
    if (rc < 0) {
        return rc;
    }

    d3b = (uint8_t)(rd8(m, a5 + 0x1399u) - 1u);                    /* 0x0019EE..0x0019F2 move.b $1399(a5), d3 ; subq.b #$1, d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    if (d3b >= 2u) {                                               /* 0x0019F4..0x0019F8 cmpi.b #$2, d3 ; bcs.b $19fc */
        r->a[7] += 4u;                                             /* 0x0019FA rts */
        return 0;
    }

    /* 0x0019FC */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | 6u;
    r->a[0] = a5 - 0x1E72u;
    push_long(m, r, 0x00001A08u);
    rc = Kk_001A22(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | 7u;
    r->a[0] = a5 - 0x1E70u;
    push_long(m, r, 0x00001A14u);
    rc = Kk_001A22(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | 2u;
    r->a[0] = a5 - 0x1E6Cu;
    push_long(m, r, 0x00001A20u);
    rc = Kk_001A22(m, r);
    if (rc < 0) {
        return rc;
    }

    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0013F8: drive coin meters/lockout, verify credit bounds, poll coin inputs at 0x0019AC, and tail-jump to A5-0x1E46. */
static int helper_0013F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd8(m, a5 + 0x314Au) != 0u ||
        (rd8(m, a5 + 0x13C8u) == 0u && rd8(m, a5 + 0x1398u) == 0u)) { /* 0x0013F8..0x001408 */
        wr16(m, a5 - 0x1E7Au, 0u);                                 /* 0x001450 clr.w -$1e7a(a5) */
        wr8(m, 0x4A0004u, 0u);                                     /* 0x001454 clr.b $4a0004.l */
        wr8(m, 0x4A0014u, 0u);                                     /* 0x00145A clr.b $4a0014.l */
        r->a[7] += 4u;                                             /* 0x001460 rts */
        return 0;
    }

    /* 0x00140A..0x001412 move.b -$1e7a(a5), $4a0004.l ; move.b -$1e79(a5), $4a0014.l (write-only coin output ports) */
    push_long(m, r, 0x0000141Eu);                                  /* 0x00141A bsr.w $1bba */
    rc = Kk_001BBA(m, r);
    if (rc < 0) {
        return rc;
    }

    if (rd16(m, a5 - 0x1E8Cu) > 9u ||
        rd16(m, a5 - 0x1E8Au) > 9u ||
        rd16(m, a5 - 0x1E88u) > 9u ||
        rd16(m, a5 - 0x1E86u) > 9u) {                              /* 0x00141E..0x001442 */
        /* 0x0013BA..0x0013F6 (not counted: a coin counter above 9 stops the game in an endless error screen) */
        return -1;
    }

    push_long(m, r, 0x0000144Au);                                  /* 0x001446 bsr.w $19ac */
    rc = helper_0019AC(m, r);
    if (rc < 0) {
        return rc;
    }

    r->a[0] = rd32(m, a5 - 0x1E46u);                               /* 0x00144A movea.l -$1e46(a5), a0 */
    if (r->a[0] == 0x00001472u) {                                  /* 0x00144E jmp (a0) */
        return Kk_001472(m, r);
    }
    /* the coin mode $1399(a5) comes from the DIP switches (0x000306..0x000318); DATA 0x001462-0x001471: its 4 routines */
    if (r->a[0] == 0x000014C2u || r->a[0] == 0x0000154Cu || r->a[0] == 0x000015EAu) {
        r->pc = r->a[0];
        return Kk_0014C2(m, r);
    }
    return -1; /* not counted: impossible, the coin mode has only these four routines */
}

int Kk_000746(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0000074Au);                                  /* 0x000746 jsr $7e0(pc) */
    rc = Kk_0007E0(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x0000074Eu);                                  /* 0x00074A jsr $13f8(pc) */
    rc = helper_0013F8(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x00000752u);                                  /* 0x00074E jsr $2c34.w */
    rc = Kk_002C34(m, r);
    if (rc < 0) {
        return rc;
    }

    /* 0x000752 clr.w $4a0000.l (watchdog poke, unmapped in harness) */
    r->a[7] += 4u;                                                 /* 0x000758 rts */
    return 0;
}
