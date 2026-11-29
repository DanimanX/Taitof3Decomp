/* ROM 0x0A4F16: region-gated licence/warning notice. The locale word at
 * 0x1FFFFE selects the wording: 1 -> the Japanese notice at 0x0A4F2E,
 * 2 -> the international notice at 0x0A506A, anything else -> the bare rts at
 * 0x0A4F2C. Each notice is twelve `move.w #8,-(a7) ; pea dst ; pea src(pc) ;
 * jsr 0x0069F4 ; lea $a(a7),a7` blocks that expand one 8-glyph NUL-terminated
 * string into a 0x100-byte text row (0x0069F4 leaves D0 = end of the row), then
 * both fall into the shared tail:
 *
 *   0A51A2  move.l #$b4,-(a7) ; trap #4 ; addq.l #4,a7   (sleep 180 frames)
 *   0A51AC  jsr 0x006D96                                  (clear the planes)
 *   0A51B2  rts
 *
 * The trap #4 hands the task to the kernel for many frames, so the routine does
 * not return within one frame; this C treats it as a segment boundary and stops
 * at the yielding instruction, reporting its address in r->pc.
 *
 * On this dump the locale word is 3 (elvactr/work/maincpu.bin, word at
 * 0x1FFFFE = 0x0003) and the harness reads the ROM read-only, so the gate always
 * takes the rts at 0x0A4F2C: both notice bodies and the trap path are the ROM's
 * bytes, translated but unreachable for every capture (the 12 injected pairs log
 * 0A4F1E, 0A4F28, 0A4F2C every time). The Japanese body is exercised separately
 * by drafts/ea_0A4F16_nogate.c against the bdy_0A4F16 capture. */
#include "ea_auto.h"

/* 0x0A4F2E..0x0A5062: Japanese notice, dst / src / jsr return address of each
 * of the twelve 0x0069F4 calls (src from the pea.l (d16,PC) operands, dst
 * absolute; both decoded from elvactr/work/maincpu.bin). */
static const uint32_t jp_src[12] = {
    0x000A51B4u, 0x000A51D3u, 0x000A51F2u, 0x000A5211u,
    0x000A5230u, 0x000A524Fu, 0x000A526Eu, 0x000A528Du,
    0x000A52ACu, 0x000A52CBu, 0x000A52EAu, 0x000A5309u
};
static const uint32_t jp_dst[12] = {
    0x0061C28Cu, 0x0061C38Cu, 0x0061C48Cu, 0x0061C58Cu,
    0x0061C68Cu, 0x0061C78Cu, 0x0061C88Cu, 0x0061C98Cu,
    0x0061CA8Cu, 0x0061CB8Cu, 0x0061CC8Cu, 0x0061CD8Cu
};
static const uint32_t jp_ret[12] = {
    0x000A4F44u, 0x000A4F5Eu, 0x000A4F78u, 0x000A4F92u,
    0x000A4FACu, 0x000A4FC6u, 0x000A4FE0u, 0x000A4FFAu,
    0x000A5014u, 0x000A502Eu, 0x000A5048u, 0x000A5062u
};

/* 0x0A506A..0x0A519E: the international notice (one row higher up; its text
 * table starts at 0x0A5328 and also steps 0x1F per line). */
static const uint32_t in_src[12] = {
    0x000A5328u, 0x000A5347u, 0x000A5366u, 0x000A5385u,
    0x000A53A4u, 0x000A53C3u, 0x000A53E2u, 0x000A5401u,
    0x000A5420u, 0x000A543Fu, 0x000A545Eu, 0x000A547Du
};
static const uint32_t in_dst[12] = {
    0x0061C18Cu, 0x0061C28Cu, 0x0061C38Cu, 0x0061C48Cu,
    0x0061C58Cu, 0x0061C68Cu, 0x0061C78Cu, 0x0061C88Cu,
    0x0061C98Cu, 0x0061CA8Cu, 0x0061CB8Cu, 0x0061CC8Cu
};
static const uint32_t in_ret[12] = {
    0x000A5080u, 0x000A509Au, 0x000A50B4u, 0x000A50CEu,
    0x000A50E8u, 0x000A5102u, 0x000A511Cu, 0x000A5136u,
    0x000A5150u, 0x000A516Au, 0x000A5184u, 0x000A519Eu
};

/* One text line: the count word 8 lands at SP-2, the destination at SP-6, the
 * source at SP-10 and the return address at SP-14. 0x0069F4 pops that address
 * itself, so it returns with SP at SP-10; `lea.l $a(a7),a7` (the instruction
 * after each jsr) then drops the ten argument bytes. */
static void notice_line(const f3mem_t *m, f3regs_t *r, uint32_t src,
                        uint32_t dst, uint32_t ret)
{
    push_word(m, r, 8u);                         /* move.w #$8,-(a7) */
    push_long(m, r, dst);                        /* pea.l dst.l */
    push_long(m, r, src);                        /* pea.l src(pc) */
    push_long(m, r, ret);                        /* jsr $69f4.l: return address */
    Ea_0069F4(m, r);                             /* pops the return address */
    r->a[7] += 10u;                              /* lea.l $a(a7),a7 */
}

/* 0x0A4F2E / 0x0A506A: the twelve-line block; A7 ends where it started. */
static void notice_rows(const f3mem_t *m, f3regs_t *r, const uint32_t *src,
                        const uint32_t *dst, const uint32_t *ret)
{
    unsigned i;

    for (i = 0u; i < 12u; i++)
        notice_line(m, r, src[i], dst[i], ret[i]);
}

int Ea_0A4F16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    if (rd16(m, 0x001FFFFEu) == 1u) {             /* 0x0A4F16 cmpi.w #$1 ; beq */
        notice_rows(m, r, jp_src, jp_dst, jp_ret);    /* 0x0A4F2E */
    } else if (rd16(m, 0x001FFFFEu) == 2u) {      /* 0x0A4F20 cmpi.w #$2 ; beq.w */
        notice_rows(m, r, in_src, in_dst, in_ret);    /* 0x0A506A */
    } else {
        r->a[7] = sp + 4u;                        /* 0x0A4F2C rts pops the PC */
        r->pc = rd32(m, sp);
        return 0;
    }

    /* 0x0A51A2 move.l #$b4,-(a7) ; 0x0A51A8 trap #$4: the sleep yields to the
     * kernel, so this segment ends at the trap with the count word pushed. */
    push_long(m, r, 0x000000B4u);
    r->pc = 0x000A51A8u;
    return 0;
}
