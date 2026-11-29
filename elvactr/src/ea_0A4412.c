/* ROM 0x0A4412: draws the coin/credit lines. When A5-0x7F2D is clear it
 * picks the layout from the dip switch word at ROM 0x1FFFFE (0x0A450E for 2)
 * and, unless A5-0x7F70 or A5-0x7F2D is set, prints the two "insert coin"
 * strings at 0x61C790 / 0x61C7A8 and returns. Any of those flags routes to the
 * 0x0A4476 variant (strings at 0x61C78C / 0x61C7AE) which then continues into
 * the shared 0x0A44AA bookkeeping tail:
 *
 *   0A4412  if b[A5-0x7F2D] != 0 -> 0x0A4476
 *   0A441A  if w[0x1FFFFE] == 2 -> bsr 0x0A450E ; bra 0x0A44AA
 *   0A442E  if w[A5-0x7F70] != 0 or w[A5-0x7F2D] != 0 -> 0x0A4476
 *   0A443E  draw(0x61C790, "0x0A4E5E", 5) ; draw(0x61C7A8, "0x0A4E6C", 5)
 *   0A4472  bra 0x0A450C (rts)
 *   0A4476  draw(0x61C78C, "0x0A4E4C", 5) ; draw(0x61C7AE, "0x0A4E6C", 5)
 *   0A44AA  ... shared credit bookkeeping (not decompiled yet)
 */
#include "ea_auto.h"

/* One Ea_0069F4 text draw: push the attribute word, the destination and the
 * string, call 0x69F4 and drop the ten argument bytes. */
static void draw_text(const f3mem_t *m, f3regs_t *r, uint32_t dst, uint32_t str,
                      uint32_t ret)
{
    uint32_t sp = r->a[7];

    push_word(m, r, 5u);
    push_long(m, r, dst);
    push_long(m, r, str);
    push_long(m, r, ret);
    Ea_0069F4(m, r);
    /* the ROM's "lea.l $a(a7),a7" drops the three arguments; restate SP so the
     * frame does not depend on how the callee leaves it */
    r->a[7] = sp;
}

/* ROM 0x0A4560: credit-row printer (300 bytes: reads the two coin slots via
 * 0x0AD6/0x0B00 and formats up to five numbers with 0x6AA8). Not decompiled
 * yet - reaching it reports an undecompiled path. */
static int s_A4560(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1;
}

/* ROM 0x0A450E: two-slot layout - print the first row at 0x61C708, then the
 * coin-slot row (0x0A4560) with D6 = 2, and, unless bit 0 of A5-0x7F32 is set,
 * the second row at 0x61C788 with D6 = 3. */
static int s_A450E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0A450E..0x0A4524 */
    draw_text(m, r, 0x0061C708u, 0x000A4EBCu, 0x000A4524u);

    /* 0x0A4528 move.l d0,d2 ; 0x0A452A move.w #$2,d6 ; 0x0A452E bsr.w $a4560 */
    r->d[2] = r->d[0];
    r->d[6] = set_word(r->d[6], 2u);
    push_long(m, r, 0x000A4532u);
    if (s_A4560(m, r) < 0)
        return -1;

    /* 0x0A4532 btst.b #$0,-$7f32(a5) ; 0x0A4538 bne.b $a455e (rts) */
    if (rd8(m, a5 - 0x7F32u) & 0x01u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0A453A..0x0A4550 */
    draw_text(m, r, 0x0061C788u, 0x000A4EC1u, 0x000A4550u);

    /* 0x0A4554 move.l d0,d2 ; 0x0A4556 move.w #$3,d6 ; 0x0A455A bsr.w $a4560 */
    r->d[2] = r->d[0];
    r->d[6] = set_word(r->d[6], 3u);
    push_long(m, r, 0x000A455Eu);
    if (s_A4560(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                /* 0x0A455E rts */
    return 0;
}

int Ea_0A4412(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0A4412 tst.b -$7f2d(a5) ; 0x0A4416 bne.w $a4476 */
    if (rd8(m, a5 - 0x7F2Du) == 0u) {
        /* 0x0A441A cmpi.w #$2,$1ffffe.l ; 0x0A4422 bne.w $a442e */
        if (rd16(m, 0x001FFFFEu) == 2u) {
            /* 0x0A4426 bsr.w $a450e ; 0x0A442A bra.w $a44aa */
            push_long(m, r, 0x000A442Au);
            if (s_A450E(m, r) < 0)
                return -1;
            return -1;                            /* 0x0A44AA tail not decompiled */
        }
        /* 0x0A442E tst.w -$7f70(a5) ; 0x0A4432 bne.w $a4476 */
        if (rd16(m, a5 - 0x7F70u) == 0u) {
            /* 0x0A4436 tst.w -$7f2d(a5) ; 0x0A443A bne.w $a4476 */
            if (rd16(m, a5 - 0x7F2Du) == 0u) {
                /* 0x0A443E..0x0A4454 */
                draw_text(m, r, 0x0061C790u, 0x000A4E5Eu, 0x000A4454u);
                /* 0x0A4458..0x0A446E */
                draw_text(m, r, 0x0061C7A8u, 0x000A4E6Cu, 0x000A446Eu);
                /* 0x0A4472 bra.w $a450c */
                r->a[7] += 4u;                    /* 0x0A450C rts */
                return 0;
            }
        }
    }

    /* 0x0A4476..0x0A44A6: the second layout, then the 0x0A44AA tail */
    draw_text(m, r, 0x0061C78Cu, 0x000A4E4Cu, 0x000A448Cu);
    draw_text(m, r, 0x0061C7AEu, 0x000A4E6Cu, 0x000A44A6u);
    return -1;                                    /* 0x0A44AA tail not decompiled */
}
