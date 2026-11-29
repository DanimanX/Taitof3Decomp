/* ROM 0x0A3D38: the per-frame body of the attract/play task that owns the
 * stage HUD. The task entry is a bare `trap #5` (the kernel resumes at
 * 0x0A3D3A on the next frame), so this file translates the segment
 * 0x0A3D3A..0x0A3D72, which ends at the second yield:
 *
 *   0A3D3A  bsr.w 0x0A41B8            reset the stage state + clear VRAM
 *   0A3D3E  jsr   0x003200            flush the sound queue
 *   0A3D44  jsr   0x000AD6            D0.b = "display busy" flag
 *   0A3D4A  if D0.b != 0 and byte(A5-0x7F2D) == 0 -> bsr 0x0A4D64 (credits)
 *   0A3D58  push word 8, long 0x61C796, long 0x0A4E4C ; jsr 0x0069F4
 *           (draw the 8-character text block into the tile plane)
 *   0A3D72  trap #5                   <- exit PC of the capture
 *
 * The capture injects the segment at 0x0A3D3A (the state the task sees right
 * after its entry trap returns) and stops at the 0x0A3D72 trap with
 * F3_INJECT_ABORT, so the pair is within one frame. The code after the yield
 * (0x0A3D74.., a second frame pass) is outside this segment. */
#include "ea_auto.h"

/* 0x0069F4: copy the NUL-terminated string at `src` into the tile plane at
 * `dst`, two bytes per character: the attribute byte (count << 1) and then the
 * character. Returns the end pointer (ROM 0x0069F4 returns it in D0; D7/A0/A1
 * are saved and restored). Inlined because the shared translation of 0x0069F4
 * emulates its `unlk a6` by loading A7 from the stacked return-address slot,
 * which would corrupt the caller's stack pointer. */
static uint32_t h_69F4(const f3mem_t *m, uint32_t src, uint32_t dst, uint16_t count)
{
    uint8_t attr = (uint8_t)(count << 1);
    uint32_t a0 = src, a1 = dst;

    for (;;) {
        uint8_t ch = rd8(m, a0);            /* 0x006A0A move.b (a0)+,d0 */
        a0++;
        if (ch == 0u)                       /* 0x006A0C beq */
            break;
        wr8(m, a1, attr);                   /* 0x006A0E move.b d7,(a1)+ */
        a1++;
        wr8(m, a1, ch);                     /* 0x006A10 move.b d0,(a1)+ */
        a1++;
    }
    return a1;                              /* 0x006A14 move.l a1,d0 */
}

/* 0x006C0E: clear the 0x2000-byte tile plane at 0x61C000 and four words of
 * the plane's scroll bookkeeping. */
static void h_6C0E(const f3mem_t *m, uint32_t a5)
{
    uint32_t i;

    for (i = 0u; i < 0x800u; i++)                   /* 0x006C1E move.l d1,(a0)+ */
        wr32(m, 0x0061C000u + i * 4u, 0u);
    wr16(m, a5 - 0x7EF2u, 0u);                      /* 0x006C24 */
    wr16(m, a5 - 0x7EEEu, 0u);                      /* 0x006C28 */
    wr32(m, a5 - 0x7ECAu, 0u);                      /* 0x006C2C */
    wr16(m, a5 - 0x7EC6u, 0u);                      /* 0x006C30 */
}

/* 0x006C66: clear the text plane at 0x610000, the 0x200-byte line table at
 * 0x62A000 and four words of text bookkeeping. */
static void h_6C66(const f3mem_t *m, uint32_t a5)
{
    uint32_t i;

    for (i = 0u; i < 0x800u; i++)                   /* 0x006C76 */
        wr32(m, 0x00610000u + i * 4u, 0u);
    for (i = 0u; i < 0x100u; i++)                   /* 0x006C86 move.w d1,(a0)+ */
        wr16(m, 0x0062A000u + i * 2u, 0u);
    wr16(m, a5 - 0x7F12u, 0u);                      /* 0x006C8C */
    wr16(m, a5 - 0x7F0Eu, 0u);                      /* 0x006C90 */
    wr16(m, a5 - 0x7EEAu, 0u);                      /* 0x006C94 */
    wr16(m, a5 - 0x7EE6u, 0u);                      /* 0x006C98 */
}

