/* ROM 0x06AB44: run the text script (0x05C6D8, twice a frame unless region 1) every frame until it ends (D0 < 0).
 * ROM 0x06AB72: the same until the script returns the mark 0xF0. */
#include "kk_auto.h"

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

/* move.w #frames,-(a7) ; jsr $a86.w: end of the segment, the task goes on at resume */
static int yield(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_06AB44(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x06AB96u: goto L_06AB96;
    case 0x06AB7Cu: goto L_06AB7C;
    case 0x06AB62u: goto L_06AB62;
    case 0x06AB4Eu: goto L_06AB4E;
    case 0x06AB72u: goto L_06AB72;
    case 0x06AB6Au: goto L_06AB6A;
    case 0x06ABA4u: goto L_06ABA4;
    default: goto L_06AB44;
    }

L_06AB44:
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x06AB44 move.w #$0, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x0006AB4Eu, Kk_05C6D8) < 0) return -1;          /* 0x06AB48 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x06AB4E */
L_06AB4E:
    if (rd16(m, 0x001FFFFEu) == 0x0001u) goto L_06AB62;             /* 0x06AB4E..0x06AB56 cmpi.w #$1, $1ffffe.l ; beq.b $6ab62 */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x06AB58 move.w #$0, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x0006AB62u, Kk_05C6D8) < 0) return -1;          /* 0x06AB5C jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x06AB62 */
L_06AB62:
    return yield(m, r, 0x0001u, 0x0006AB6Au);                       /* 0x06AB62..0x06AB66 move.w #$1, -(a7) ; jsr $a86.w */
L_06AB6A:
    r->a[7] += 2u;                                                  /* 0x06AB6A addq.l #$2, a7 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_06AB44;             /* 0x06AB6C..0x06AB6E tst.w d0 ; bpl.b $6ab44 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x06AB70 rts */
L_06AB72:
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x06AB72 move.w #$0, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x0006AB7Cu, Kk_05C6D8) < 0) return -1;          /* 0x06AB76 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x06AB7C */
L_06AB7C:
    if ((uint8_t)r->d[0] == 0xF0u) goto L_06ABA8;                   /* 0x06AB7C..0x06AB80 cmpi.b #$f0, d0 ; beq.b $6aba8 */
    if (rd16(m, 0x001FFFFEu) == 0x0001u) goto L_06AB9C;             /* 0x06AB82..0x06AB8A cmpi.w #$1, $1ffffe.l ; beq.b $6ab9c */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x06AB8C move.w #$0, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x0006AB96u, Kk_05C6D8) < 0) return -1;          /* 0x06AB90 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x06AB96 */
L_06AB96:
    if ((uint8_t)r->d[0] == 0xF0u) goto L_06ABA8;                   /* 0x06AB96..0x06AB9A cmpi.b #$f0, d0 ; beq.b $6aba8 */
L_06AB9C:
    return yield(m, r, 0x0001u, 0x0006ABA4u);                       /* 0x06AB9C..0x06ABA0 move.w #$1, -(a7) ; jsr $a86.w */
L_06ABA4:
    r->a[7] += 2u; goto L_06AB72;                                   /* 0x06ABA4 addq.l #$2, a7 ; 0x06ABA6 bra.b $6ab72 */
L_06ABA8:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x06ABA8 rts */
}
