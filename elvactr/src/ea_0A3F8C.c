/* ROM 0x0A3F8C: dispatch the per-object state word at A5+0xE8 through the
 * word table at 0x0A3FA8 and tail-jump to the matching sound handler:
 *
 *   0A3F8C  lea.l   $9a(a5),a0          ; a0 = 0x40809A (the state block)
 *   0A3F90  move.w  $4e(a0),d4          ; d4.w = word 0x4080E8 (state index)
 *   0A3F94  move.w  $a3fa8(pc,d4.w),d4  ; d4.w = byte offset from 0x0A3FA8
 *   0A3F98  nop ; nop                   ; alignment
 *   0A3F9C  jmp     $a3fa8(pc,d4.w)     ; scale 1: base + signed d4.w
 *
 * Both PC-relative EAs use the brief index format, so the base is the
 * extension-word address: 0x0A3F96 + 0x12 = 0x0A3F9E + 0x0A = 0x0A3FA8.
 * The table holds four words: 0x0058 0x0048 0x0038 0x0058.
 *
 * Each handler is one sound queue push and then returns to the caller itself
 * (the jmp pushes nothing, so the handler's rts consumes our caller's PC):
 *   0x0A3FE0  move.w #$106,-(SP) ; jsr $2F3A ; lea 2(SP),SP ; rts
 *   0x0A3FF0  move.w #$149,-(SP) ; ...
 *   0x0A4000  move.w #$15A,-(SP) ; ...
 * 0x2F3A is already translated as Ea_002F3A; it saves/restores D0-D2/A0-A2,
 * so the only registers left changed are A0 (0x40809A) and D4 (the offset),
 * and A7 ends at entry SP + 4 from the final rts. */
#include "ea_auto.h"

/* One "move.w #id,-(SP) ; jsr $2F3A ; lea 2(SP),SP" handler body. */
static void snd_queue(const f3mem_t *m, f3regs_t *r, uint16_t id,
                      uint32_t jsr_ret)
{
    push_word(m, r, id);                           /* move.w #id,-(SP) */
    push_long(m, r, jsr_ret);                      /* jsr $2F3A pushes its return PC */
    Ea_002F3A(m, r);                               /* pops the PC and its own frame */
    r->a[7] += 2u;                                 /* 0x0A3FEA lea 2(SP),SP */
}

int Ea_0A3F8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] + 0x009Au;               /* 0x0A3F8C lea $9a(a5),a0 */
    uint16_t state, off;

    r->a[0] = a0;

    state = rd16(m, a0 + 0x004Eu);                 /* 0x0A3F90 d4.w = 0x4080E8 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | state;

    /* 0x0A3F94 d4.w = word at 0x0A3FA8 + sign_extend(d4.w) * 2 */
    off = rd16(m, 0x0A3FA8u + (uint32_t)((int32_t)(int16_t)state * 2));
    r->d[4] = (r->d[4] & 0xFFFF0000u) | off;

    /* 0x0A3F9C jmp 0x0A3FA8 + sign_extend(d4.w); the four table entries
     * reach exactly three handlers (indices 0 and 3 share 0x0058). */
    switch (off) {
    case 0x0038u:                                   /* 0x0A3FE0 */
        snd_queue(m, r, 0x0106u, 0x0A3FEAu);
        break;
    case 0x0048u:                                   /* 0x0A3FF0 */
        snd_queue(m, r, 0x0149u, 0x0A3FFAu);
        break;
    case 0x0058u:                                   /* 0x0A4000 */
        snd_queue(m, r, 0x015Au, 0x0A400Au);
        break;
    default:
        /* No other offset can come out of the table at 0x0A3FA8; an
         * out-of-range state would jump into unrelated code. */
        break;
    }

    r->a[7] += 4u;                                  /* the handler's rts */
    return 0;
}