/* 0x006CA2: the same for the second text plane at 0x612000 / 0x62A200. */
static void h_6CA2(const f3mem_t *m, uint32_t a5)
{
    uint32_t i;

    for (i = 0u; i < 0x800u; i++)                   /* 0x006CB2 */
        wr32(m, 0x00612000u + i * 4u, 0u);
    for (i = 0u; i < 0x100u; i++)                   /* 0x006CC2 */
        wr16(m, 0x0062A200u + i * 2u, 0u);
    wr16(m, a5 - 0x7F0Au, 0u);                      /* 0x006CC8 */
    wr16(m, a5 - 0x7F06u, 0u);                      /* 0x006CCC */
    wr16(m, a5 - 0x7EE2u, 0u);                      /* 0x006CD0 */
    wr16(m, a5 - 0x7EDEu, 0u);                      /* 0x006CD4 */
}

/* 0x006CDE: the third text plane at 0x614000 / 0x62A400 plus its 0x80-word
 * tile attributes at 0x628400 and 0x624400. */
static void h_6CDE(const f3mem_t *m, uint32_t a5)
{
    uint32_t i;

    for (i = 0u; i < 0x800u; i++)                   /* 0x006CEE */
        wr32(m, 0x00614000u + i * 4u, 0u);
    for (i = 0u; i < 0x100u; i++)                   /* 0x006CFE */
        wr16(m, 0x0062A400u + i * 2u, 0u);
    for (i = 0u; i < 0x100u; i++) {                 /* 0x006D1C */
        wr16(m, 0x00628400u + i * 2u, 0x0080u);
        wr16(m, 0x00624400u + i * 2u, 0u);
    }
    wr16(m, a5 - 0x7F02u, 0u);                      /* 0x006D24 */
    wr16(m, a5 - 0x7EFEu, 0u);                      /* 0x006D28 */
    wr16(m, a5 - 0x7EDAu, 0u);                      /* 0x006D2C */
    wr16(m, a5 - 0x7ED6u, 0u);                      /* 0x006D30 */
}

/* 0x006D3A: the fourth text plane at 0x616000 / 0x62A600 plus its attributes
 * at 0x628600 and 0x624600. */
static void h_6D3A(const f3mem_t *m, uint32_t a5)
{
    uint32_t i;

    for (i = 0u; i < 0x800u; i++)                   /* 0x006D4A */
        wr32(m, 0x00616000u + i * 4u, 0u);
    for (i = 0u; i < 0x100u; i++)                   /* 0x006D5A */
        wr16(m, 0x0062A600u + i * 2u, 0u);
    for (i = 0u; i < 0x100u; i++) {                 /* 0x006D78 */
        wr16(m, 0x00628600u + i * 2u, 0x0080u);
        wr16(m, 0x00624600u + i * 2u, 0u);
    }
    wr16(m, a5 - 0x7EFAu, 0u);                      /* 0x006D80 */
    wr16(m, a5 - 0x7EF6u, 0u);                      /* 0x006D84 */
    wr16(m, a5 - 0x7ED2u, 0u);                      /* 0x006D88 */
    wr16(m, a5 - 0x7ECEu, 0u);                      /* 0x006D8C */
}

/* 0x006D96: all five plane clears, then the palette/scroll refresh 0x006EAE. */
static void h_6D96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    h_6C0E(m, a5);                                  /* 0x006D96 jsr $6c0e */
    h_6C66(m, a5);                                  /* 0x006D9A jsr $6c66 */
    h_6CA2(m, a5);                                  /* 0x006D9E jsr $6ca2 */
    h_6CDE(m, a5);                                  /* 0x006DA2 jsr $6cde */
    h_6D3A(m, a5);                                  /* 0x006DA6 jsr $6d3a */
    push_long(m, r, 0x006DAAu);                     /* 0x006DAA jsr $6eae */
    Ea_006EAE(m, r);
}

