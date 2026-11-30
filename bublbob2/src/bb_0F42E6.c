/* ROM 0x0F42E6: play sound effect/music number SP+4 (word): unless sound is
 * muted (mode byte A5-0x7343: 2 = off; 0 = only while A5-0x7344 is clear,
 * except number 0x8B; 1 = always), look the number up (0..*(0x0E8340)) in
 * the command table *(A5-0x7348) and run its type handler (offset table
 * 0x0F434E: 0 0x0F4358, 1 0x0F43CA, 2 0x0F440E, 3 0x0F449E, 4 none) with
 * A1 = sound DPRAM 0xC00000 and D1 = its write index (word 0xC00480 / 2,
 * stored back doubled). d0-d2/a0-a2 are saved and restored. */
#include "bb_auto.h"

static void push32(const f3mem_t *m, f3regs_t *r, uint32_t v) { r->a[7] -= 4u; wr32(m, r->a[7], v); }

static void queue(const f3mem_t *m, f3regs_t *r, uint16_t w, const uint8_t *b, int n, uint32_t ret)
{
    uint32_t a2 = r->a[5] - 0x72C0u;
    int i;

    wr16(m, a2, w);
    for (i = 0; i < n; i++)
        wr8(m, a2 + 2u + (uint32_t)i, b[i]);
    r->a[2] = a2 + 2u + (uint32_t)n;
    push32(m, r, ret);                          /* bsr.w 0x0F4238 */
    Bb_0F4238(m, r);
}

/* ROM 0x0F4358: type 0: channel (A0) (bit 7: also mirrored channel) gets
 * 03 81 <ch> and 04 86 <ch> 1(A0); the channel byte is noted at A5-0x7340. */
static void h_0F4358(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t c = rd8(m, a0), b[2];

    r->d[0] = c;                                /* 0x0F4358 moveq ; move.b (a0),d0 */
    if (!(c & 0x80u)) {                         /* bmi 0x0F4388 */
        wr8(m, r->a[5] - 0x7340u + c, c);       /* 0x0F435E */
        b[0] = c;
        queue(m, r, 0x0381u, b, 1, 0x000F4374u); /* 0x0F4366-0x0F4370 */
        b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 1u);
        queue(m, r, 0x0486u, b, 2, 0x000F4386u); /* 0x0F4374-0x0F4382 */
    } else {
        uint8_t d2 = (uint8_t)(c & 0x7Fu);      /* 0x0F4388 andi.b #$7f ; 0x0F4394 move.b d0,d2 */

        r->d[0] = d2;
        wr8(m, r->a[5] - 0x7340u + d2, c);      /* 0x0F4390 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
        b[0] = c;
        queue(m, r, 0x0381u, b, 1, 0x000F43A4u);
        b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 1u);
        queue(m, r, 0x0486u, b, 2, 0x000F43B6u);
        b[0] = (uint8_t)r->d[2]; b[1] = rd8(m, a0 + 1u);
        queue(m, r, 0x0486u, b, 2, 0x000F43C8u);
    }
    r->a[7] += 4u;                              /* rts */
}

/* 0x0F43CA (no capture reaches it yet, not counted): type 1: channel (A0)&0x7F: 03 81 <c>, 04 86 <c> 1(A0),
 * 04 88 <c> 2(A0). */
static void h_0F43CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t c = rd8(m, a0), b[2];

    r->d[0] = (uint32_t)(c & 0x7Fu);            /* 0x0F43CA moveq ; move.b ; andi.w #$7f */
    wr8(m, r->a[5] - 0x7340u + (c & 0x7Fu), c); /* 0x0F43D6 */
    b[0] = c;
    queue(m, r, 0x0381u, b, 1, 0x000F43E8u);
    b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 1u);
    queue(m, r, 0x0486u, b, 2, 0x000F43FAu);
    b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 2u);
    queue(m, r, 0x0488u, b, 2, 0x000F440Cu);
    r->a[7] += 4u;                              /* rts */
}

int Bb_0F42E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv[6] = { r->d[0], r->d[1], r->d[2], r->a[0], r->a[1], r->a[2] };
    uint32_t entry_sp = r->a[7], sp, a0, a1 = 0x00C00000u;
    uint16_t n, d1;
    uint8_t mode;
    int i;

    r->a[7] -= 24u;                             /* 0x0F42E6 movem.l d0-d2/a0-a2,-(a7) */
    sp = r->a[7];
    for (i = 0; i < 6; i++)
        wr32(m, sp + 4u * (uint32_t)i, sv[i]);
    n = rd16(m, sp + 0x1Cu);
    mode = rd8(m, a5 - 0x7343u);                /* 0x0F42EA */
    if (mode == 2u)                             /* 0x0F42F8 */
        goto out;
    if (mode != 1u) {                           /* 0x0F4300 */
        if (n != 0x008Bu && rd8(m, a5 - 0x7344u) != 0u) /* 0x0F4300 cmpi.w #$8b ; 0x0F4308 tst.b */
            goto out;
    }
    if (n & 0x8000u)                            /* 0x0F430E move.w ; bmi */
        goto out;
    if ((int16_t)n > (int16_t)rd16(m, 0x000E8340u)) /* 0x0F4314 cmp.w d2,d0 ; bgt */
        goto out;
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0F431E-0x0F4328 */
    a0 = rd32(m, a5 - 0x7348u);                 /* 0x0F432A */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)n * 4)); /* 0x0F432E */
    {
        uint8_t type = rd8(m, a0);              /* 0x0F4332 moveq ; move.b (a0)+,d0 */

        r->a[0] = a0 + 1u;
        r->a[1] = a1;
        r->d[1] = (sv[1] & 0xFFFF0000u) | d1;
        r->d[2] = (sv[2] & 0xFFFF0000u) | rd16(m, 0x000E8340u);
        r->d[0] = rd16(m, 0x000F434Eu + (uint32_t)type * 2u); /* 0x0F4336 */
        push32(m, r, 0x000F4342u);              /* 0x0F433E jsr $f434e(pc,d0.w) */
        switch (type) {
        case 0: h_0F4358(m, r); break;
        case 1: h_0F43CA(m, r); break;
        case 2: Bb_0F440E(m, r); break;
        case 3: Bb_0F449E(m, r); break;
        case 4: r->a[7] += 4u; break;           /* 0x0F44B4 rts */
        default: return -1;
        }
    }
    d1 = (uint16_t)r->d[1];
    wr16(m, a1 + 0x480u, (uint16_t)(d1 + d1));  /* 0x0F4342 add.w d1,d1 ; 0x0F4344 */
out:
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2];
    r->a[0] = sv[3]; r->a[1] = sv[4]; r->a[2] = sv[5];
    r->a[7] = entry_sp + 4u;                    /* 0x0F4348 movem.l (a7)+ ; 0x0F434C rts */
    return 0;
}