/* 0x0A41B8: reset the stage counters of the current scene and rebuild the
 * empty playfield. D0 is NOT saved, so the caller sees D0 = (byte at
 * A5-0x7F30) << 2, or 1 when that byte is zero. */
static void h_0A41B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], d0;

    wr8(m, a5 - 0x7854u, rd8(m, a5 - 0x7854u) & 0x01u); /* 0x0A41B8 andi.b #$1 */
    wr16(m, a5 - 0x6104u, 0u);                      /* 0x0A41BE */
    wr16(m, a5 - 0x6102u, 0u);                      /* 0x0A41C2 */
    wr16(m, a5 - 0x60FCu, 0u);                      /* 0x0A41C6 */
    wr32(m, a5 - 0x6108u, 0u);                      /* 0x0A41CA */
    wr16(m, a5 - 0x60F4u, 0x0708u);                 /* 0x0A41CE */
    wr16(m, a5 - 0x6100u, 0x003Cu);                 /* 0x0A41D4 */
    wr16(m, a5 - 0x60FEu, 0u);                      /* 0x0A41DA */
    wr32(m, a5 - 0x610Eu, 0u);                      /* 0x0A41DE */
    d0 = (uint16_t)((uint16_t)rd8(m, a5 - 0x7F30u) << 2); /* 0x0A41E2..0x0A41E8 */
    r->d[0] = d0;                                   /* moveq #0 / move.b / lsl.w */
    wr16(m, a5 - 0x610Eu, (uint16_t)d0);            /* 0x0A41EA */
    if (d0 == 0u)                                   /* 0x0A41EE bne */
        wr16(m, a5 - 0x610Eu, 1u);                  /* 0x0A41F0 */
    wr16(m, a5 + 0x1BC4u, 0u);                      /* 0x0A41F6 */
    wr16(m, a5 + 0x1BC6u, 0u);                      /* 0x0A41FA */
    wr16(m, a5 - 0x60FAu, 0u);                      /* 0x0A41FE */
    wr16(m, a5 - 0x7850u, 0u);                      /* 0x0A4202 */
    h_6D96(m, r);                                   /* 0x0A4206 jsr $6d96 */
    push_long(m, r, 0x0A4212u);                     /* 0x0A420C jsr $6eae */
    Ea_006EAE(m, r);
    push_long(m, r, 0x0A4218u);                     /* 0x0A4212 jsr $b58 */
    Ea_000B58(m, r);
}

int Ea_0A3D38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0A3D3A bsr.w $a41b8 */
    h_0A41B8(m, r);

    push_long(m, r, 0x0A3D44u);                     /* 0x0A3D3E jsr $3200 */
    Ea_003200(m, r);

    push_long(m, r, 0x0A3D4Au);                     /* 0x0A3D44 jsr $ad6 */
    Ea_000AD6(m, r);

    if ((r->d[0] & 0xFFu) != 0u) {                  /* 0x0A3D4A tst.b d0 / beq */
        if (rd8(m, a5 - 0x7F2Du) == 0u) {           /* 0x0A3D4E tst.b / bne */
            /* 0x0A3D54 bsr.w $a4d64: credit / insert-coin display, which
             * yields (trap #5) and is not translated. */
            return -1;
        }
    }

    /* 0x0A3D58 move.w #$8,-(a7) ; 0x0A3D5C pea.l $61c796 ; 0x0A3D62
     * pea.l $a4e4c(pc) ; 0x0A3D68 jsr $69f4 ; 0x0A3D6E lea.l $a(a7),a7 */
    r->d[0] = h_69F4(m, 0x000A4E4Cu, 0x0061C796u, 8u);

    /* 0x0A3D72 trap #5 is the exit PC: the segment is suspended here and
     * resumes at 0x0A3D74 on the next frame, outside this translation. */
    return 0;
}
